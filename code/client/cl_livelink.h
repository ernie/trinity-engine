#ifndef CL_LIVELINK_H
#define CL_LIVELINK_H

#if !defined( DEDICATED ) && !defined( __ANDROID__ ) && !defined( __EMSCRIPTEN__ )
#define USE_LIVE_LINK

void CL_LiveLink_Register( void );
void CL_LiveLink_Init( void );
void CL_LiveLink_Frame( void );
void CL_LiveLink_Print( const char *msg );
qboolean CL_LiveLink_Running( void );
void CL_LiveLink_Shutdown( void );

#else

#define CL_LiveLink_Register()
#define CL_LiveLink_Init()
#define CL_LiveLink_Frame()
#define CL_LiveLink_Print( msg )
#define CL_LiveLink_Running() qfalse
#define CL_LiveLink_Shutdown()

#endif

#endif
