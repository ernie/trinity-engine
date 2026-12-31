// cl_livelink.c -- lets a program on this computer run console commands in the game and read their output

#include "client.h"
#include "cl_livelink.h"

#ifdef USE_LIVE_LINK

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
typedef u_long ioctlarg_t;
#define socketError		WSAGetLastError()
#define LL_WOULD_BLOCK	WSAEWOULDBLOCK
#define LL_PROCESS_ID	(int)GetCurrentProcessId()
#else
#include <errno.h>
#include <netinet/in.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <unistd.h>
typedef int SOCKET;
typedef int ioctlarg_t;
#define INVALID_SOCKET	-1
#define closesocket		close
#define ioctlsocket		ioctl
#define socketError		errno
#define LL_WOULD_BLOCK	EWOULDBLOCK
#define LL_PROCESS_ID	(int)getpid()
#endif

#ifndef MSG_NOSIGNAL
#define MSG_NOSIGNAL	0
#endif

// The peer sends the key, then a console command per line; it gets console text, with each
// command's result ("end", "aborted" or "refused <reason>") on a line starting with LL_MARK.
#define LL_MARK			"\x01"
#define LL_KEY_BYTES	16
#define LL_OUTBUF_SIZE	( 1024 * 1024 )
#define LL_KEY_TIMEOUT	2000

static struct {
	qboolean	open;
	SOCKET		listenSocket;
	SOCKET		peer;
	int			peerTime;
	qboolean	keyAccepted;
	qboolean	running;
	char		key[LL_KEY_BYTES * 2 + 1];
	char		readyPath[MAX_OSPATH];
	char		in[MAX_CMD_LINE + 1];
	int			inLen;
	char		out[LL_OUTBUF_SIZE];
	int			outHead, outTail;
} ll;

static void LL_DropPeer( void ) {
	if ( ll.peer != INVALID_SOCKET ) {
		closesocket( ll.peer );
	}
	ll.peer = INVALID_SOCKET;
	ll.keyAccepted = ll.running = qfalse;
	ll.inLen = ll.outHead = ll.outTail = 0;
}

static void LL_Pump( void ) {
	while ( ll.outHead < ll.outTail ) {
		int n = send( ll.peer, ll.out + ll.outHead, ll.outTail - ll.outHead, MSG_NOSIGNAL );
		if ( n <= 0 ) {
			if ( socketError != LL_WOULD_BLOCK ) {
				LL_DropPeer();
			}
			return;
		}
		ll.outHead += n;
	}
	ll.outHead = ll.outTail = 0;
}

// Runs inside Com_Printf, so it must not print or block.
static void LL_Send( const char *data, int len ) {
	if ( ll.outTail + len > LL_OUTBUF_SIZE ) {
		LL_Pump();
		if ( ll.peer == INVALID_SOCKET ) {
			return;
		}
		memmove( ll.out, ll.out + ll.outHead, ll.outTail - ll.outHead );
		ll.outTail -= ll.outHead;
		ll.outHead = 0;
		if ( ll.outTail + len > LL_OUTBUF_SIZE ) {
			LL_DropPeer();
			return;
		}
	}
	Com_Memcpy( ll.out + ll.outTail, data, len );
	ll.outTail += len;
}

static void LL_SendEvent( const char *event ) {
	const char *line = va( LL_MARK "%s\n", event );
	LL_Send( line, (int)strlen( line ) );
}

static qboolean LL_OnRemoteServer( void ) {
	return cls.state >= CA_CONNECTING && cls.state != CA_CINEMATIC && !clc.demoplaying && !tvPlay.active &&
		!NET_IsLocalAddress( &clc.serverAddress );
}

void CL_LiveLink_Print( const char *msg ) {
	int len;

	if ( !ll.keyAccepted || LL_OnRemoteServer() ) {
		return;
	}
	for ( ; *msg; msg += len ) {
		msg += strspn( msg, LL_MARK );
		len = (int)strcspn( msg, LL_MARK );
		LL_Send( msg, len );
	}
}

qboolean CL_LiveLink_Running( void ) {
	return ll.running;
}

static void LL_RunCommand( const char *cmd ) {
	if ( LL_OnRemoteServer() ) {
		LL_SendEvent( "refused the game is on someone else's server" );
		return;
	}
	ll.running = qtrue;
	Com_Printf( "]%s\n", cmd );
	Cmd_ExecuteString( cmd );
	// what exec and vstr queued belongs to this command too
	Cbuf_Execute();
	if ( ll.running ) {
		ll.running = qfalse;
		LL_SendEvent( "end" );
	}
}

static void LL_ReadPeer( void ) {
	char line[sizeof( ll.in )];
	char *newline;
	int n, len;

	n = recv( ll.peer, ll.in + ll.inLen, sizeof( ll.in ) - ll.inLen, 0 );
	if ( n > 0 ) {
		ll.inLen += n;
	} else if ( ll.inLen < sizeof( ll.in ) && ( n == 0 || socketError != LL_WOULD_BLOCK ) ) {
		LL_DropPeer();
		return;
	}

	newline = memchr( ll.in, '\n', ll.inLen );
	if ( !newline ) {
		if ( ll.inLen == sizeof( ll.in ) || ( !ll.keyAccepted && Sys_Milliseconds() - ll.peerTime > LL_KEY_TIMEOUT ) ) {
			LL_DropPeer();
		}
		return;
	}
	len = newline - ll.in;
	Com_Memcpy( line, ll.in, len );
	line[len] = '\0';
	ll.inLen -= len + 1;
	memmove( ll.in, newline + 1, ll.inLen );

	if ( ll.keyAccepted ) {
		LL_RunCommand( line );
	} else if ( !strcmp( ll.key, line ) ) {
		ll.keyAccepted = qtrue;
		LL_SendEvent( "hello" );
	} else {
		LL_DropPeer();
	}
}

/*
==================
CL_LiveLink_Frame
==================
*/
void CL_LiveLink_Frame( void ) {
	if ( !ll.open ) {
		return;
	}

	// an error unwound the frame that ran this command
	if ( ll.running ) {
		LL_SendEvent( "aborted" );
		ll.running = qfalse;
	}

	// the next caller waits in the backlog until this one leaves
	if ( ll.peer == INVALID_SOCKET ) {
		ioctlarg_t on = 1;
		ll.peer = accept( ll.listenSocket, NULL, NULL );
		if ( ll.peer == INVALID_SOCKET ) {
			return;
		}
		ioctlsocket( ll.peer, FIONBIO, &on );
#ifdef SO_NOSIGPIPE
		setsockopt( ll.peer, SOL_SOCKET, SO_NOSIGPIPE, &on, sizeof( on ) );
#endif
		ll.peerTime = Sys_Milliseconds();
	}

	LL_ReadPeer();
	if ( ll.peer != INVALID_SOCKET ) {
		LL_Pump();
	}
}

static qboolean LL_WriteReadyFile( int port ) {
	const char *name = va( "livelink-%d.ready", LL_PROCESS_ID );
	const char *text = va( "%d %s\n", port, ll.key );
	int len = (int)strlen( text );
	qboolean written;
	fileHandle_t f;
#ifndef _WIN32
	// other accounts must not read the key
	mode_t mask = umask( 077 );
#endif

	f = FS_SV_FOpenFileWrite( name );
#ifndef _WIN32
	umask( mask );
#endif
	if ( f == FS_INVALID_HANDLE ) {
		return qfalse;
	}
	Q_strncpyz( ll.readyPath, FS_BuildOSPath( FS_GetHomePath(), name, NULL ), sizeof( ll.readyPath ) );
	written = FS_Write( text, len, f ) == len;
	FS_FCloseFile( f );
	return written;
}

void CL_LiveLink_Register( void ) {
	Cvar_SetDescription( Cvar_Get( "com_liveLink", "0", CVAR_INIT | CVAR_PROTECTED ),
		"Lets a program on this computer run console commands in the game and read their output, except on someone else's server. Can only be set on the command line." );
}

void CL_LiveLink_Init( void ) {
	struct sockaddr_in addr;
	socklen_t addrLen = sizeof( addr );
	byte secret[LL_KEY_BYTES];
	ioctlarg_t on = 1;
	int i;

	if ( !Cvar_VariableIntegerValue( "com_liveLink" ) ) {
		return;
	}

	ll.peer = INVALID_SOCKET;
	if ( !Sys_RandomBytes( secret, sizeof( secret ) ) ) {
		Com_Printf( S_COLOR_YELLOW "Live link: no random key available, staying off\n" );
		return;
	}
	for ( i = 0; i < LL_KEY_BYTES; i++ ) {
		Com_sprintf( ll.key + i * 2, 3, "%02x", secret[i] );
	}

	Com_Memset( &addr, 0, sizeof( addr ) );
	addr.sin_family = AF_INET;
	addr.sin_addr.s_addr = htonl( INADDR_LOOPBACK );

	ll.listenSocket = socket( AF_INET, SOCK_STREAM, IPPROTO_TCP );
	if ( ll.listenSocket == INVALID_SOCKET ) {
		Com_Printf( S_COLOR_YELLOW "Live link: no socket (%d), staying off\n", socketError );
		return;
	}
#ifdef SO_EXCLUSIVEADDRUSE
	setsockopt( ll.listenSocket, SOL_SOCKET, SO_EXCLUSIVEADDRUSE, (const char *)&on, sizeof( on ) );
#endif
	if ( ioctlsocket( ll.listenSocket, FIONBIO, &on ) != 0 ||
		bind( ll.listenSocket, (struct sockaddr *)&addr, sizeof( addr ) ) != 0 ||
		getsockname( ll.listenSocket, (struct sockaddr *)&addr, &addrLen ) != 0 ||
		listen( ll.listenSocket, 4 ) != 0 ||
		!LL_WriteReadyFile( ntohs( addr.sin_port ) ) ) {
		Com_Printf( S_COLOR_YELLOW "Live link: could not start (%d), staying off\n", socketError );
		closesocket( ll.listenSocket );
		return;
	}

	ll.open = qtrue;
	Com_Printf( "Live link: on, a program on this computer can run commands in this game\n" );
}

void CL_LiveLink_Shutdown( void ) {
	if ( !ll.open ) {
		return;
	}
	if ( ll.peer != INVALID_SOCKET ) {
		LL_Pump();
		LL_DropPeer();
	}
	closesocket( ll.listenSocket );
	remove( ll.readyPath );
	ll.open = qfalse;
}

#endif
