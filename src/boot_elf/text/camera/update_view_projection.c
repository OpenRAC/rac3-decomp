#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/camera/update_view_projection.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 382780.c's earlier functions (tools/port_from_us.py) */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_37E0F0;
typedef int Q_37E0F0 __attribute__((mode(TI)));
extern u8 *level_cuboids;
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 func_0013D3E0(void);
extern s32 func_0013D3E0(void);
extern s32 func_13D3E0(void);
extern s32 func_0013D3E0(void);
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
typedef struct { u8 pad[0x424]; f32 f424; f32 f428; f32 f42C; f32 f430; f32 f434; u8 b438; u8 b439; u16 h43A; f32 f43C; f32 f440; u8 pad2[0x1C]; } E_0037E568;
extern E_0037E568 camera_views_00382BF0[];
typedef struct { u8 pad[0x424]; f32 f424; f32 f428; f32 f42C; f32 f430; f32 f434; u8 b438; u8 b439; s16 h43A; f32 f43C; f32 f440; u8 pad2[0x1C]; } E_0037E630;
extern E_0037E630 camera_views_00382CB8[];
extern f32 render_view_fov_tangent[];
extern void camera_angle_spring(f32 *, f32, f32, f32, f32, f32);
extern s32 timer_tick_short(void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 cosine_ease(f32, f32, f32);
extern void view_projection_setup();
void copy_qwords(void *, void *, s32);
typedef struct { u8 pad0[0x50]; void *f50; u8 pad54[0x460 - 0x54]; } CameraViewSlot;
extern CameraViewSlot camera_views[];
extern u8 camera_snapshots[];
extern u8 camera_snapshot_pvars[];
extern s32 camera_callback_counts[2];
extern void (*camera_view_callbacks[2])(s32);
extern void angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
s32 func_00381C88(void *, s32, s32, s32);
extern void moby_remove(s32 p);
extern u8 camera_view_hero_tracks[];
typedef struct { s32 a, b, c, d, e; } CameraClassHandlers;
extern CameraClassHandlers camera_type_table[];
typedef int u128_37EB68 __attribute__((mode(TI)));
typedef struct { u8 p0[0x2B8]; f32 f2B8; u8 p2BC[0xC]; f32 f2C8; u8 p2CC[0x58]; s32 f324; u8 p328[0x138]; } E_37EB68;
extern E_37EB68 camera_views_003831F0[];
extern u8 *level_cameras;
extern u8 camera_pvar_buffers[];
extern void snapshot_camera(s32);
extern void front_camera_class_init(u8 *);
typedef struct { u8 p0[0xC]; s32 fC; u8 p10[0x24 - 0x10]; s32 f24; } LevelCameraSettings;
typedef struct { u8 p0[0x1C]; LevelCameraSettings *f1C; } LevelCamera;
typedef struct { u8 p0[0x5D0]; s32 f5D0; u8 p5D4[0x5E0 - 0x5D4]; s32 f5E0; u8 p5E4[0x690 - 0x5E4]; s32 f690; u8 p694[0x6A0 - 0x694]; s32 f6A0; u8 p6A4[0x25CC - 0x6A4]; s32 f25CC; } A_37EE80;
typedef struct { u8 p0[0x24C]; s32 f24C; u8 p250[0x460 - 0x250]; } E_37EE80;
extern u8 *level_cameras_00383508;
typedef struct { u8 p0[0x10]; s32 f10; u8 p14[0xC]; } G2_37EE80;
extern G2_37EE80 *D_001D9E50;
extern A_37EE80 hero_00383508;
extern E_37EE80 camera_views_00383508[];
extern u8 camera_view_hero_infos[];
extern s32 point_in_cuboid(void *, s32, s32);
extern CameraClassHandlers camera_type_table[];
extern u8 D_00222A10_00383760[];
extern u8 D_001D9B10_00383760[8];
extern void front_camera_class_pre_update(u8 *);
extern s32 camera_mode_eligible(s32, u8 *, u8 *);
extern void camera_switch(u8 *, s32);
extern void func_00383128(s32, void *);
extern void run_camera_callbacks(s32);
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_37F228;
typedef int Q_37F228 __attribute__((mode(TI)));
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern f32 fast_asin(f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void vec_set_length(s32 a, s32 b, f32 x);
typedef int u128_37F420 __attribute__((mode(TI)));
extern void vec_set_length(s32 a, s32 b, f32 x);
extern void camera_blend_orbit_setup();
extern u8 camera_views_00383AA8[];
typedef int u128_37F4F8 __attribute__((mode(TI)));
typedef struct { u8 p0[2]; u8 b2; u8 b3; u8 p4[0x50 - 4]; u128_37F4F8 q50; u128_37F4F8 q60; u8 p70[0xC0 - 0x70]; u128_37F4F8 qC0; u128_37F4F8 qD0; u8 pE0[0x460 - 0xE0]; } CameraBlendState;
extern CameraBlendState camera_blend_states_00383B80[];
typedef int u128_t __attribute__((mode(TI)));
extern u8 camera_blend_states[];
extern u8 camera_blend_states[];
extern u8 camera_views_00384598[];
extern s32 camera_blend_orbit();
typedef int Q_3801C0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_3801C0;
typedef union { V_3801C0 v; u128_t q; f32 f[4]; } U_3801C0;
typedef struct { u8 p0[0x86]; s16 h86; } P_3801C0;
typedef struct {
    f32 f0, f4, f8, fC;
    f32 f10[4];
    U_3801C0 u20;
    u128_t q30;
    u128_t q40;
    U_3801C0 u50;
    U_3801C0 u60;
    V_3801C0 v70;
    V_3801C0 v80;
    u128_t q90;
    f32 fA0, fA4, fA8;
    f32 fAC[5];
    u8 pC0[0x30];
} CameraHeroTrack;
typedef struct {
    u8 p0[0x40];
    U_3801C0 u40;
    u8 p50[8];
    f32 f58;
    u8 p5C[0x24];
    V_3801C0 v80;
    u8 p90[0x6C];
    s32 iFC;
    s32 i100;
    u8 p104[0x460 - 0x150 - 0x104];
} A_3801C0;
typedef struct {
    u8 p0[0x50];
    P_3801C0 *f50;
    u8 p54[0xC];
    CameraHeroTrack b;
    A_3801C0 a;
} E_3801C0;
extern f32 camera_track_damping, camera_track_stiffness, camera_track_state32_stiffness;
extern E_3801C0 camera_views_00384878[];
extern void vec_scale(f32 *, void *, f32);
extern f32 camera_spring(f32 *, f32, f32, f32, f32, f32);
typedef struct { f32 x, y, z, w; } V_3804A0;
typedef union { u128_t q; V_3804A0 v; } Q_3804A0;
typedef struct { Q_3804A0 q0; u8 pad10[0x40]; u8 *f50; u8 pad54[0x3FC]; s32 f450; u8 pad454[0xC]; } E_3804A0;
extern E_3804A0 camera_views_00384B58[];
extern s32 game_mode;
extern u128_t collision_hit_position[];
extern s32 coll_line();
extern s32 collision_hit_material(void);
extern f32 surface_height_at(void *, s32);
typedef struct { u8 p0[8]; f32 f8; u8 pC[0x460 - 0xC]; } E_00380600;
typedef struct { u8 p0[0x40]; f32 f40, f44; u8 p48[0x100 - 0x48]; s32 f100, f104; u8 p108[0x118 - 0x108]; f32 f118; u8 p11C[0x12E - 0x11C]; u8 b12E, b12F, b130, b131, b132; } R_00380600;
typedef struct { u8 p0[0xC0]; s32 fC0; } Q_00380600;
extern E_00380600 camera_views_00384CB8[];
extern s32 camera_collision_flags[2];
extern s32 camera_collision_query_flags[2];
extern s32 camera_collision_query_base_flags[2];
extern f32 screen_fade_black;
typedef struct { u8 pad[0xC8]; f32 fC8; f32 fCC; u8 fD0[0x460 - 0xD0]; } CameraBlackFadeTrack;
extern f32 approach_float(f32 *, f32, f32);
extern s32 timer_tick(void *);
extern f32 screen_fade_white;
typedef struct { u8 pad[0xD4]; f32 fD4; f32 fD8; f32 fDC; u8 fE0[0x460 - 0xE0]; } CameraWhiteFlashTrack;
extern f32 approach_float(f32 *, f32, f32);
extern s32 timer_tick(void *);
typedef struct { u128_t q0; u128_t q1; u8 pad[0x360]; f32 f380[4]; f32 f390[4]; f32 f3a0[4]; f32 f3b0[4]; f32 f3c0[4]; f32 f3d0[4]; u128_t q3e0; u8 pad2[0x70]; } PublishedCameraView;
extern PublishedCameraView camera_views_003850A8[];
extern u128_t camera_eye_position[];
extern void copy_qwords();
extern u8 camera_views_00383C18[];
extern u8 *camera_ignored_mobys[2];
extern s32 camera_view_positions[2];
extern s32 split_screen_mode;
extern s32 D_001D90B8;
extern s32 D_001D90B0;
extern void camera_collision_flags_update(s32);
extern void camera_track_hero_update(s32, s32);
extern s32 camera_select(s32);
extern void matrix_to_angles();
extern void fog_update_from_volume();
extern void update_camera_fov(s32);
typedef struct { u8 p0[0x10]; u8 pos[0x10]; u8 b20; } LensFlareSource;
typedef struct {
    LensFlareSource *obj; s32 state; f32 f8; s32 pC;
    s16 h10[16]; s16 h30[16]; s32 c50[16]; f32 f90[16]; f32 fD0[16];
} LensFlare;
extern LensFlare lens_flare;
extern s32 screen_center_x_00385400, screen_center_y_00385400, screen_offset_x_00385400, screen_offset_y_00385400;
extern f32 vec_distance(void *, void *);
extern void world_to_screen(f32 *, void *);
extern long fx_tex0(s32);
extern void fx_screen_rect_textured(s32, s32, s32, s32, s32, s32, s32, s32, long, long);
typedef struct {
    u8 p0[0x10]; f32 f10; s32 f14; s32 f18; f32 f1C; u8 p20[6]; s16 h26; f32 f28; s32 f2C;
    u8 p30[8]; f32 f38; f32 f3C;
} HudSprite;
extern void hud_sprite(f32, f32, f32, f32, f32, s32, s32, long, s32, s32, s32, s32, f32, f32);
extern long fx_tex0(s32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3813E0;
typedef int Q_3813E0 __attribute__((mode(TI)));
typedef struct {
    u8 p0[0x1430];
    s32 f1430;
    u8 p1434[0x2C];
    u8 *f1460;
    f32 f1464;
    f32 f1468;
} S_3813E0;
typedef struct { f32 f0; s16 h4; u8 p6[0xA]; f32 f10; } TargetHealth;
extern S_3813E0 hero;
extern f32 reticle_size_scale, reticle_size_max, reticle_size_min, reticle_fade_speed, reticle_outer_ring_angle, reticle_spin_speed, reticle_gauge_ref_health, reticle_gauge_arc_scale;
extern s32 reticle_ring_colours, reticle_ring_faded_colours;
extern f32 reticle_ring_start_scales;
extern s32 reticle_gauge_texture, reticle_gauge_outer_colour_0, reticle_gauge_outer_colour_1, reticle_gauge_outer_colour_2, reticle_gauge_outer_colour_3, reticle_gauge_inner_scale, reticle_gauge_outer_scale, reticle_gauge_back_colour, reticle_gauge_fill_colour;
extern s32 screen_offset_x_00385A98, screen_offset_y_00385A98;
extern s32 moby_damage_record(u8 *);
extern void world_to_screen(f32 *, void *);
extern f32 vec_distance(void *, void *);
extern f32 fast_atan2(f32, f32);
extern void hud_sprite(f32, f32, f32, f32, f32, s32, s32, long, s32, s32, s32, s32, f32, f32);
extern void hud_arc(s32, s32, s32, s32, s32 *, s32 *, s32, s32, f32, f32);
extern long fx_tex0(s32);
typedef struct { u8 p0[0x20]; u8 b20; } HudSpriteOwner;
typedef struct { u8 p0[0x10]; f32 f10; u8 p14[0xC]; HudSpriteOwner *f20; u8 b24; u8 b25; u8 p26[0xA]; f32 f30, f34; u8 p38[8]; } QueuedHudSprite;
typedef struct { QueuedHudSprite e[14]; s32 n; } HudSpriteQueue;
extern HudSpriteQueue D_00224BC0_00386108;
extern s32 hero_state[];
extern s32 split_screen_mode;
extern s32 screen_width_00386108, screen_height_00386108, screen_offset_x_00386108, screen_offset_y_00386108;
extern void lock_reticle(void);
extern void world_to_screen(f32 *, void *);
extern void reticle_marker_draw(void *, f32, f32);
typedef struct {
    u8 p0[0x50];
    s32 f50;
    s32 c0;
    s32 c1;
    f32 f5C, f60, f64, f68;
    f32 f6C, f70, f74, f78;
    u8 p7C[4];
} EnvFogVolume;
extern EnvFogVolume env_fog_volumes[];
extern u8 fog_color_r, fog_color_g, fog_color_b;
extern f32 fog_near_distance, fog_far_distance, fog_near_intensity, fog_far_intensity;
extern s32 find_camera_environment_region(void *, f32 *, s32 *);
typedef struct { u8 p0[0x140]; f32 f140, f144, f148; } S_222340_381DD0;
typedef struct { u8 p0[0x1A0]; f32 f1A0, f1A4; u8 p1A8[0x220 - 0x1A8]; f32 f220; } S_225980_381DD0;
extern S_222340_381DD0 view_matrices_00386488;
extern S_225980_381DD0 render_view_state_00386488;
extern void mat4_identity();
extern void mat4_multiply();
extern void vec_scale(f32 *, void *, f32);
extern void vec4_transform();
typedef struct { f32 x, y, z, w; } V_381F18;
typedef union { u128_t q; V_381F18 v; } Q_381F18;
extern u8 view_matrices_003865D0[];
extern u8 render_view_state_003865D0[];
extern u8 saved_view_transform[];
extern u8 mirror_mode_active;
extern void vec3_cross();
extern void vec4_scale(void *, void *, f32);
typedef struct { u8 pad[0x450]; s32 f450; } E_3821E8;
extern u8 camera_views_003868A0[];
typedef struct { u8 p0[0x228]; f32 f228; f32 f22C; u8 p230[8]; f32 f238; f32 f23C; u8 p240[0x10]; s32 f250; s32 f254; s32 f258; } FogRenderView;
extern FogRenderView render_view_state;
extern u8 underwater_fog_red, underwater_fog_green, underwater_fog_blue, fog_color_r, fog_color_g, fog_color_b;
extern f32 underwater_fog_near_distance, underwater_fog_far_distance, underwater_fog_near_intensity, underwater_fog_far_intensity, fog_near_distance, fog_far_distance, fog_near_intensity, fog_far_intensity;
extern s32 D_001DA5D0, D_001D9C58;
extern void view_projection_setup();
extern u8 *occlusion_grid[];
extern s32 occlusion_cell_lookup();
typedef struct { u8 pad[0x140]; f32 x, y, z; } S_382458;
typedef struct { f32 x, y, z, w; u8 d[1][0x80]; } G_382458;
extern S_382458 view_matrices;
extern G_382458 *occlusion_octant_table, *occlusion_direction_table, *occlusion_direction_table_alt;
extern u8 *occlusion_last_masks[2];
extern s32 occlusion_cell_missing;
extern s32 visibility_fallback_mode;
extern s32 current_view_index;
extern u8 occlusion_mask_merged[];
extern s32 occlusion_mask[];
extern void occlusion_cell_lookup_pair(s32, s32, s32, s32, s32, s32, f32);
extern void fill_words();
extern void zero_qwords();
extern void or_qwords();
extern f32 vec_distance_xy();
extern f32 fast_atan2(f32, f32);
extern s32 occlusion_mask_update();
extern void fill_words();
extern s32 occlusion_update_mode;
extern s32 occlusion_mask[];
typedef struct { u8 p0[0x150]; u16 f150, f152; } DisplaySizeView;
extern DisplaySizeView screen_state_00387648;
typedef struct {
    u8 p0[0xA0]; f32 fA0; f32 fA4; u8 pA8[8]; f32 fB0;
    u8 pB4[0x1A0 - 0xB4]; f32 f1A0; f32 f1A4;
    u8 p1A8[0x210 - 0x1A8]; f32 f210; f32 f214; f32 f218; f32 f21C;
    u8 p220[8]; f32 f228; f32 f22C; u8 p230[8]; f32 f238; f32 f23C;
    s32 f240; s32 f244; s32 f248; s32 f24C; u8 p250[0x18]; s32 f268;
} ViewConstantsBlock;
extern ViewConstantsBlock render_view_state_00387648;
extern s32 screen_width_00387648, screen_height_00387648, screen_center_x_00387648, screen_center_y_00387648;
extern s32 screen_offset_x_00387648, screen_offset_y_00387648, gs_window_right, gs_window_bottom;

extern void view_projection_setup();
/* localdecomp:start func_003877A0 */
/* from rac2-decomp's func_0027AB40 */
typedef int Q_003873C0 __attribute__((mode(TI)));
typedef union { Q_003873C0 q; f32 f[4]; s32 i[4]; } ViewQuad;
typedef struct {
    s32 fog_color; s32 unk4; s32 unk8; s32 unkC;     /* 0x00 */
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
    s32 f268;                                         /* 0x268 */
} ViewProjectionBlock;
typedef struct { s32 pal; u8 pad4[0xA9]; u8 fAD; } P_003873C0;
typedef struct { u8 pad[0x28]; s32 mul, max, far_int, near_int; u8 pad38[8]; ViewQuad scale, bias; } RendererFogConstants;
typedef struct { u8 pad[0x10]; s32 mul, far_int, near_int; u8 pad1c[0x44]; ViewQuad constants[3]; u8 pad90[0x10]; s32 x, y; } T_003873C0;

extern ViewProjectionBlock render_view_state_003877A0;
extern P_003873C0 display_is_50hz_003877A0;
extern s32 split_screen_mode;
extern s32 game_mode;
extern ViewQuad view_clip_constants[4];
extern f32 D_001D9A10[];
extern f32 D_00335D50[];
extern f32 D_001D7B10;
__asm__(".extern D_001D7B10, 16");
extern RendererFogConstants D_00335150;
extern RendererFogConstants D_00335100;
extern T_003873C0 D_00334F00;
extern f32 D_001D75A0[4];
extern f32 fast_atan2(f32, f32);
extern f32 fast_cos(f32);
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
    if (display_is_50hz_003877A0.pal != 0) {
        render_view_state_003877A0.fov.f[1] = render_view_state_003877A0.fov.f[0] * 0.756f;
    } else {
        render_view_state_003877A0.fov.f[1] = render_view_state_003877A0.fov.f[0] * 0.775f;
    }
    if (display_is_50hz_003877A0.fAD || (split_screen_mode == 1 && render_view_state_003877A0.f268 != 0)) {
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
typedef struct { s32 display, depth, draw, tex_base, f10, f14, f18, f1C, f20; } Vram_00387EF8;
typedef struct { u8 pad[0x150]; s16 display_width, display_height, psm, fbp0, storage_width, storage_height; } VideoBufferConfig;
typedef struct { s32 x0, x1, y0, y1; } ScissorRect;
typedef struct { u8 pad[0x240]; ScissorRect scissor; } View_00387EF8;
typedef struct {
    unsigned long pad0[2];
    unsigned long frame1, pad18, frame2, pad28, zbuf1, pad38, zbuf2, pad48, xyoffset1, pad58, xyoffset2;
} DrawEnvRegs;
typedef struct { u8 b[0x60]; } GsLoadImagePacket;

extern Vram_00387EF8 gs_buffer_addresses_00387EF8 __asm__("D_001A1ED0");
extern VideoBufferConfig screen_state_00387EF8 __asm__("D_001CFEC0");
extern s32 display_is_50hz[];
extern s32 video_wide_buffer; __asm__(".extern D_001D5520, 16");
extern DrawEnvRegs draw_env_packet_00387EF8 __asm__("D_00142120");
extern unsigned long D_001422F0[];
extern unsigned long D_00142360[];
extern unsigned long gs_scissor_regs[];
extern u8 front_vram_clear_buffer[];
extern s32 vram_alloc_ptr; __asm__(".extern D_001D4BB0, 16");
extern s32 vram_alloc_base; __asm__(".extern D_001D4BB4, 16");
typedef struct { s32 width, height, half_width, half_height, left, top, right, bottom; } ScreenExtent;
extern ScreenExtent screen_width_00387EF8 __asm__("D_001D4BC0") __attribute__((section(".sdata")));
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
    gs_buffer_addresses_00387EF8.f10 = gs_buffer_addresses_00387EF8.tex_base;
    gs_buffer_addresses_00387EF8.f14 = gs_buffer_addresses_00387EF8.tex_base + 0x1000;
    gs_buffer_addresses_00387EF8.f18 = gs_buffer_addresses_00387EF8.tex_base + 0x1400;
    gs_buffer_addresses_00387EF8.f1C = gs_buffer_addresses_00387EF8.tex_base + 0x1800;
    gs_buffer_addresses_00387EF8.f20 = gs_buffer_addresses_00387EF8.tex_base + 0x1C00;
    screen_width_00387EF8.width = screen_state_00387EF8.display_width;
    screen_width_00387EF8.height = screen_state_00387EF8.display_height;
    screen_width_00387EF8.half_width = screen_width_00387EF8.width >> 1;
    screen_width_00387EF8.half_height = screen_width_00387EF8.height >> 1;
    screen_width_00387EF8.left = (0x800 - screen_width_00387EF8.half_width) << 4;
    screen_width_00387EF8.top = (0x800 - screen_width_00387EF8.half_height) << 4;
    screen_width_00387EF8.right = (screen_width_00387EF8.half_width + 0x800) << 4;
    screen_width_00387EF8.bottom = (screen_width_00387EF8.half_height + 0x800) << 4;
    ((View_00387EF8 *)&render_view_state)->scissor.x0 = 0;
    ((View_00387EF8 *)&render_view_state)->scissor.x1 = screen_width_00387EF8.width - 1;
    ((View_00387EF8 *)&render_view_state)->scissor.y0 = 0;
    ((View_00387EF8 *)&render_view_state)->scissor.y1 = screen_width_00387EF8.height - 1;
    frame = (gs_buffer_addresses_00387EF8.depth >> 13) | ((unsigned long)(screen_width_00387EF8.width >> 6) << 16);
    draw_env_packet_00387EF8.frame1 = frame;
    zbuf = (gs_buffer_addresses_00387EF8.draw >> 13) | 0x1000000;
    draw_env_packet_00387EF8.frame2 = frame;
    draw_env_packet_00387EF8.xyoffset1 = screen_width_00387EF8.left | ((unsigned long)screen_width_00387EF8.top << 32);
    draw_env_packet_00387EF8.zbuf1 = zbuf;
    draw_env_packet_00387EF8.zbuf2 = zbuf;
    draw_env_packet_00387EF8.xyoffset2 = screen_width_00387EF8.left | ((unsigned long)screen_width_00387EF8.top << 32);
    gs_scissor_regs[2] = ((View_00387EF8 *)&render_view_state)->scissor.x0 | ((unsigned long)((View_00387EF8 *)&render_view_state)->scissor.x1 << 16) | ((unsigned long)((View_00387EF8 *)&render_view_state)->scissor.y0 << 32) | ((unsigned long)((View_00387EF8 *)&render_view_state)->scissor.y1 << 48);
    D_00142360[0] = zbuf | ((unsigned long)0x8000 << 17);
    D_001422F0[0] = zbuf;
    gs_scissor_regs[4] = ((View_00387EF8 *)&render_view_state)->scissor.x0 | ((unsigned long)((View_00387EF8 *)&render_view_state)->scissor.x1 << 16) | ((unsigned long)((View_00387EF8 *)&render_view_state)->scissor.y0 << 32) | ((unsigned long)((View_00387EF8 *)&render_view_state)->scissor.y1 << 48);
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
        block_count = (screen_state_00387EF8.storage_width * screen_state_00387EF8.storage_height) >> 10;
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
