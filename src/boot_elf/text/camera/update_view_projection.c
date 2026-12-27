#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/camera/update_view_projection.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vu0.h"
#include "structs/globals_render.h"
#include "structs/globals_ui.h"
#include "structs/camera_types.h"
#include "structs/render_types.h"
#include "structs/ui_types.h"
#include "structs/collision_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 382780.c's earlier functions (tools/port_from_us.py) */
extern f32 fast_cos(f32);
extern void view_projection_setup();
void copy_qwords(void *, void *, s32);
s32 func_00381C88(void *, s32, s32, s32);
extern f32 camera_track_damping, camera_track_stiffness, camera_track_state32_stiffness;
extern s32 game_mode;
extern void copy_qwords();
extern s32 split_screen_mode;
extern s32 screen_center_x_00385400, screen_center_y_00385400, screen_offset_x_00385400, screen_offset_y_00385400;
extern f32 reticle_size_scale, reticle_size_max, reticle_size_min, reticle_fade_speed, reticle_outer_ring_angle, reticle_spin_speed, reticle_gauge_ref_health, reticle_gauge_arc_scale;
extern s32 reticle_ring_colours, reticle_ring_faded_colours;
extern s32 reticle_gauge_texture, reticle_gauge_outer_colour_0, reticle_gauge_outer_colour_1, reticle_gauge_outer_colour_2, reticle_gauge_outer_colour_3, reticle_gauge_inner_scale, reticle_gauge_outer_scale, reticle_gauge_back_colour, reticle_gauge_fill_colour;
extern s32 screen_offset_x_00385A98, screen_offset_y_00385A98;
extern f32 fast_atan2(f32, f32);
extern s32 screen_width_00386108, screen_height_00386108, screen_offset_x_00386108, screen_offset_y_00386108;
extern u8 fog_color_r, fog_color_g, fog_color_b;
extern f32 fog_near_distance, fog_far_distance, fog_near_intensity, fog_far_intensity;
extern struct RenderViewState render_view_state;
extern u8 underwater_fog_red, underwater_fog_green, underwater_fog_blue, fog_color_r, fog_color_g, fog_color_b;
extern f32 underwater_fog_near_distance, underwater_fog_far_distance, underwater_fog_near_intensity, underwater_fog_far_intensity, fog_near_distance, fog_far_distance, fog_near_intensity, fog_far_intensity;
extern s32 D_001DA5D0, D_001D9C58;
extern struct OcclusionDirectionTableAlt *occlusion_octant_table, *occlusion_direction_table, *occlusion_direction_table_alt;
extern void fill_words();
extern s32 screen_width_00387648, screen_height_00387648, screen_center_x_00387648, screen_center_y_00387648;
extern s32 screen_offset_x_00387648, screen_offset_y_00387648, gs_window_right, gs_window_bottom;

/* localdecomp:start func_003877A0 */
/* from rac2-decomp's func_0027AB40 */
typedef union {
    vu0_q q;
    f32 f[4];
    s32 i[4];
} ViewQuad;
typedef struct {
    s32 fog_color; s32 unk_04; s32 unk_08; s32 unk_0C;     /* 0x00 */
    ViewQuad regs[5];                               /* 0x10 */
    ViewQuad gif[4];                                /* 0x60 */
    f32 near_clip, far_clip, aspect_x, aspect_y;      /* 0xA0 */
    ViewQuad fov;                                   /* 0xB0 */
    f32 proj[16];                                     /* 0xC0 */
    f32 proj2[16];                                    /* 0x100 */
    f32 proj3[16];                                    /* 0x140 */
    ViewQuad inverse_screen_scale;                  /* 0x180 */
    ViewQuad screen_scale;                          /* 0x190 */
    ViewQuad screen_bias;                           /* 0x1A0 */
    ViewQuad inverse_projection_scale;              /* 0x1B0 */
    ViewQuad viewport_aspect;                       /* 0x1C0 */
    ViewQuad inverse_viewport_aspect;               /* 0x1D0 */
    ViewQuad aspect_scale;                          /* 0x1E0 */
    ViewQuad clip_scale;                            /* 0x1F0 */
    ViewQuad clip_distances;                        /* 0x200 */
    f32 half_width, half_height, scr_x, scr_y;        /* 0x210 */
    f32 fog_mul, fog_add, fog_near_dist, fog_far_dist; /* 0x220 */
    f32 fog_slope, fog_base, fog_near_int, fog_far_int; /* 0x230 */
    u8 pad240[0x28];
    s32 unk_268;                                         /* 0x268 */
} ViewProjectionBlock;
typedef struct {
    /* 0x00 */ u8 pad[0x28];
    /* 0x28 */ s32 mul;
    /* 0x2C */ s32 max;
    /* 0x30 */ s32 far_int;
    /* 0x34 */ s32 near_int;
    /* 0x38 */ u8 pad38[8];
    /* 0x40 */ ViewQuad scale;
    /* 0x50 */ ViewQuad bias;
} RendererFogConstants;
typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ s32 mul;
    /* 0x14 */ s32 far_int;
    /* 0x18 */ s32 near_int;
    /* 0x1C */ u8 pad1c[0x44];
    /* 0x60 */ ViewQuad constants[3];
    /* 0x90 */ u8 pad90[0x10];
    /* 0xA0 */ s32 x, y;
} T_003873C0;

extern ViewProjectionBlock render_view_state_003877A0;
extern struct DisplayIs50hz display_is_50hz_003877A0;
extern ViewQuad view_clip_constants[4];
extern f32 D_001D9A10[];
extern f32 D_00335D50[];
extern f32 D_001D7B10;
__asm__(".extern D_001D7B10, 16");
extern RendererFogConstants D_00335150;
extern RendererFogConstants D_00335100;
extern T_003873C0 D_00334F00;
extern f32 D_001D75A0[4];
extern void tfrag_build_distance_blend_table(void);
extern void copy_memory_aligned();

/* Recomputes the view's derived values from its field of view, screen size and fog range: the
   vertical field of view (adjusted for PAL and widescreen), the clip scales, the fog ramp and
   the projection matrices. It then copies the results into the constant blocks that the
   renderers read. */
void view_projection_setup(void) {
    ViewProjectionBlock *view;
    ViewProjectionBlock *clip_view;
    f32 depth_scale;
    f32 depth_bias;
    f32 horizontal_clip_scale;
    f32 vertical_clip_scale;
    f32 fog_distance_range;
    f32 fog_intensity_range;
    f32 fog_distance_slope;
    f32 near_clip;
    f32 far_clip;
    f32 fog_multiplier;
    f32 projection_fog_multiplier;
    f32 horizontal_fov;
    f32 vertical_fov;
    f32 viewport_width;
    f32 viewport_height;
    s32 near_bits;
    s32 far_bits;
    s32 mul_bits;

    depth_scale = -8388080.0f;
    depth_bias = 8388112.0f;
    if (display_is_50hz_003877A0.state != 0) {
        render_view_state_003877A0.fov.f[1] = render_view_state_003877A0.fov.f[0] * 0.756f;
    } else {
        render_view_state_003877A0.fov.f[1] = render_view_state_003877A0.fov.f[0] * 0.775f;
    }
    if (display_is_50hz_003877A0.unk_AD || (split_screen_mode == 1 && render_view_state_003877A0.unk_268 != 0)) {
        render_view_state_003877A0.fov.f[1] /= 1.3333333f;
    }
    view = &render_view_state_003877A0;
    view->aspect_x = view->scr_x / view->half_width;
    view->aspect_y = view->scr_y / view->half_height;
    view->fov.f[2] = 1.0f / fast_cos(fast_atan2(1.0f, view->fov.f[0]));
    view->fov.f[3] = 1.0f / fast_cos(fast_atan2(1.0f, view->fov.f[1]));
    horizontal_clip_scale = 1.0f / fast_cos(fast_atan2(1.0f, view->fov.f[0] * view->aspect_x));
    vertical_clip_scale = 1.0f / fast_cos(fast_atan2(1.0f, view->fov.f[1] * view->aspect_y));
    horizontal_clip_scale /= view->fov.f[2];
    vertical_clip_scale /= view->fov.f[3];
    horizontal_clip_scale += vertical_clip_scale;
    horizontal_clip_scale *= 0.5f;
    if (game_mode == 2 && view->fov.f[0] < 0.62f)
        horizontal_clip_scale *= 1.15f;
    clip_view = &render_view_state_003877A0;
    clip_view->aspect_scale.f[2] = 1.0f / clip_view->aspect_x;
    clip_view->aspect_scale.f[3] = 1.0f / clip_view->aspect_y;
    clip_view->clip_scale.f[0] = clip_view->fov.f[2];
    clip_view->clip_scale.f[1] = clip_view->fov.f[3];
    clip_view->clip_scale.f[2] = horizontal_clip_scale;
    clip_view->clip_distances.f[0] = clip_view->far_clip;
    clip_view->clip_distances.f[1] = clip_view->near_clip;
    clip_view->aspect_scale.f[0] = clip_view->aspect_x;
    clip_view->aspect_scale.f[1] = clip_view->aspect_y;
    view_clip_constants[0].q = clip_view->fov.q;
    view_clip_constants[1].q = clip_view->aspect_scale.q;
    view_clip_constants[2].q = clip_view->clip_scale.q;
    view_clip_constants[3].q = clip_view->clip_distances.q;

    if (clip_view->fog_far_dist < clip_view->fog_near_dist + 1024.0f)
        clip_view->fog_far_dist = clip_view->fog_near_dist + 1024.0f;

    far_bits = *(s32 *)&clip_view->fog_far_int;
    near_bits = *(s32 *)&clip_view->fog_near_int;
    fog_distance_range = clip_view->fog_far_dist - clip_view->fog_near_dist;
    fog_intensity_range = clip_view->fog_far_int - clip_view->fog_near_int;
    fog_multiplier = fog_intensity_range * clip_view->near_clip / fog_distance_range;
    fog_distance_slope = fog_intensity_range / (fog_distance_range / 1024.0f);
    clip_view->fog_add =
        (clip_view->fog_near_int * clip_view->fog_far_dist - clip_view->fog_far_int * clip_view->fog_near_dist) /
        fog_distance_range;
    clip_view->fog_slope = fog_distance_slope;
    clip_view->fog_base = clip_view->fog_near_int - clip_view->fog_near_dist / 1024.0f * fog_distance_slope;
    clip_view->fog_mul = fog_multiplier;
    D_001D7B10 = fog_multiplier;
    D_00335D50[0] = fog_multiplier;
    D_001D9A10[0] = fog_multiplier;
    mul_bits = *(s32 *)&clip_view->fog_mul;
    D_00334F00.mul = mul_bits;
    D_00334F00.far_int = far_bits;
    D_00334F00.near_int = near_bits;
    D_00335100.mul = mul_bits;
    D_00335100.far_int = far_bits;
    D_00335100.near_int = near_bits;
    D_00335150.mul = mul_bits;
    D_00335150.far_int = far_bits;
    D_00335150.near_int = near_bits;
    D_00335100.max = 0x437EFFFF;
    D_00335150.max = 0x437EFFFF;
    tfrag_build_distance_blend_table();

    near_clip = clip_view->near_clip;
    far_clip = clip_view->far_clip;
    horizontal_fov = clip_view->fov.f[0];
    vertical_fov = clip_view->fov.f[1];
    viewport_width = clip_view->half_width;
    viewport_height = clip_view->half_height;
    projection_fog_multiplier = clip_view->fog_mul;
    D_001D75A0[0] = 0.5f / 210000.0f;
    D_001D75A0[1] = -0.5f / 210000.0f;
    D_001D75A0[2] = 0.5f;
    D_001D75A0[3] = viewport_width / (horizontal_fov * 210000.0f);
    clip_view->proj[0] = viewport_width / (horizontal_fov * near_clip);
    clip_view->proj[1] = 0.0f;
    clip_view->proj[2] = 0.0f;
    clip_view->proj[3] = 0.0f;
    clip_view->proj[4] = 0.0f;
    clip_view->proj[5] = viewport_height / (vertical_fov * near_clip);
    clip_view->proj[6] = 0.0f;
    clip_view->proj[7] = 0.0f;
    clip_view->proj[8] = 0.0f;
    clip_view->proj[9] = 0.0f;
    clip_view->proj[10] = (far_clip + near_clip) / (near_clip * (far_clip - near_clip)) * depth_scale;
    clip_view->proj[11] = 1.0f / near_clip * projection_fog_multiplier;
    clip_view->proj[12] = 0.0f;
    clip_view->proj[13] = 0.0f;
    clip_view->proj[14] = -2.0f * near_clip * far_clip / (near_clip * (far_clip - near_clip)) * depth_scale;
    clip_view->proj[15] = 0.0f;
    copy_memory_aligned(clip_view->proj2, clip_view->proj, 0x40);
    clip_view->proj2[11] = 1.0f / clip_view->near_clip;
    copy_memory_aligned(clip_view->proj3, clip_view->proj2, 0x40);
    clip_view->proj3[0] /= clip_view->scr_x;
    clip_view->proj3[5] /= clip_view->scr_y;
    clip_view->proj3[10] /= depth_scale;
    clip_view->proj3[14] /= depth_scale;
    clip_view->inverse_screen_scale.f[0] = 1.0f / clip_view->scr_x;
    clip_view->inverse_screen_scale.f[1] = 1.0f / clip_view->scr_y;
    clip_view->inverse_screen_scale.f[2] = 1.0f / depth_scale;
    clip_view->inverse_screen_scale.f[3] = 1.0f / clip_view->fog_mul;
    clip_view->screen_scale.f[0] = clip_view->scr_x;
    clip_view->screen_scale.f[1] = clip_view->scr_y;
    clip_view->screen_scale.f[2] = depth_scale;
    clip_view->screen_scale.f[3] = clip_view->fog_mul;
    clip_view->inverse_projection_scale.f[0] = clip_view->scr_x / clip_view->proj[0];
    clip_view->inverse_projection_scale.f[1] = clip_view->scr_y / clip_view->proj[5];
    clip_view->inverse_projection_scale.f[2] = depth_scale / clip_view->proj[10];
    clip_view->inverse_projection_scale.f[3] = clip_view->fog_mul;
    clip_view->screen_bias.f[2] = depth_bias;
    clip_view->screen_bias.f[3] = clip_view->fog_add;
    clip_view->viewport_aspect.f[0] = clip_view->scr_x / clip_view->half_width;
    clip_view->viewport_aspect.f[1] = clip_view->scr_y / clip_view->half_height;
    clip_view->viewport_aspect.f[2] = 1.0f;
    clip_view->viewport_aspect.f[3] = 1.0f;
    clip_view->inverse_viewport_aspect.f[0] = 1.0f / clip_view->viewport_aspect.f[0];
    clip_view->inverse_viewport_aspect.f[1] = 1.0f / clip_view->viewport_aspect.f[1];
    clip_view->inverse_viewport_aspect.f[2] = 1.0f;
    clip_view->inverse_viewport_aspect.f[3] = 1.0f;
    clip_view->fog_color = *(s32 *)&clip_view->fog_far_int;
    clip_view->unk_04 = 0x103E4000;
    clip_view->unk_08 = 0xE;
    clip_view->unk_0C = 0;

    clip_view->gif[0].i[0] = *(s32 *)&clip_view->fog_mul;
    clip_view->gif[0].i[1] = 0x303E4000;
    clip_view->gif[0].i[2] = 0x412;
    clip_view->gif[0].i[3] = 0x303EC000;
    clip_view->gif[1].i[0] = *(s32 *)&clip_view->fog_mul;
    clip_view->gif[1].i[1] = 0x302E4000;
    clip_view->gif[1].i[2] = 0x412;
    clip_view->gif[1].i[3] = 0x302EC000;
    clip_view->gif[2].i[0] = *(s32 *)&clip_view->fog_mul;
    clip_view->gif[2].i[1] = 0x20364000;
    clip_view->gif[2].i[2] = 0x41;
    clip_view->gif[2].i[3] = 0;
    clip_view->gif[3].i[0] = *(s32 *)&clip_view->fog_mul;
    clip_view->gif[3].i[1] = 0x20264000;
    clip_view->gif[3].i[2] = 0x41;
    clip_view->gif[3].i[3] = 0;
    clip_view->regs[0].q = clip_view->gif[0].q;
    clip_view->regs[1].q = clip_view->viewport_aspect.q;
    clip_view->regs[2].q = clip_view->inverse_screen_scale.q;
    clip_view->regs[3].q = clip_view->screen_scale.q;
    clip_view->regs[4].q = clip_view->screen_bias.q;
    D_00334F00.constants[0].q = clip_view->screen_bias.q;
    D_00334F00.constants[1].q = clip_view->inverse_screen_scale.q;
    D_00334F00.constants[2].q = clip_view->screen_scale.q;
    D_00334F00.x = clip_view->viewport_aspect.i[0];
    D_00334F00.y = clip_view->viewport_aspect.i[1];
    D_00335150.scale.q = clip_view->screen_scale.q;
    D_00335150.bias.q = clip_view->screen_bias.q;
}
/* localdecomp:end func_003877A0 */

/* localdecomp:start func_00387EF8 */
typedef struct {
    /* 0x00 */ s32 display;
    /* 0x04 */ s32 depth;
    /* 0x08 */ s32 draw;
    /* 0x0C */ s32 tex_base;
    /* 0x10 */ s32 tex_base2;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
} Vram;
typedef struct {
    /* 0x000 */ u8 pad[0x150];
    /* 0x150 */ s16 display_width;
    /* 0x152 */ s16 display_height;
    /* 0x154 */ s16 psm;
    /* 0x156 */ s16 fbp0;
    /* 0x158 */ s16 storage_width;
    /* 0x15A */ s16 storage_height;
} VideoBufferConfig;
typedef struct {
    unsigned long pad0[2];
    unsigned long frame1, pad18, frame2, pad28, zbuf1, pad38, zbuf2, pad48, xyoffset1, pad58, xyoffset2;
} DrawEnvRegs;
typedef struct {
    /* 0x00 */ u8 b[0x60];
} GsLoadImagePacket;

extern Vram gs_buffer_addresses_00387EF8 __asm__("D_001A1ED0");
extern VideoBufferConfig screen_state __asm__("D_001CFEC0");
extern s32 display_is_50hz[];
extern s32 video_wide_buffer; __asm__(".extern D_001D5520, 16");
extern DrawEnvRegs draw_env_packet_00387EF8 __asm__("D_00142120");
extern unsigned long D_001422F0[];
extern unsigned long D_00142360[];
extern unsigned long gs_scissor_regs[];
extern u8 front_vram_clear_buffer[];
extern s32 vram_alloc_ptr; __asm__(".extern D_001D4BB0, 16");
extern s32 vram_alloc_base; __asm__(".extern D_001D4BB4, 16");
extern PointInCuboidScreenExtent screen_width_00387EF8 __asm__("D_001D4BC0") __attribute__((section(".sdata")));
extern void flush_cache_syscall(s32);
extern s32 WaitGsPathsIdle(s32, s32);
extern void sceGsSetDefLoadImage(GsLoadImagePacket *, s16, s16, s16, s16, s16, s16, s16);
extern void sceGsExecLoadImage(GsLoadImagePacket *, u8 *);
extern void gfx_init_buffers(s32, s32, s32, s32, s32, s32);
extern void gfx_put_draw_env(void);
extern void queue_clear_packet(s32);
extern void display_env_apply(void);
extern void fill_words(void *, s32, s32);
extern void screen_effects_init(void);

/* boot_elf's copy of frontbin's func_00387B18 and func_L39_00587A30 (rac2-decomp's func_0027B440, SetPalMode) */
void front_video_mode_setup(s32 clear) {
    GsLoadImagePacket load_image;
    s32 block_count;
    s32 i;
    unsigned long zbuf;
    unsigned long frame;

    flush_cache_syscall(0);
    if (display_is_50hz[0] != 0) {
        gs_buffer_addresses_00387EF8.draw = 0x100000;
        gs_buffer_addresses_00387EF8.depth = 0x1E0000;
        gs_buffer_addresses_00387EF8.display = 0;
        gs_buffer_addresses_00387EF8.tex_base = 0x2C0000;
        gfx_init_buffers(0x200, 0x1C0, 0x200, 0x200, 4, 0);
    } else if (video_wide_buffer != 0) {
        gs_buffer_addresses_00387EF8.draw = 0x118000;
        gs_buffer_addresses_00387EF8.depth = 0x1E8000;
        gs_buffer_addresses_00387EF8.display = 0;
        gs_buffer_addresses_00387EF8.tex_base = 0x2C0000;
        gfx_init_buffers(0x200, 0x1A0, 0x280, 0x1C0, 0, 0);
    } else {
        gs_buffer_addresses_00387EF8.draw = 0x118000;
        gs_buffer_addresses_00387EF8.depth = 0x1E8000;
        gs_buffer_addresses_00387EF8.display = 0;
        gs_buffer_addresses_00387EF8.tex_base = 0x2C0000;
        gfx_init_buffers(0x200, 0x1A0, 0x200, 0x1C0, 0, 0);
    }
    gs_buffer_addresses_00387EF8.tex_base2 = gs_buffer_addresses_00387EF8.tex_base;
    gs_buffer_addresses_00387EF8.unk_14 = gs_buffer_addresses_00387EF8.tex_base + 0x1000;
    gs_buffer_addresses_00387EF8.unk_18 = gs_buffer_addresses_00387EF8.tex_base + 0x1400;
    gs_buffer_addresses_00387EF8.unk_1C = gs_buffer_addresses_00387EF8.tex_base + 0x1800;
    gs_buffer_addresses_00387EF8.unk_20 = gs_buffer_addresses_00387EF8.tex_base + 0x1C00;
    screen_width_00387EF8.width = screen_state.display_width;
    screen_width_00387EF8.height = screen_state.display_height;
    screen_width_00387EF8.half_width = screen_width_00387EF8.width >> 1;
    screen_width_00387EF8.half_height = screen_width_00387EF8.height >> 1;
    screen_width_00387EF8.left = (0x800 - screen_width_00387EF8.half_width) << 4;
    screen_width_00387EF8.top = (0x800 - screen_width_00387EF8.half_height) << 4;
    screen_width_00387EF8.right = (screen_width_00387EF8.half_width + 0x800) << 4;
    screen_width_00387EF8.bottom = (screen_width_00387EF8.half_height + 0x800) << 4;
    ((ViewProjectionSetupView *)&render_view_state)->scissor.unk_00 = 0;
    ((ViewProjectionSetupView *)&render_view_state)->scissor.x1 = screen_width_00387EF8.width - 1;
    ((ViewProjectionSetupView *)&render_view_state)->scissor.y0 = 0;
    ((ViewProjectionSetupView *)&render_view_state)->scissor.y1 = screen_width_00387EF8.height - 1;
    frame = (gs_buffer_addresses_00387EF8.depth >> 13) | ((unsigned long)(screen_width_00387EF8.width >> 6) << 16);
    draw_env_packet_00387EF8.frame1 = frame;
    zbuf = (gs_buffer_addresses_00387EF8.draw >> 13) | 0x1000000;
    draw_env_packet_00387EF8.frame2 = frame;
    draw_env_packet_00387EF8.xyoffset1 = screen_width_00387EF8.left | ((unsigned long)screen_width_00387EF8.top << 32);
    draw_env_packet_00387EF8.zbuf1 = zbuf;
    draw_env_packet_00387EF8.zbuf2 = zbuf;
    draw_env_packet_00387EF8.xyoffset2 = screen_width_00387EF8.left | ((unsigned long)screen_width_00387EF8.top << 32);
    gs_scissor_regs[2] = ((ViewProjectionSetupView *)&render_view_state)->scissor.unk_00 | ((unsigned long)((ViewProjectionSetupView *)&render_view_state)->scissor.x1 << 16) | ((unsigned long)((ViewProjectionSetupView *)&render_view_state)->scissor.y0 << 32) | ((unsigned long)((ViewProjectionSetupView *)&render_view_state)->scissor.y1 << 48);
    D_00142360[0] = zbuf | ((unsigned long)0x8000 << 17);
    D_001422F0[0] = zbuf;
    gs_scissor_regs[4] = ((ViewProjectionSetupView *)&render_view_state)->scissor.unk_00 | ((unsigned long)((ViewProjectionSetupView *)&render_view_state)->scissor.x1 << 16) | ((unsigned long)((ViewProjectionSetupView *)&render_view_state)->scissor.y0 << 32) | ((unsigned long)((ViewProjectionSetupView *)&render_view_state)->scissor.y1 << 48);
    if (clear) {
        vram_alloc_ptr = gs_buffer_addresses_00387EF8.tex_base;
        vram_alloc_base = gs_buffer_addresses_00387EF8.tex_base;
        flush_cache_syscall(0);
        WaitGsPathsIdle(0, 0);
        flush_cache_syscall(0);
        gfx_put_draw_env();
        queue_clear_packet(0);
        flush_cache_syscall(0);
        WaitGsPathsIdle(0, 0);
        display_env_apply();
        fill_words(front_vram_clear_buffer, 0, 0x1000);
        block_count = (screen_state.storage_width * screen_state.storage_height) >> 10;
        for (i = 0; i < block_count; i++) {
            sceGsSetDefLoadImage(&load_image, i << 4, 1, 0, 0, 0, 32, 32);
            flush_cache_syscall(0);
            sceGsExecLoadImage(&load_image, front_vram_clear_buffer);
            WaitGsPathsIdle(0, 0);
        }
    }
    screen_effects_init();
}
/* localdecomp:end func_00387EF8 */
