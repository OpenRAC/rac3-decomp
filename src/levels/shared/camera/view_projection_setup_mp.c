#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/camera/view_projection_setup_mp.h"

/* localdecomp:start func_L39_005872D8 */
typedef int Q_005872D8 __attribute__((mode(TI)));
typedef union { Q_005872D8 q; f32 f[4]; s32 i[4]; } ViewVectorMp;
typedef struct {
    s32 fog_color; s32 unk4; s32 unk8; s32 unkC;     /* 0x00 */
    ViewVectorMp regs[5];                               /* 0x10 */
    ViewVectorMp gif[4];                                /* 0x60 */
    f32 near_clip, far_clip, aspect_x, aspect_y;      /* 0xA0 */
    ViewVectorMp fov;                                   /* 0xB0 */
    f32 proj[16];                                     /* 0xC0 */
    f32 proj2[16];                                    /* 0x100 */
    f32 proj3[16];                                    /* 0x140 */
    ViewVectorMp inverse_screen_scale;                  /* 0x180 */
    ViewVectorMp screen_scale;                          /* 0x190 */
    ViewVectorMp screen_bias;                           /* 0x1A0 */
    ViewVectorMp inverse_projection_scale;              /* 0x1B0 */
    ViewVectorMp viewport_aspect;                       /* 0x1C0 */
    ViewVectorMp inverse_viewport_aspect;               /* 0x1D0 */
    ViewVectorMp aspect_scale;                          /* 0x1E0 */
    ViewVectorMp clip_scale;                            /* 0x1F0 */
    ViewVectorMp clip_distances;                        /* 0x200 */
    f32 half_width, half_height, scr_x, scr_y;        /* 0x210 */
    f32 fog_mul, fog_add, fog_near_dist, fog_far_dist; /* 0x220 */
    f32 fog_slope, fog_base, fog_near_int, fog_far_int; /* 0x230 */
    u8 pad240[0x28];
    s32 f268;                                         /* 0x268 */
} ViewProjectionMp;
typedef struct { u8 pad[0x28]; s32 mul, max, far_int, near_int; u8 pad38[8]; ViewVectorMp scale, bias; } VuFogScaleTableMp;
typedef struct { u8 pad[0x10]; s32 mul, far_int, near_int; u8 pad1c[0x44]; ViewVectorMp constants[3]; u8 pad90[0x10]; s32 x, y; } VuViewConstantTableMp;

typedef struct { s32 pal; u8 pad4[0xA9]; u8 fAD; } ViewVideoSettingsMp;
extern s32 video_pal_flag_mp[];
extern s32 mp_last_local_player_index;
extern s32 mp_current_mode;
extern ViewVectorMp D_L39_0025D980_005872D8[4];
extern f32 D_L39_0049C150_005872D8[];
extern f32 D_L39_0049BD10_005872D8[];
extern f32 D_L39_00244890_005872D8;
extern VuFogScaleTableMp D_L39_0049B130_005872D8;
extern VuFogScaleTableMp D_L39_0049B0E0_005872D8;
extern VuViewConstantTableMp D_L39_0049A8C0_005872D8;
extern f32 D_L39_00244320_005872D8[4];
extern f32 fast_atan2(f32, f32);
extern f32 fast_cos(f32);
extern void tfrag_build_distance_blend_table(void);
extern void copy_memory_aligned(void *, void *, s32);

/* Rebuilds the view's projection: the vertical field of view from the horizontal one (PAL and
   widescreen change the ratio), the clip scales, the fog constants and the three projection
   matrices, and copies the results into the VU constant tables. */
void view_projection_setup_mp(void) {
    extern ViewProjectionMp mp_view_context_005872D8;
    ViewProjectionMp *view;
    ViewProjectionMp *clip_view;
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
    if (((ViewVideoSettingsMp *)video_pal_flag_mp)->pal != 0) {
        mp_view_context_005872D8.fov.f[1] = mp_view_context_005872D8.fov.f[0] * 0.756f;
    } else {
        mp_view_context_005872D8.fov.f[1] = mp_view_context_005872D8.fov.f[0] * 0.775f;
    }
    if (((ViewVideoSettingsMp *)video_pal_flag_mp)->fAD || (mp_last_local_player_index == 1 && mp_view_context_005872D8.f268 != 0)) {
        mp_view_context_005872D8.fov.f[1] /= 1.3333333f;
    }
    view = &mp_view_context_005872D8;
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
    if (mp_current_mode == 2 && view->fov.f[0] < 0.62f)
        horizontal_clip_scale *= 1.15f;
    clip_view = &mp_view_context_005872D8;
    clip_view->aspect_scale.f[2] = 1.0f / clip_view->aspect_x;
    clip_view->aspect_scale.f[3] = 1.0f / clip_view->aspect_y;
    clip_view->clip_scale.f[0] = clip_view->fov.f[2];
    clip_view->clip_scale.f[1] = clip_view->fov.f[3];
    clip_view->clip_scale.f[2] = horizontal_clip_scale;
    clip_view->clip_distances.f[0] = clip_view->far_clip;
    clip_view->clip_distances.f[1] = clip_view->near_clip;
    clip_view->aspect_scale.f[0] = clip_view->aspect_x;
    clip_view->aspect_scale.f[1] = clip_view->aspect_y;
    D_L39_0025D980_005872D8[0].q = clip_view->fov.q;
    D_L39_0025D980_005872D8[1].q = clip_view->aspect_scale.q;
    D_L39_0025D980_005872D8[2].q = clip_view->clip_scale.q;
    D_L39_0025D980_005872D8[3].q = clip_view->clip_distances.q;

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
    D_L39_00244890_005872D8 = fog_multiplier;
    D_L39_0049BD10_005872D8[0] = fog_multiplier;
    D_L39_0049C150_005872D8[0] = fog_multiplier;
    mul_bits = *(s32 *)&clip_view->fog_mul;
    D_L39_0049A8C0_005872D8.mul = mul_bits;
    D_L39_0049A8C0_005872D8.far_int = far_bits;
    D_L39_0049A8C0_005872D8.near_int = near_bits;
    D_L39_0049B0E0_005872D8.mul = mul_bits;
    D_L39_0049B0E0_005872D8.far_int = far_bits;
    D_L39_0049B0E0_005872D8.near_int = near_bits;
    D_L39_0049B130_005872D8.mul = mul_bits;
    D_L39_0049B130_005872D8.far_int = far_bits;
    D_L39_0049B130_005872D8.near_int = near_bits;
    D_L39_0049B0E0_005872D8.max = 0x437EFFFF;
    D_L39_0049B130_005872D8.max = 0x437EFFFF;
    tfrag_build_distance_blend_table();

    near_clip = clip_view->near_clip;
    far_clip = clip_view->far_clip;
    horizontal_fov = clip_view->fov.f[0];
    vertical_fov = clip_view->fov.f[1];
    viewport_width = clip_view->half_width;
    viewport_height = clip_view->half_height;
    projection_fog_multiplier = clip_view->fog_mul;
    D_L39_00244320_005872D8[0] = 0.5f / 210000.0f;
    D_L39_00244320_005872D8[1] = -0.5f / 210000.0f;
    D_L39_00244320_005872D8[2] = 0.5f;
    D_L39_00244320_005872D8[3] = viewport_width / (horizontal_fov * 210000.0f);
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
    clip_view->unk4 = 0x103E4000;
    clip_view->unk8 = 0xE;
    clip_view->unkC = 0;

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
    D_L39_0049A8C0_005872D8.constants[0].q = clip_view->screen_bias.q;
    D_L39_0049A8C0_005872D8.constants[1].q = clip_view->inverse_screen_scale.q;
    D_L39_0049A8C0_005872D8.constants[2].q = clip_view->screen_scale.q;
    D_L39_0049A8C0_005872D8.x = clip_view->viewport_aspect.i[0];
    D_L39_0049A8C0_005872D8.y = clip_view->viewport_aspect.i[1];
    D_L39_0049B130_005872D8.scale.q = clip_view->screen_scale.q;
    D_L39_0049B130_005872D8.bias.q = clip_view->screen_bias.q;
}
/* localdecomp:end func_L39_005872D8 */

/* localdecomp:start func_L39_00587A30 */
typedef struct { s32 display, frame, zbuffer, tex_base, f10, f14, f18, f1C, f20; } VramLayoutVideoMp;
typedef struct { u8 pad[0x150]; s16 display_width, display_height, psm, fbp0, storage_width, storage_height; } VideoStateSizesMp;
typedef struct { s32 x0, x1, y0, y1; } ScissorRectMp;
typedef struct { u8 pad[0x240]; ScissorRectMp scissor; } View_00587A30;
typedef struct {
    unsigned long pad0[2];
    unsigned long frame1, pad18, frame2, pad28, zbuf1, pad38, zbuf2, pad48, xyoffset1, pad58, xyoffset2;
} DrawEnvironmentRegistersMp;
typedef struct { u8 b[0x60]; } GsImageLoadPacketMp;

extern VramLayoutVideoMp mp_vram_layout;
extern VideoStateSizesMp mp_video_state;
extern s32 mp_player_settings[];
extern s32 video_mode_flag_mp; __asm__(".extern D_L39_002413A0, 16");
extern View_00587A30 mp_view_context;
extern DrawEnvironmentRegistersMp mp_draw_environment_packet;
extern unsigned long mp_writable_depth_buffer[];
extern unsigned long mp_masked_depth_buffer[];
extern unsigned long scissor_packet_mp[];
extern u8 vram_upload_buffer_mp[];
extern s32 vram_alloc_next_mp; __asm__(".extern D_L39_002402F0, 16");
extern s32 texture_allocation_base_mp; __asm__(".extern D_L39_002402F4, 16");
typedef struct { s32 width, height, half_width, half_height, left, top, right, bottom; } ScreenExtentMp;
extern ScreenExtentMp screen_width_l39 __attribute__((section(".sdata")));
extern void mp_flush_cache(s32);
extern s32 sce_gs_sync_path(s32, s32);
extern void sce_gs_set_def_load_image(GsImageLoadPacketMp *, s16, s16, s16, s16, s16, s16, s16);
extern void sce_gs_exec_load_image(GsImageLoadPacketMp *, u8 *);
extern void func_L39_00597230(s32, s32, s32, s32, s32, s32);
extern void gfx_put_draw_env_mp(void);
extern void queue_clear_packet(s32);
extern void draw_env_put_mp(void);
extern void fill_words(void *, s32, s32);
extern void screen_effects_init(void);

/* Sets up the video buffers for PAL, progressive or NTSC output: VRAM addresses, screen size and
   offsets, scissor and the FRAME, ZBUF and XYOFFSET registers of the draw environments. With
   clear set it also clears the buffers and zeroes all of VRAM through repeated uploads. From
   rac2-decomp's func_0027B440 (SetPalMode). */
void video_setup_mp(s32 clear) {
    GsImageLoadPacketMp load_image;
    s32 block_count;
    s32 i;
    unsigned long zbuf;
    unsigned long frame;

    mp_flush_cache(0);
    if (mp_player_settings[0] != 0) {
        mp_vram_layout.zbuffer = 0x100000;
        mp_vram_layout.frame = 0x1E0000;
        mp_vram_layout.display = 0;
        mp_vram_layout.tex_base = 0x2C0000;
        func_L39_00597230(0x200, 0x1C0, 0x200, 0x200, 4, 0);
    } else if (video_mode_flag_mp != 0) {
        mp_vram_layout.zbuffer = 0x118000;
        mp_vram_layout.frame = 0x1E8000;
        mp_vram_layout.display = 0;
        mp_vram_layout.tex_base = 0x2C0000;
        func_L39_00597230(0x200, 0x1A0, 0x280, 0x1C0, 0, 0);
    } else {
        mp_vram_layout.zbuffer = 0x118000;
        mp_vram_layout.frame = 0x1E8000;
        mp_vram_layout.display = 0;
        mp_vram_layout.tex_base = 0x2C0000;
        func_L39_00597230(0x200, 0x1A0, 0x200, 0x1C0, 0, 0);
    }
    mp_vram_layout.f10 = mp_vram_layout.tex_base;
    mp_vram_layout.f14 = mp_vram_layout.tex_base + 0x1000;
    mp_vram_layout.f18 = mp_vram_layout.tex_base + 0x1400;
    mp_vram_layout.f1C = mp_vram_layout.tex_base + 0x1800;
    mp_vram_layout.f20 = mp_vram_layout.tex_base + 0x1C00;
    screen_width_l39.width = mp_video_state.display_width;
    screen_width_l39.height = mp_video_state.display_height;
    screen_width_l39.half_width = screen_width_l39.width >> 1;
    screen_width_l39.half_height = screen_width_l39.height >> 1;
    screen_width_l39.left = (0x800 - screen_width_l39.half_width) << 4;
    screen_width_l39.top = (0x800 - screen_width_l39.half_height) << 4;
    screen_width_l39.right = (screen_width_l39.half_width + 0x800) << 4;
    screen_width_l39.bottom = (screen_width_l39.half_height + 0x800) << 4;
    mp_view_context.scissor.x0 = 0;
    mp_view_context.scissor.x1 = screen_width_l39.width - 1;
    mp_view_context.scissor.y0 = 0;
    mp_view_context.scissor.y1 = screen_width_l39.height - 1;
    frame = (mp_vram_layout.frame >> 13) | ((unsigned long)(screen_width_l39.width >> 6) << 16);
    mp_draw_environment_packet.frame1 = frame;
    zbuf = (mp_vram_layout.zbuffer >> 13) | 0x1000000;
    mp_draw_environment_packet.frame2 = frame;
    mp_draw_environment_packet.xyoffset1 = screen_width_l39.left | ((unsigned long)screen_width_l39.top << 32);
    mp_draw_environment_packet.zbuf1 = zbuf;
    mp_draw_environment_packet.zbuf2 = zbuf;
    mp_draw_environment_packet.xyoffset2 = screen_width_l39.left | ((unsigned long)screen_width_l39.top << 32);
    scissor_packet_mp[2] = mp_view_context.scissor.x0 | ((unsigned long)mp_view_context.scissor.x1 << 16) | ((unsigned long)mp_view_context.scissor.y0 << 32) | ((unsigned long)mp_view_context.scissor.y1 << 48);
    mp_masked_depth_buffer[0] = zbuf | ((unsigned long)0x8000 << 17);
    mp_writable_depth_buffer[0] = zbuf;
    scissor_packet_mp[4] = mp_view_context.scissor.x0 | ((unsigned long)mp_view_context.scissor.x1 << 16) | ((unsigned long)mp_view_context.scissor.y0 << 32) | ((unsigned long)mp_view_context.scissor.y1 << 48);
    if (clear) {
        vram_alloc_next_mp = mp_vram_layout.tex_base;
        texture_allocation_base_mp = mp_vram_layout.tex_base;
        mp_flush_cache(0);
        sce_gs_sync_path(0, 0);
        mp_flush_cache(0);
        gfx_put_draw_env_mp();
        queue_clear_packet(0);
        mp_flush_cache(0);
        sce_gs_sync_path(0, 0);
        draw_env_put_mp();
        fill_words(vram_upload_buffer_mp, 0, 0x1000);
        block_count = (mp_video_state.storage_width * mp_video_state.storage_height) >> 10;
        for (i = 0; i < block_count; i++) {
            sce_gs_set_def_load_image(&load_image, i << 4, 1, 0, 0, 0, 32, 32);
            mp_flush_cache(0);
            sce_gs_exec_load_image(&load_image, vram_upload_buffer_mp);
            sce_gs_sync_path(0, 0);
        }
    }
    screen_effects_init();
}
/* localdecomp:end func_L39_00587A30 */
