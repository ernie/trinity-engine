#pragma once

#include "../renderercommon/vulkan/vulkan.h"
#include "tr_common.h"

#define MAX_SWAPCHAIN_IMAGES 8
#define VK_XR_DIRECT_MAX_IMAGES 32
#define MIN_SWAPCHAIN_IMAGES_IMM 3
#define MIN_SWAPCHAIN_IMAGES_FIFO   3
#define MIN_SWAPCHAIN_IMAGES_FIFO_0 4
#define MIN_SWAPCHAIN_IMAGES_MAILBOX 3

#define MAX_VK_SAMPLERS 32
#define MAX_VK_PIPELINES ((1024 + 128)*2)

#define VERTEX_BUFFER_SIZE     (4 * 1024 * 1024)  /* by default */
#define VERTEX_BUFFER_SIZE_HI  (8 * 1024 * 1024)

#define STAGING_BUFFER_SIZE    (2 * 1024 * 1024)  /* by default */
#define STAGING_BUFFER_SIZE_HI (24 * 1024 * 1024) /* enough for max.texture size upload with all mip levels at once */

#define IMAGE_CHUNK_SIZE (32 * 1024 * 1024)
#define MAX_IMAGE_CHUNKS 256

#define NUM_COMMAND_BUFFERS 2	// number of command buffers / render semaphores / framebuffer sets

#define USE_REVERSED_DEPTH

//#define USE_UPLOAD_QUEUE

#define VK_NUM_BLOOM_PASSES 4

#ifndef _DEBUG
#define USE_DEDICATED_ALLOCATION
#endif
#define MAX_ATTACHMENTS_IN_POOL \
	(12 + VK_NUM_BLOOM_PASSES * 2) // scene/capture attachments + XR SDR output + shadow atlas + blur pairs

#define VK_DESC_STORAGE      0
#define VK_DESC_UNIFORM      0
#define VK_DESC_TEXTURE0     1
#define VK_DESC_TEXTURE1     2
#define VK_DESC_TEXTURE2     3
#define VK_DESC_FOG_COLLAPSE 4
#define VK_DESC_COUNT        5

#define VK_DESC_TEXTURE_BASE VK_DESC_TEXTURE0
#define VK_DESC_FOG_ONLY     VK_DESC_TEXTURE1
#define VK_DESC_FOG_DLIGHT   VK_DESC_TEXTURE1

typedef enum {
	TYPE_COLOR_BLACK,
	TYPE_COLOR_WHITE,
	TYPE_COLOR_GREEN,
	TYPE_COLOR_RED,
	TYPE_FOG_ONLY,
	TYPE_DOT,

	TYPE_SINGLE_TEXTURE_LIGHTING,
	TYPE_SINGLE_TEXTURE_LIGHTING_LINEAR,
	TYPE_SINGLE_TEXTURE_LIGHTING_OVERBRIGHT,

	TYPE_SINGLE_TEXTURE_DF,
	TYPE_VR_FLOOR_GRID,
	TYPE_VR_SCREEN,
	TYPE_VR_REFLECTION,
	TYPE_SHADOWTILE_CAST,
	TYPE_SHADOWTILE_RECEIVE,
	TYPE_SHADOWTILE_CUT_DEPTH,
	TYPE_SHADOWTILE_RECEIVE_CUT,

	TYPE_GENERIC_BEGIN, // start of non-env/env shader pairs
	TYPE_SINGLE_TEXTURE = TYPE_GENERIC_BEGIN,
	TYPE_SINGLE_TEXTURE_ENV,

	TYPE_SINGLE_TEXTURE_IDENTITY,
	TYPE_SINGLE_TEXTURE_IDENTITY_ENV,

	TYPE_SINGLE_TEXTURE_FIXED_COLOR,
	TYPE_SINGLE_TEXTURE_FIXED_COLOR_ENV,

	TYPE_SINGLE_TEXTURE_ENT_COLOR,
	TYPE_SINGLE_TEXTURE_ENT_COLOR_ENV,

	TYPE_MULTI_TEXTURE_ADD2_IDENTITY,
	TYPE_MULTI_TEXTURE_ADD2_IDENTITY_ENV,
	TYPE_MULTI_TEXTURE_MUL2_IDENTITY,
	TYPE_MULTI_TEXTURE_MUL2_IDENTITY_ENV,

	TYPE_MULTI_TEXTURE_ADD2_FIXED_COLOR,
	TYPE_MULTI_TEXTURE_ADD2_FIXED_COLOR_ENV,
	TYPE_MULTI_TEXTURE_MUL2_FIXED_COLOR,
	TYPE_MULTI_TEXTURE_MUL2_FIXED_COLOR_ENV,

	TYPE_MULTI_TEXTURE_MUL2,
	TYPE_MULTI_TEXTURE_MUL2_ENV,
	TYPE_MULTI_TEXTURE_ADD2_1_1,
	TYPE_MULTI_TEXTURE_ADD2_1_1_ENV,
	TYPE_MULTI_TEXTURE_ADD2,
	TYPE_MULTI_TEXTURE_ADD2_ENV,

	TYPE_MULTI_TEXTURE_MUL3,
	TYPE_MULTI_TEXTURE_MUL3_ENV,
	TYPE_MULTI_TEXTURE_ADD3_1_1,
	TYPE_MULTI_TEXTURE_ADD3_1_1_ENV,
	TYPE_MULTI_TEXTURE_ADD3,
	TYPE_MULTI_TEXTURE_ADD3_ENV,

	TYPE_BLEND2_ADD,
	TYPE_BLEND2_ADD_ENV,
	TYPE_BLEND2_MUL,
	TYPE_BLEND2_MUL_ENV,
	TYPE_BLEND2_ALPHA,
	TYPE_BLEND2_ALPHA_ENV,
	TYPE_BLEND2_ONE_MINUS_ALPHA,
	TYPE_BLEND2_ONE_MINUS_ALPHA_ENV,
	TYPE_BLEND2_MIX_ALPHA,
	TYPE_BLEND2_MIX_ALPHA_ENV,

	TYPE_BLEND2_MIX_ONE_MINUS_ALPHA,
	TYPE_BLEND2_MIX_ONE_MINUS_ALPHA_ENV,

	TYPE_BLEND2_DST_COLOR_SRC_ALPHA,
	TYPE_BLEND2_DST_COLOR_SRC_ALPHA_ENV,

	TYPE_BLEND3_ADD,
	TYPE_BLEND3_ADD_ENV,
	TYPE_BLEND3_MUL,
	TYPE_BLEND3_MUL_ENV,
	TYPE_BLEND3_ALPHA,
	TYPE_BLEND3_ALPHA_ENV,
	TYPE_BLEND3_ONE_MINUS_ALPHA,
	TYPE_BLEND3_ONE_MINUS_ALPHA_ENV,
	TYPE_BLEND3_MIX_ALPHA,
	TYPE_BLEND3_MIX_ALPHA_ENV,
	TYPE_BLEND3_MIX_ONE_MINUS_ALPHA,
	TYPE_BLEND3_MIX_ONE_MINUS_ALPHA_ENV,

	TYPE_BLEND3_DST_COLOR_SRC_ALPHA,
	TYPE_BLEND3_DST_COLOR_SRC_ALPHA_ENV,

	TYPE_GENERIC_END = TYPE_BLEND3_MIX_ONE_MINUS_ALPHA_ENV

} Vk_Shader_Type;

// used with cg_shadows == 2
typedef enum {
	SHADOW_DISABLED,
	SHADOW_EDGES,
	SHADOW_FS_QUAD,
} Vk_Shadow_Phase;

typedef enum {
	TRIANGLE_LIST = 0,
	TRIANGLE_STRIP,
	LINE_LIST,
	POINT_LIST
} Vk_Primitive_Topology;

typedef enum {
	DEPTH_RANGE_NORMAL,		// [0..1]
	DEPTH_RANGE_ZERO,		// [0..0]
	DEPTH_RANGE_ONE,		// [1..1]
	DEPTH_RANGE_WEAPON,		// [0..0.3]
	DEPTH_RANGE_COUNT
}  Vk_Depth_Range;

typedef struct {
	VkSamplerAddressMode address_mode; // clamp/repeat texture addressing mode
	int gl_mag_filter;		// GL_XXX mag filter
	int gl_min_filter;		// GL_XXX min filter
	qboolean max_lod_1_0;	// fixed 1.0 lod
	qboolean noAnisotropy;
} Vk_Sampler_Def;

/* Attachment view masks are a pass contract. Mask 1 keeps array
 * shader/descriptor compatibility while only executing layer 0. */
typedef enum {
	RENDER_PASS_MAIN = 0,
	RENDER_PASS_SCREENMAP,
	RENDER_PASS_POST_SCENE,
	RENDER_PASS_HUD,
	RENDER_PASS_DESKTOP,
	RENDER_PASS_VR_SCREEN,
	RENDER_PASS_MONO_MAIN,
	RENDER_PASS_MONO_POST_SCENE,
	RENDER_PASS_VR_SCREEN_EYE,
	RENDER_PASS_SHADOWTILE,
	RENDER_PASS_COUNT
} renderPass_t;

static ID_INLINE unsigned VK_PassViewMask( int multiview, renderPass_t pass ) {
	if ( !multiview || pass == RENDER_PASS_SCREENMAP || pass == RENDER_PASS_SHADOWTILE ||
		pass == RENDER_PASS_HUD || pass == RENDER_PASS_DESKTOP ) return 0;
	if ( pass == RENDER_PASS_MONO_MAIN || pass == RENDER_PASS_MONO_POST_SCENE ) return 1;
	return 3;
}

/* The post-scene passes blend coronas and 2D into the resolved scene image over a cleared depth, not the world's. */
static ID_INLINE qboolean VK_PassIsPostScene( renderPass_t pass ) {
	return pass == RENDER_PASS_POST_SCENE || pass == RENDER_PASS_MONO_POST_SCENE;
}

/* The virtual-screen composition, into the scene image or straight into the eye pass; its eye matrices need no Y flip. */
static ID_INLINE qboolean VK_PassIsVRScreen( renderPass_t pass ) {
	return pass == RENDER_PASS_VR_SCREEN || pass == RENDER_PASS_VR_SCREEN_EYE;
}

/* NVIDIA bug 6413598 drops multiview point fragments. The array-view probe
 * uses triangle topology and omits PointSize. */
static ID_INLINE int VK_FlareProbeTriangles( int multiview, renderPass_t pass ) {
	return VK_PassViewMask( multiview, pass ) != 0;
}

/* How a frame finishes: flatscreen or direct mode, the stereo eye pass, or the mono capture pass. */
typedef enum { VK_POST_FLOW_LEGACY, VK_POST_FLOW_WORLD, VK_POST_FLOW_SCREEN } vkPostFlow_t;

/* Mono sources reuse the XR array images with their own pass, framebuffer and pipelines. */
typedef struct {
	qboolean sourceActive;
	struct {
		VkRenderPass main, post_scene, output;
		VkRenderPass blur[VK_NUM_BLOOM_PASSES * 2];
	} pass;
	struct {
		VkFramebuffer main, post_scene, output;
		VkFramebuffer blur[VK_NUM_BLOOM_PASSES * 2];
	} framebuffer;
	struct {
		VkPipeline composite;
		VkPipeline blur[VK_NUM_BLOOM_PASSES * 2];
	} pipeline;
} vkMonoTargets_t;

typedef struct {
	Vk_Shader_Type shader_type;
	unsigned int state_bits; // GLS_XXX flags
	cullType_t face_culling;
	qboolean polygon_offset;
	qboolean mirror;
	Vk_Shadow_Phase shadow_phase;
	Vk_Primitive_Topology primitives;
	int line_width;
	int fog_stage; // off, fog-in / fog-out
	int abs_light;
	int allow_discard;
	int hud_coverage; // 0: material alpha, 1: opaque coverage, 2: preserve coverage
	int scene_alpha; // scene image alpha: 0 stays 1, 1 written for a later stage that reads it, 2 written back to 1, 3 lowered by a 2D draw's destination factor
	int stencil_mark; // mark entity pixels with stencil bit 0x80
	int acff; // none, rgb, rgba, alpha
	int shadowtile; // 1: caster depth into R, 2: first world surface into G; both MIN-blended
	struct {
		byte rgb;
		byte alpha;
	} color;
} Vk_Pipeline_Def;

typedef struct VK_Pipeline {
	Vk_Pipeline_Def def;
	VkPipeline handle[ RENDER_PASS_COUNT ];
} VK_Pipeline_t;

// this structure must be in sync with shader uniforms!
typedef struct vkUniform_s {
	// light/env parameters:
	vec4_t eyePos;				// vertex
	union {
		struct {
			vec4_t pos;			// vertex: light origin
			vec4_t color;		// fragment: rgb + 1/(r*r)
			vec4_t vector;		// fragment: linear dynamic light
		} light;
		struct {
			vec4_t color[3];	// ent.color[3]
		} ent;
	};
	// fog parameters:
	vec4_t fogDistanceVector;	// vertex
	vec4_t fogDepthVector;		// vertex
	vec4_t fogEyeT;				// vertex
	vec4_t fogColor;			// fragment
} vkUniform_t;

#define TESS_XYZ   (1)
#define TESS_RGBA0 (2)
#define TESS_RGBA1 (4)
#define TESS_RGBA2 (8)
#define TESS_ST0   (16)
#define TESS_ST1   (32)
#define TESS_ST2   (64)
#define TESS_NNN   (128)
#define TESS_VPOS  (256)  // uniform with eyePos
#define TESS_ENV   (512)  // mark shader stage with environment mapping
#define TESS_ENT0  (1024) // uniform with ent.color[0]
#define TESS_ENT1  (2048) // uniform with ent.color[1]
#define TESS_ENT2  (4096) // uniform with ent.color[2]
#define TESS_OVERBRIGHT (8192) // upload tess.svars.overbright to binding 5 (lightingDiffuse HDR)
//
// Initialization.
//

// Initializes VK_Instance structure.
// After calling this function we get fully functional vulkan subsystem.
void vk_initialize( void );

// Called after initialization or renderer restart
void vk_init_descriptors( void );

// Shutdown vulkan subsystem by releasing resources acquired by Vk_Instance.
void vk_shutdown( refShutdownCode_t code );

// Releases vulkan resources allocated during program execution.
// This effectively puts vulkan subsystem into initial state (the state we have after vk_initialize call).
void vk_release_resources( void );

void vk_wait_idle( void );
void vk_save_pipeline_cache( void );
void vk_queue_wait_idle( void );

//
// Resources allocation.
//
void vk_create_image( image_t *image, int width, int height, int mip_levels );
void vk_upload_image_data( image_t *image, int x, int y, int width, int height, int miplevels, byte *pixels, int size, qboolean update );
void vk_update_cinematic_image( image_t *image, int client, int width, int height, byte *pixels );
void vk_update_descriptor_set( image_t *image, qboolean mipmap );
void vk_destroy_image_resources( VkImage *image, VkImageView *imageView );
void vk_update_attachment_descriptors( void );
void vk_update_screen_hud_descriptors( void );
void vk_destroy_samplers( void );

uint32_t vk_find_pipeline_ext( uint32_t base, const Vk_Pipeline_Def *def, qboolean use );
void vk_get_pipeline_def( uint32_t pipeline, Vk_Pipeline_Def *def );

typedef enum {
	VK_POST_CAPTURE,
	VK_POST_XR_COMPOSITE,
	VK_POST_XR_EYE_COMPOSITE,
	VK_POST_DESKTOP_COMPOSITE,
	VK_POST_SCREEN_MONO,
	VK_POST_MIRROR_CAPTURE_MONO,
	VK_POST_MIRROR_CAPTURE_LEFT,
	VK_POST_MIRROR_CAPTURE_RIGHT,
	VK_POST_SCREEN_LEFT,
	VK_POST_SCREEN_RIGHT,
	VK_POST_EYE_MIRROR_LEFT,
	VK_POST_EYE_MIRROR_RIGHT
} vkPostProgram_t;

void vk_create_post_process_pipeline( vkPostProgram_t program_index, uint32_t width, uint32_t height );
void vk_create_pipelines( void );

//
// Rendering setup.
//

void vk_clear_color( const vec4_t color );
void vk_hud_set_direct( qboolean enabled );
// While the overlay HUD is open: a 2D element's virtual-screen rectangle, and the current 3D icon view
void vk_hud_keep_2d( float x, float y, float w, float h );
void vk_hud_keep_view( void );
image_t *vk_screen_image( void );
void vk_clear_depth( qboolean clear_stencil );
void vk_begin_frame( void );
void vk_prepare_xr_models( qboolean create );
void vk_restore_xr_models( void );
void vk_end_frame( void );
void vk_present_frame( void );
qboolean RE_XRLoadingFrameDue( void );
qboolean RE_XRRedrawEnvironment( void );

void vk_end_render_pass( void );
void vk_begin_main_render_pass( void );
void vk_create_shadow_atlas( void );
void vk_begin_shadowtile_render_pass( void );
void vk_end_shadowtile_render_pass( void );
void vk_set_tile_viewport( const int rect[4] );

void vk_bind_pipeline( uint32_t pipeline );
void vk_bind_index( void );
void vk_bind_index_ext( const int numIndexes, const uint32_t*indexes );
void vk_bind_geometry( uint32_t flags );
void vk_bind_lighting( int stage, int bundle );
void vk_draw_geometry( Vk_Depth_Range depth_range, qboolean indexed );
void vk_draw_foveation_debug( void );
int vk_foveation_block_at( int eye, float ndcX, float ndcY );
void vk_foveation_hud_rect( const float rect[2][4], const qboolean valid[2] );
void vk_draw_dot( uint32_t storage_offset );

void vk_read_pixels( byte* buffer, uint32_t width, uint32_t height ); // screenshots
void vk_screenshot_size( int *width, int *height );
void vk_free_eyes( void );
void vk_begin_post_scene_pass( void );

qboolean vk_alloc_vbo( const byte *vbo_data, int vbo_size );
void vk_update_mvp( const float *m );
qboolean vk_overlay_target( void );

uint32_t vk_tess_index( uint32_t numIndexes, const void *src );
void vk_bind_index_buffer( VkBuffer buffer, uint32_t offset );
#ifdef USE_VBO
void vk_draw_indexed( uint32_t indexCount, uint32_t firstIndex );
#endif
void vk_reset_descriptor( int index );
void vk_update_descriptor( int index, VkDescriptorSet descriptor );
void vk_update_descriptor_offset( int index, uint32_t offset );

void vk_update_post_process_pipelines( void );

const char *vk_format_string( VkFormat format );

void VBO_PrepareQueues( void );
void VBO_RenderIBOItems( void );
void VBO_ClearQueue( void );

typedef struct {
	VkShaderModule gen[3][2][2][2];	   // tx[0,1,2], cl[0,1] env0[0,1] fog[0,1]
	VkShaderModule ident1[2][2][2];	   // tx[0,1], env0[0,1] fog[0,1]
	VkShaderModule fixed[2][2][2];	   // tx[0,1], env0[0,1] fog[0,1]
	VkShaderModule light[2];		   // fog[0,1]
	VkShaderModule overbright_vert[2]; // fog[0,1]
} vkVertexModules_t;

typedef struct vk_tess_s {
	VkCommandBuffer command_buffer;
	VkCommandBuffer hud_command_buffer;
	qboolean hud_begun;
	VkCommandBuffer shadow_command_buffer;
	qboolean shadow_recorded;
	qboolean gpu_time_armed, gpu_time_pending, gpu_time_mirror;
	unsigned gpu_time_generation;

	VkSemaphore image_acquired;
	uint32_t	swapchain_image_index;
	qboolean	swapchain_image_acquired;
#ifdef USE_UPLOAD_QUEUE
	VkSemaphore rendering_finished2;
#endif
	VkFence rendering_finished_fence;
	qboolean waitForFence;

	VkBuffer vertex_buffer;
	byte *vertex_buffer_ptr; // pointer to mapped vertex buffer
	uint32_t vertex_buffer_offset; // VkDeviceSize

	VkDescriptorSet uniform_descriptor;
	VkDescriptorSet storage_descriptor;
	uint32_t view_offset;
	qboolean view_valid;
	float view_matrices[2][16];
	uint32_t		uniform_read_offset;
	VkDeviceSize	buf_offset[8];
	VkDeviceSize	vbo_offset[8];

	VkBuffer		curr_index_buffer;
	uint32_t		curr_index_offset;

	struct {
		uint32_t		start, end;
		VkDescriptorSet	current[5]; // 0:uniform, 1:color0, 2:color1, 3:color2, 4:fog
		uint32_t		offset[1]; // 0 (uniform)
	} descriptor_set;

	Vk_Depth_Range		depth_range;
	VkPipeline			last_pipeline;

	uint32_t num_indexes; // value from most recent vk_bind_index() call

	float		emissive_factor;	// fragment push constant: 1.0 for additive 3D stages, else 0.0

} vk_tess_t;


// Vk_Instance contains engine-specific vulkan resources that persist entire renderer lifetime.
// This structure is initialized/deinitialized by vk_initialize/vk_shutdown functions correspondingly.
typedef struct {
	VkPhysicalDevice physical_device;
	/* Immutable for this device; refreshed by vk_initialize after every creation. */
	VkPhysicalDeviceLimits deviceLimits;
	VkFormatProperties screenFormatProperties;
	VkSurfaceFormatKHR base_format;
	VkSurfaceFormatKHR present_format;

	uint32_t queue_family_index;
	uint32_t timestampValidBits;
	VkDevice device;
	VkQueue queue;

	VkSwapchainKHR swapchain;
	uint32_t swapchain_image_count;
	VkImage swapchain_images[MAX_SWAPCHAIN_IMAGES];
	qboolean swapchain_images_inited[MAX_SWAPCHAIN_IMAGES];
	VkImageView swapchain_image_views[MAX_SWAPCHAIN_IMAGES];
	VkSemaphore swapchain_rendering_finished[MAX_SWAPCHAIN_IMAGES];
	//uint32_t swapchain_image_index;

	VkCommandPool command_pool;
#ifdef USE_UPLOAD_QUEUE
	VkCommandBuffer staging_command_buffer;
#endif

	VkDeviceMemory image_memory[ MAX_ATTACHMENTS_IN_POOL ];
	uint32_t image_memory_count;

	struct {
		VkRenderPass main;
		VkRenderPass screenmap;
		VkRenderPass gamma;
		VkRenderPass capture;
		VkRenderPass blur[VK_NUM_BLOOM_PASSES*2]; // horizontal-vertical pairs
		VkRenderPass post_scene; // coronas and 2D blend into the resolved scene image before bloom and gamma
		VkRenderPass shadowtile;
	} render_pass;
	vkMonoTargets_t mono;

	VkDescriptorPool descriptor_pool;
	VkDescriptorPool target_descriptor_pool; /* never contains game image sets */
	qboolean multiview;
	vkPostFlow_t postFlow;					// how this frame finishes; decided when it begins
	qboolean postOpen;						// the flow's post pass has begun
	qboolean repeatScreen;					// this frame recomposes the last captured screen: no capture
	VkDescriptorSetLayout set_layout_sampler;	// combined image sampler
	VkDescriptorSetLayout set_layout_uniform;	// dynamic uniform buffer
	VkDescriptorSetLayout set_layout_storage;	// feedback buffer
	VkDescriptorSetLayout set_layout_composite;	// scene, emissive and bloom levels in one set

	VkPipelineLayout pipeline_layout;			// default shaders
	VkPipelineLayout pipeline_layout_storage;	// flare test shader layout
	VkPipelineLayout pipeline_layout_post_process;	// post-processing
	VkPipelineLayout pipeline_layout_composite;	// scene, bloom and gamma in one draw

	VkDescriptorSet color_descriptor;
	VkDescriptorSet emissive_descriptor;
	VkDescriptorSet composite_descriptor;

	VkImage color_image;
	VkImageView color_image_view;
	struct {
		VkImage image;
		VkImageView view;
		VkImageView unorm_view;				// the eye pass writes encoded values through this
		VkRenderPass pass;
		VkFramebuffer framebuffer;
		VkPipeline composite_pipeline;		// scene, bloom gated by transmittance, and gamma
		VkPipeline screen_mono_pipeline;
		VkPipeline screen_mirror_eye[2];
		VkPipeline eye_mirror[2];			// desktop mirror of the finished eye image
		VkPipeline capture_mono, capture_eye[2];
		VkFormat format;					// swapchain format when it is sRGB, else the blit source format
		VkRenderPass eye_pass;				// output pass writing the acquired swapchain image
		// plain sRGB swapchain (no MUTABLE_FORMAT); the eye pass writes linear values to it, and only for world frames nothing reads back
		qboolean plain;
		VkPipeline eye_composite_pipeline;	// the composite against the plain eye pass
		uint32_t eye_count;
		VkImage eye_image[VK_XR_DIRECT_MAX_IMAGES];
		VkImageView eye_view[VK_XR_DIRECT_MAX_IMAGES];
		VkDescriptorSet eye_descriptor[VK_XR_DIRECT_MAX_IMAGES];
		VkDescriptorSet descriptor;			// the blit fallback image
		VkFramebuffer eye_framebuffer[VK_XR_DIRECT_MAX_IMAGES];
		// the virtual-screen composition writes the same targets over a depth buffer
		VkRenderPass screen_pass, screen_eye_pass;
		VkFramebuffer screen_framebuffer;
		VkFramebuffer screen_eye_framebuffer[VK_XR_DIRECT_MAX_IMAGES];
	} xr_output;
	// Direct mode: one target per XR swapchain image; idle stands in while none is acquired.
	struct {
		VkFormat imageFormat;
		VkFormat viewFormat;
		VkFormatProperties imageFormatProperties;
		uint32_t count;
		struct vkXRDirectTarget_s {
			VkImage image;
			VkImageView view;
			VkFramebuffer main, mono, screen;
			VkDescriptorSet descriptor;
		} target[VK_XR_DIRECT_MAX_IMAGES], idle;
	} xr_direct;

	VkImage emissive_image;
	VkImageView emissive_image_view;
	VkImage emissive_image_msaa;
	VkImageView emissive_image_view_msaa;

	VkImage bloom_image[1+VK_NUM_BLOOM_PASSES*2];
	VkImageView bloom_image_view[1+VK_NUM_BLOOM_PASSES*2];

	VkDescriptorSet bloom_image_descriptor[1+VK_NUM_BLOOM_PASSES*2];

	VkImage depth_image;
	VkImageView depth_image_view;

	VkImage post_depth;			// transient single-sample depth for post-scene 3D icons and the virtual-screen composition
	VkImageView post_depth_view;

	VkImage msaa_image;
	VkImageView msaa_image_view;

	// screenMap
	struct {
		VkDescriptorSet color_descriptor;
		VkImage color_image;
		VkImageView color_image_view;

		VkImage color_image_msaa;
		VkImageView color_image_view_msaa;

		VkImage depth_image;
		VkImageView depth_image_view;

	} screenMap;

	struct {
		VkImage image;
		VkImageView image_view;
	} capture;

	struct {
		VkDescriptorSet descriptor;
		VkImage image;
		VkImageView image_view;
	} shadowAtlas;

	struct {
		VkFramebuffer blur[VK_NUM_BLOOM_PASSES*2];
		VkFramebuffer main[MAX_SWAPCHAIN_IMAGES];
		VkFramebuffer post_scene;
		VkFramebuffer gamma[MAX_SWAPCHAIN_IMAGES];
		VkFramebuffer screenmap;
		VkFramebuffer capture;
		VkFramebuffer shadowtile;
	} framebuffers;

#ifdef USE_UPLOAD_QUEUE
	VkSemaphore rendering_finished;	// reference to vk.cmd->rendering_finished2
	VkSemaphore image_uploaded2;
	VkSemaphore image_uploaded;		// reference to vk.image_uploaded2
#endif

	vk_tess_t tess[ NUM_COMMAND_BUFFERS ], *cmd;
	int cmd_index;

	struct {
		VkBuffer		buffer;
		byte			*buffer_ptr;
		VkDeviceMemory	memory;
		VkDescriptorSet	descriptor;
	} storage;

	uint32_t uniform_item_size;
	uint32_t uniform_alignment;
	uint32_t storage_alignment;

	struct {
		VkBuffer vertex_buffer;
		VkDeviceMemory	buffer_memory;
	} vbo;

	// host visible memory that holds vertex, index and uniform data
	VkDeviceMemory geometry_buffer_memory;
	VkDeviceSize geometry_buffer_size;
	VkDeviceSize geometry_buffer_size_new;

	// statistics
	struct {
		VkDeviceSize vertex_buffer_max;
		uint32_t push_size;
		uint32_t push_size_max;
	} stats;

	//
	// Shader modules.
	//
	struct {
		vkVertexModules_t vert, vert_mv;
		struct {
			// em index: [0] writes the location-1 emissive output, [1] omits it
			// (passes without the emissive attachment). fog stays the last
			// dimension: create_pipeline selects fog variants by fs_module++.
			VkShaderModule gen0_df;
			VkShaderModule gen[3][2][2][2]; // tx[0,1,2] cl[0,1] em[0,1] fog[0,1]
			VkShaderModule ident1[2][2][2]; // tx[0,1], em[0,1] fog[0,1]
			VkShaderModule fixed[2][2][2];  // tx[0,1], em[0,1] fog[0,1]
			VkShaderModule ent[1][2][2];    // tx[0], em[0,1] fog[0,1]
			VkShaderModule light[2][2][2];  // linear[0,1] em[0,1] fog[0,1]
			VkShaderModule overbright_frag[2][2]; // em[0,1] fog[0,1]
		} frag;

		VkShaderModule floor_grid_fs;
		VkShaderModule virtualscreen_fs;
		VkShaderModule virtualreflect_fs;
		VkShaderModule color_fs;
		VkShaderModule color_vs;
		VkShaderModule color_vs_mv, fog_vs_mv, dot_vs_mv, dot_fs_mv, dot_total_fs_mv;
		VkShaderModule blur_extract_fs_mv, blur_fs_mv, gamma_fs_array, gamma_composite_fs_mv;

		VkShaderModule blur_extract_fs;
		VkShaderModule blur_fs;

		VkShaderModule gamma_fs;
		VkShaderModule gamma_composite_fs;
		VkShaderModule gamma_vs;

		VkShaderModule fog_fs;
		VkShaderModule fog_vs;

		VkShaderModule dot_fs;
		VkShaderModule dot_vs;

		VkShaderModule shadowtile_cast_vs, shadowtile_cast_fs;
		VkShaderModule shadowtile_recv_vs, shadowtile_recv_vs_mv, shadowtile_recv_fs;
		VkShaderModule shadowtile_cut_vs, shadowtile_cut_fs;
		VkShaderModule shadowtile_recv_cut_vs, shadowtile_recv_cut_vs_mv, shadowtile_recv_cut_fs;
	} modules;

	VkPipelineCache pipelineCache;

	VK_Pipeline_t pipelines[ MAX_VK_PIPELINES ];
	uint32_t pipelines_count;
	uint32_t pipelines_world_base;

	// pipeline statistics
	int32_t pipeline_create_count;

	//
	// Standard pipelines.
	//
	uint32_t skybox_pipeline;

	// dim 0: 0 - front side, 1 - back size
	// dim 1: 0 - normal view, 1 - mirror view
	uint32_t shadow_volume_pipelines[2][2];
	uint32_t shadow_finish_pipeline;

	// cg_shadows 4: index 0 casters into R, 1 receiver depth into G; receivers by mirror view
	uint32_t shadowtile_cast_pipeline[2];
	uint32_t shadowtile_recv_pipeline[2];
	uint32_t shadowtile_cut_depth_pipeline;
	uint32_t shadowtile_recv_cut_pipeline[2];

	// dim 0 is based on fogPass_t: 0 - corresponds to FP_EQUAL, 1 - corresponds to FP_LE.
	// dim 1 is directly a cullType_t enum value.
	// dim 2 is a polygon offset value (0 - off, 1 - on).
	uint32_t fog_pipelines[2][3][2];

	// dim 0 is based on dlight additive flag: 0 - not additive, 1 - additive
	// dim 1 is directly a cullType_t enum value.
	// dim 2 is a polygon offset value (0 - off, 1 - on).
#ifdef USE_LEGACY_DLIGHTS
	uint32_t dlight_pipelines[2][3][2];
#endif

	// cullType[3], polygonOffset[2], fogStage[2], absLight[2]
#ifdef USE_PMLIGHT
	uint32_t dlight_pipelines_x[3][2][2][2];
	uint32_t dlight1_pipelines_x[3][2][2][2];
#endif

	// debug visualization pipelines
	uint32_t tris_debug_pipeline;
	uint32_t tris_mirror_debug_pipeline;
	uint32_t tris_debug_green_pipeline;
	uint32_t tris_mirror_debug_green_pipeline;
	uint32_t tris_debug_red_pipeline;
	uint32_t tris_mirror_debug_red_pipeline;

	uint32_t normals_debug_pipeline;
	uint32_t surface_debug_pipeline_solid;
	uint32_t surface_debug_pipeline_outline;
	uint32_t images_debug_pipeline;
	uint32_t images_debug_pipeline2;
	uint32_t surface_beam_pipeline;
	uint32_t surface_axis_pipeline;
	uint32_t dot_pipeline;
	uint32_t dot_total_pipeline; // multiview probe that counts every fragment it draws

	VkPipeline gamma_composite_pipeline;	// flatscreen scene, bloom and gamma in one draw
	VkPipeline capture_pipeline;
	VkPipeline blur_pipeline[VK_NUM_BLOOM_PASSES*2]; // horizontal & vertical pairs

	uint32_t frame_count;
	qboolean active;
	qboolean wideLines;
	qboolean samplerAnisotropy;
	qboolean fragmentStores;
	qboolean depthClamp;
	qboolean dedicatedAllocation;
	qboolean imageFormatList;				// MUTABLE_FORMAT images can declare their view formats
	qboolean debugMarkers;

	float maxAnisotropy;
	float maxLod;

	VkFormat color_format;
	VkFormat mainColorFormat; // main pass color: color_format, or the XR image view's format in direct mode
	VkFormat capture_format;
	VkFormat depth_format;
	VkFormat bloom_format;

	VkImageLayout initSwapchainLayout;

	qboolean clearAttachment;		// requires VK_IMAGE_USAGE_TRANSFER_DST_BIT for swapchains
	qboolean fboActive;
	qboolean xrDirect; // VR with the scene pass on the XR swapchain image
	qboolean blitEnabled;
	qboolean hdrColorspaceExt;	// VK_EXT_swapchain_colorspace enabled at instance creation
	qboolean hdrActive;		// scRGB FP16 HDR swapchain selected and in use
	int hdrOsState;			// detected OS HDR switch state (osHdrState_t)
	qboolean hdrDesktopCapable;	// the desktop surface can show HDR, whether or not it was requested
	qboolean msaaActive;

	qboolean offscreenRender;

	qboolean windowAdjusted;
	int		blitX0;
	int		blitY0;
	int		blitFilter;

	uint32_t renderWidth;
	uint32_t renderHeight;
	uint32_t sceneWidth, sceneHeight; /* per-eye physical extent in XR, single-view extent in flat */

	float renderScaleX;
	float renderScaleY;

	renderPass_t renderPassIndex;
	int tileRect[4]; // viewport and scissor in the shadow atlas while in RENDER_PASS_SHADOWTILE

	uint32_t screenMapWidth;
	uint32_t screenMapHeight;
	uint32_t screenMapSamples;

	uint32_t image_chunk_size;

	uint32_t maxBoundDescriptorSets;

#ifdef USE_UPLOAD_QUEUE
	VkFence aux_fence;
	qboolean aux_fence_wait;
#endif

	struct staging_buffer_s {
		VkBuffer handle;
		VkDeviceMemory memory;
		VkDeviceSize size;
		byte *ptr; // pointer to mapped staging buffer
#ifdef USE_UPLOAD_QUEUE
		VkDeviceSize offset;
#endif
	} staging_buffer;

	struct cinematic_upload_s {
		VkBuffer buffer;
		VkDeviceMemory memory;
		byte *ptr;
		VkDeviceSize size;
		VkCommandBuffer command_buffer;
		VkFence fence;
		qboolean pending;
	} cinematic[ MAX_VIDEO_HANDLES ];

	struct samplers_s {
		int count;
		Vk_Sampler_Def def[MAX_VK_SAMPLERS];
		VkSampler handle[MAX_VK_SAMPLERS];
		int filter_min;
		int filter_max;
	} samplers;

	struct defaults_t {
		VkDeviceSize staging_size;
		VkDeviceSize geometry_size;
	} defaults;

	char driverNote[200];

} Vk_Instance;

typedef struct {
	VkDeviceMemory memory;
	VkDeviceSize used;
} ImageChunk;

// Vk_World contains vulkan resources/state requested by the game code.
// It is reinitialized on a map change.
typedef struct {
	//
	// Memory allocations.
	//
	int num_image_chunks;
	ImageChunk image_chunks[MAX_IMAGE_CHUNKS];

	//
	// State.
	//

	// Descriptor sets corresponding to bound texture images.
	//VkDescriptorSet current_descriptor_sets[ MAX_TEXTURE_UNITS ];

	// This flag is used to decide whether framebuffer's depth attachment should be cleared
	// with vmCmdClearAttachment (dirty_depth_attachment != 0), or it have just been
	// cleared by render pass instance clear op (dirty_depth_attachment == 0).
	int dirty_depth_attachment;

	float modelview_transform[16];
} Vk_World;

extern Vk_Instance	vk;				// shouldn't be cleared during ref re-init
extern Vk_World		vk_world;		// this data is cleared during ref re-init

struct vkXRDirectTarget_s *vk_xr_direct_target( void );
