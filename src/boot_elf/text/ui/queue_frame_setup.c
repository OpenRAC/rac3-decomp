#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/queue_frame_setup.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void queue_frame_setup(void);
extern void set_display_registers(void);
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
typedef struct { u8 pad[0x424]; f32 f424; f32 f428; f32 f42C; f32 f430; f32 f434; u8 b438; u8 b439; u16 h43A; f32 f43C; f32 f440; u8 pad2[0x1C]; } CameraViewFov;
extern CameraViewFov camera_views_00382BF0[];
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
typedef struct { u8 p0[0xC]; s32 fC; u8 p10[0x24 - 0x10]; s32 f24; } CameraActivationVars;
typedef struct { u8 p0[0x1C]; CameraActivationVars *f1C; } LevelCameraRecord;
typedef struct { u8 p0[0x5D0]; s32 f5D0; u8 p5D4[0x5E0 - 0x5D4]; s32 f5E0; u8 p5E4[0x690 - 0x5E4]; s32 f690; u8 p694[0x6A0 - 0x694]; s32 f6A0; u8 p6A4[0x25CC - 0x6A4]; s32 f25CC; } CameraRuleHeroView;
typedef struct { u8 p0[0x24C]; s32 f24C; u8 p250[0x460 - 0x250]; } CameraRuleViewSlot;
extern u8 *level_cameras_00383508;
typedef struct { u8 p0[0x10]; s32 f10; u8 p14[0xC]; } G2_37EE80;
extern G2_37EE80 *D_001D9E50;
extern CameraRuleHeroView hero_00383508;
extern CameraRuleViewSlot camera_views_00383508[];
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
typedef union { V_3801C0 v; u128_t q; f32 f[4]; } CameraVector;
typedef struct { u8 p0[0x86]; s16 h86; } TrackedCameraMode;
typedef struct {
    f32 f0, f4, f8, fC;
    f32 f10[4];
    CameraVector u20;
    u128_t q30;
    u128_t q40;
    CameraVector u50;
    CameraVector u60;
    V_3801C0 v70;
    V_3801C0 v80;
    u128_t q90;
    f32 fA0, fA4, fA8;
    f32 fAC[5];
    u8 pC0[0x30];
} CameraHeroTrack;
typedef struct {
    u8 p0[0x40];
    CameraVector u40;
    u8 p50[8];
    f32 f58;
    u8 p5C[0x24];
    V_3801C0 v80;
    u8 p90[0x6C];
    s32 iFC;
    s32 i100;
    u8 p104[0x460 - 0x150 - 0x104];
} CameraViewHeroInfo;
typedef struct {
    u8 p0[0x50];
    TrackedCameraMode *f50;
    u8 p54[0xC];
    CameraHeroTrack b;
    CameraViewHeroInfo a;
} CameraHeroTrackView;
extern f32 camera_track_damping, camera_track_stiffness, camera_track_state32_stiffness;
extern CameraHeroTrackView camera_views_00384878[];
extern void vec_scale(f32 *, void *, f32);
extern f32 camera_spring(f32 *, f32, f32, f32, f32, f32);
typedef struct { f32 x, y, z, w; } V_3804A0;
typedef union { u128_t q; V_3804A0 v; } CameraProbePoint;
typedef struct { CameraProbePoint q0; u8 pad10[0x40]; u8 *f50; u8 pad54[0x3FC]; s32 f450; u8 pad454[0xC]; } CameraUnderwaterView;
extern CameraUnderwaterView camera_views_00384B58[];
extern s32 game_mode;
extern u128_t collision_hit_position[];
extern s32 coll_line();
extern s32 collision_hit_material(void);
extern f32 surface_height_at(void *, s32);
typedef struct { u8 p0[8]; f32 f8; u8 pC[0x460 - 0xC]; } CameraCollisionView;
typedef struct { u8 p0[0x40]; f32 f40, f44; u8 p48[0x100 - 0x48]; s32 f100, f104; u8 p108[0x118 - 0x108]; f32 f118; u8 p11C[0x12E - 0x11C]; u8 b12E, b12F, b130, b131, b132; } CameraCollisionHeroState;
typedef struct { u8 p0[0xC0]; s32 fC0; } CameraCollisionTrack;
extern CameraCollisionView camera_views_00384CB8[];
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
} ReticleHeroView;
typedef struct { f32 f0; s16 h4; u8 p6[0xA]; f32 f10; } TargetHealth;
extern ReticleHeroView hero;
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
typedef struct { u8 pad[0x450]; s32 f450; } CameraViewWaterFlag;
extern u8 camera_views_003868A0[];
typedef struct { u8 p0[0x228]; f32 f228; f32 f22C; u8 p230[8]; f32 f238; f32 f23C; u8 p240[0x10]; s32 f250; s32 f254; s32 f258; } FogRenderView;
extern FogRenderView render_view_state;
extern u8 underwater_fog_red, underwater_fog_green, underwater_fog_blue, fog_color_r, fog_color_g, fog_color_b;
extern f32 underwater_fog_near_distance, underwater_fog_far_distance, underwater_fog_near_intensity, underwater_fog_far_intensity, fog_near_distance, fog_far_distance, fog_near_intensity, fog_far_intensity;
extern s32 D_001DA5D0, D_001D9C58;
extern void view_projection_setup();
extern u8 *occlusion_grid[];
extern s32 occlusion_cell_lookup();
typedef struct { u8 pad[0x140]; f32 x, y, z; } ViewCameraPosition;
typedef struct { f32 x, y, z, w; u8 d[1][0x80]; } G_382458;
extern ViewCameraPosition view_matrices;
extern G_382458 *occlusion_octant_table, *occlusion_direction_table, *occlusion_direction_table_alt;
extern u8 *occlusion_last_masks[2];
extern s32 occlusion_cell_missing;
extern s32 visibility_fallback_mode_00386B10;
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
extern DisplaySizeView screen_state;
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
extern s32 moby_draw_callback_count[], draw_callback_early_count[], draw_callback_middle_count[], moby_effect_callback_count[], draw_callbacks_late_count[], flat_decal_count[], letterbox_active[], letterbox_height[];
extern s32 visibility_fallback_mode[], D_001D99D4[], D_001D99D8[], surface_height_hook_active[];
extern u8 banded_overlay_enabled, D_001D58C0, queued_screen_fill;
extern s32 flat_surface_enabled;

/* localdecomp:start func_00388348 */
extern u32 *packet_write_ptr_00388348;
__asm__(".extern D_001DA050_g, 4");
extern u32 *packet_write_ptr_g;
extern u8 gfx_frame_start_packet[];
extern u8 draw_env_packet[];
extern long gs_scissor_regs[];
typedef struct { u8 p0[0x240]; s32 f240, f244, f248, f24C, f250, f254, f258; } ViewScissorFogState;
extern ViewScissorFogState render_view_state_00388348;
extern void copy_memory_aligned();
extern void packet_set_gs_register(s32, unsigned long);
/* Appends the commands that start a frame's drawing to the DMA chain: the data at `gfx_frame_start_packet`,
   the draw environment at `draw_env_packet`, the view's scissor rectangle for both drawing contexts and
   the view's fog color. */
void queue_frame_setup(void) {
    packet_write_ptr_00388348[0] = 0x30000013;
    packet_write_ptr_00388348[1] = (u32)gfx_frame_start_packet;
    packet_write_ptr_00388348[2] = 0;
    packet_write_ptr_00388348[3] = 0x50000013;
    packet_write_ptr_00388348 += 4;
    packet_write_ptr_00388348[0] = 0x30000009;
    packet_write_ptr_00388348[1] = (u32)draw_env_packet;
    packet_write_ptr_00388348[2] = 0;
    packet_write_ptr_00388348[3] = 0x50000009;
    packet_write_ptr_00388348 += 4;
    packet_write_ptr_00388348[0] = 0x10000003;
    packet_write_ptr_00388348[1] = 0;
    packet_write_ptr_00388348[2] = 0;
    packet_write_ptr_00388348[3] = 0x50000003;
    gs_scissor_regs[2] = (long)render_view_state_00388348.f240 | ((long)render_view_state_00388348.f244 << 16) | ((long)render_view_state_00388348.f248 << 32) | ((long)render_view_state_00388348.f24C << 48);
    packet_write_ptr_00388348 += 4;
    gs_scissor_regs[4] = (long)render_view_state_00388348.f240 | ((long)render_view_state_00388348.f244 << 16) | ((long)render_view_state_00388348.f248 << 32) | ((long)render_view_state_00388348.f24C << 48);
    copy_memory_aligned(packet_write_ptr_00388348, gs_scissor_regs, 0x30);
    packet_write_ptr_g = (u32 *)((u8 *)packet_write_ptr_00388348 + 0x30);
    packet_set_gs_register(0x3D, (long)render_view_state_00388348.f250 | ((long)render_view_state_00388348.f254 << 8) | ((long)render_view_state_00388348.f258 << 16));
    packet_set_gs_register(0x51, 0);
}
/* localdecomp:end func_00388348 */

extern unsigned long gfx_display_register_values[];
/* localdecomp:start func_00388518 */
/* Writes the display registers of the GS (the chip's video output) from the three values at
   `gfx_display_register_values`, using the same framebuffer and display settings for both read circuits. */
void set_display_registers(void) {
    *(volatile unsigned long *)0x120000E0 = 0;
    *(volatile unsigned long *)0x12000000 = 0xFFA1;
    *(volatile unsigned long *)0x12000020 = gfx_display_register_values[0];
    *(volatile unsigned long *)0x12000070 = gfx_display_register_values[1];
    *(volatile unsigned long *)0x12000090 = gfx_display_register_values[1];
    *(volatile unsigned long *)0x12000080 = gfx_display_register_values[2];
    *(volatile unsigned long *)0x120000A0 = gfx_display_register_values[2];
    *(volatile unsigned long *)0x120000D0 = 0;
}
/* localdecomp:end func_00388518 */

/* localdecomp:start func_00388590 */
extern void render_target_begin(s32, s32, s32, s32);
extern void packet_set_gs_register(s32, unsigned long);
extern void gfx_draw_center_mask_rect(s32, s32);
/* Redirects drawing to an offscreen texture of 2^width_log2 by 2^height_log2 pixels at the top
   of video memory, then draws over a 256 by 256 area, probably to clear it. */
void begin_texture_render(s32 width_log2, s32 height_log2) {
    s32 size_log2 = width_log2 + height_log2;
    if (size_log2 > 16) {
        size_log2 = 16;
    }
    render_target_begin(width_log2, height_log2, ((0x3FF000 - (4 << size_log2)) >> 13) << 13, 1);
    packet_set_gs_register(0x47, 0x30000);
    packet_set_gs_register(0x42, 0x8000000044);
    gfx_draw_center_mask_rect(0x100, 0x100);
    packet_set_gs_register(0x42, 0x8000000044);
}
/* localdecomp:end func_00388590 */
