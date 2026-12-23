#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/render/get_texture_tex0.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void fill_screen_rgba(s32, s32, s32, s32);
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern long fx_tex0(s32);
extern void front_early_draw_callbacks_run(void);
extern void front_pre_moby_draw_callbacks_run(void);
extern void front_draw_callbacks_run(void);
extern void front_flat_decals_draw(void);
extern void front_draw_callbacks2_run(void);
extern void front_frame_draw_callbacks_run(void);
extern void update_letterbox(void);
extern void draw_banded_overlay(void);
extern void draw_subtitles(void);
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
typedef struct { u8 pad0[0x50]; void *f50; u8 pad54[0x460 - 0x54]; } S_00222500_0037E7D8;
extern S_00222500_0037E7D8 camera_views[];
extern u8 camera_snapshots[];
extern u8 camera_snapshot_pvars[];
extern s32 camera_callback_counts[2];
extern void (*camera_view_callbacks[2])(s32);
extern void angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
s32 func_00381C88(void *, s32, s32, s32);
extern void moby_remove(s32 p);
extern u8 camera_view_hero_tracks[];
typedef struct { s32 a, b, c, d, e; } S_37D000;
extern S_37D000 camera_type_table[];
typedef int u128_37EB68 __attribute__((mode(TI)));
typedef struct { u8 p0[0x2B8]; f32 f2B8; u8 p2BC[0xC]; f32 f2C8; u8 p2CC[0x58]; s32 f324; u8 p328[0x138]; } E_37EB68;
extern E_37EB68 camera_views_003831F0[];
extern u8 *level_cameras;
extern u8 camera_pvar_buffers[];
extern void snapshot_camera(s32);
extern void front_camera_class_init(u8 *);
typedef struct { u8 p0[0xC]; s32 fC; u8 p10[0x24 - 0x10]; s32 f24; } T_37EE80;
typedef struct { u8 p0[0x1C]; T_37EE80 *f1C; } R_37EE80;
typedef struct { u8 p0[0x5D0]; s32 f5D0; u8 p5D4[0x5E0 - 0x5D4]; s32 f5E0; u8 p5E4[0x690 - 0x5E4]; s32 f690; u8 p694[0x6A0 - 0x694]; s32 f6A0; u8 p6A4[0x25CC - 0x6A4]; s32 f25CC; } A_37EE80;
typedef struct { u8 p0[0x24C]; s32 f24C; u8 p250[0x460 - 0x250]; } E_37EE80;
extern u8 *level_cameras_00383508;
typedef struct { u8 p0[0x10]; s32 f10; u8 p14[0xC]; } G2_37EE80;
extern G2_37EE80 *D_001D9E50;
extern A_37EE80 hero_00383508;
extern E_37EE80 camera_views_00383508[];
extern u8 camera_view_hero_infos[];
extern s32 point_in_cuboid(void *, s32, s32);
extern S_37D000 camera_type_table[];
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
typedef struct { u8 p0[2]; u8 b2; u8 b3; u8 p4[0x50 - 4]; u128_37F4F8 q50; u128_37F4F8 q60; u8 p70[0xC0 - 0x70]; u128_37F4F8 qC0; u128_37F4F8 qD0; u8 pE0[0x460 - 0xE0]; } E_37F4F8;
extern E_37F4F8 camera_blend_states_00383B80[];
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
} B_3801C0;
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
    B_3801C0 b;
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
extern f32 screen_fade_black_00384EA8;
typedef struct { u8 pad[0xC8]; f32 fC8; f32 fCC; u8 fD0[0x460 - 0xD0]; } S_3807F0;
extern f32 approach_float(f32 *, f32, f32);
extern s32 timer_tick(void *);
extern f32 screen_fade_white_00384F98;
typedef struct { u8 pad[0xD4]; f32 fD4; f32 fD8; f32 fDC; u8 fE0[0x460 - 0xE0]; } S_3808E0;
extern f32 approach_float(f32 *, f32, f32);
extern s32 timer_tick(void *);
typedef struct { u128_t q0; u128_t q1; u8 pad[0x360]; f32 f380[4]; f32 f390[4]; f32 f3a0[4]; f32 f3b0[4]; f32 f3c0[4]; f32 f3d0[4]; u128_t q3e0; u8 pad2[0x70]; } E_003809F0;
extern E_003809F0 camera_views_003850A8[];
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
extern void camera_select(s32);
extern void matrix_to_angles();
extern void fog_update_from_volume();
extern void update_camera_fov(s32);
typedef struct { u8 p0[0x10]; u8 pos[0x10]; u8 b20; } O_380D48;
typedef struct {
    O_380D48 *obj; s32 state; f32 f8; s32 pC;
    s16 h10[16]; s16 h30[16]; s32 c50[16]; f32 f90[16]; f32 fD0[16];
} S_380D48;
extern S_380D48 lens_flare;
extern s32 screen_center_x_00385400, screen_center_y_00385400, screen_offset_x_00385400, screen_offset_y_00385400;
extern f32 vec_distance(void *, void *);
extern void world_to_screen(f32 *, void *);
extern void fx_screen_rect_textured(s32, s32, s32, s32, s32, s32, s32, s32, long, long);
typedef struct {
    u8 p0[0x10]; f32 f10; s32 f14; s32 f18; f32 f1C; u8 p20[6]; s16 h26; f32 f28; s32 f2C;
    u8 p30[8]; f32 f38; f32 f3C;
} S_3810C0;
extern void hud_sprite(f32, f32, f32, f32, f32, s32, s32, long, s32, s32, s32, s32, f32, f32);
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
typedef struct { f32 f0; s16 h4; u8 p6[0xA]; f32 f10; } P_3813E0;
extern S_3813E0 hero;
extern f32 reticle_size_scale, reticle_size_max, reticle_size_min, reticle_fade_speed, reticle_outer_ring_angle, reticle_spin_speed, reticle_gauge_ref_health, reticle_gauge_arc_scale;
extern s32 reticle_ring_colours, reticle_ring_faded_colours;
extern f32 reticle_ring_start_scales;
extern s32 reticle_gauge_texture, reticle_gauge_outer_colour_0, reticle_gauge_outer_colour_1, reticle_gauge_outer_colour_2, reticle_gauge_outer_colour_3, reticle_gauge_inner_scale, reticle_gauge_outer_scale, reticle_gauge_back_colour, reticle_gauge_fill_colour;
extern s32 screen_offset_x_00385A98, screen_offset_y_00385A98;
extern P_3813E0 *moby_damage_record(u8 *);
extern void world_to_screen(f32 *, void *);
extern f32 vec_distance(void *, void *);
extern f32 fast_atan2(f32, f32);
extern void hud_sprite(f32, f32, f32, f32, f32, s32, s32, long, s32, s32, s32, s32, f32, f32);
extern void hud_arc(s32, s32, s32, s32, s32 *, s32 *, s32, s32, f32, f32);
typedef struct { u8 p0[0x20]; u8 b20; } H_381A50;
typedef struct { u8 p0[0x10]; f32 f10; u8 p14[0xC]; H_381A50 *f20; u8 b24; u8 b25; u8 p26[0xA]; f32 f30, f34; u8 p38[8]; } E_381A50;
typedef struct { E_381A50 e[14]; s32 n; } T_381A50;
extern T_381A50 D_00224BC0_00386108;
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
} R_381C18;
extern R_381C18 env_fog_volumes[];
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
typedef struct { u8 p0[0x228]; f32 f228; f32 f22C; u8 p230[8]; f32 f238; f32 f23C; u8 p240[0x10]; s32 f250; s32 f254; s32 f258; } S_3821E8;
extern S_3821E8 render_view_state;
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
extern s32 screen_offset_x_00387648, screen_offset_y_00387648, gs_window_right_00387648, gs_window_bottom_00387648;
extern s32 moby_draw_callback_count[], draw_callback_early_count[], draw_callback_middle_count[], moby_effect_callback_count[], draw_callbacks_late_count[], flat_decal_count[], letterbox_active[], letterbox_height[];
extern s32 visibility_fallback_mode[], D_001D99D4[], D_001D99D8[], surface_height_hook_active[];
extern u8 banded_overlay_enabled, D_001D58C0, queued_screen_fill;
extern s32 flat_surface_enabled;
extern u32 *packet_write_ptr_00388348;
extern u32 *packet_write_ptr_g;
extern u8 gfx_frame_start_packet[];
extern u8 draw_env_packet[];
extern long gs_scissor_regs[];
typedef struct { u8 p0[0x240]; s32 f240, f244, f248, f24C, f250, f254, f258; } S_225980_3838C0;
extern S_225980_3838C0 render_view_state_00388348;
extern void copy_memory_aligned();
extern void packet_set_gs_register(s32, unsigned long);
extern unsigned long gfx_display_register_values[];
extern void render_target_begin(s32, s32, s32, s32);
extern void packet_set_gs_register(s32, unsigned long);
extern void gfx_draw_center_mask_rect(s32, s32);
extern void gfx_put_draw_env(void);
typedef int u128_00384420 __attribute__((mode(TI)));
typedef struct { u8 pad[0x450]; s32 x450; u8 pad454[0xC]; } P_00384420;
typedef struct { u8 pad0[4]; s16 x4; } C_00384420;
typedef struct { u128_00384420 q[4]; } Q_00384420;
extern C_00384420 *sky_data;
extern s32 draw_layer_flags;
extern s32 vu1_loaded_program;
extern s32 frame_blur_request_flags;
extern s32 vram_top_reserved;
extern s32 draw_callback_early_count_00388ED8;
extern s32 draw_callback_middle_count_00388ED8;
extern u8 queued_screen_fill;
extern s32 game_mode;
extern s32 moby_draw_callback_count_00388ED8;
extern s32 moby_effect_callback_count_00388ED8;
extern s32 depth_blur_requested;
extern s32 depth_blur_requested_last;
extern s32 draw_callbacks_late_count_00388ED8;
extern volatile s32 front_gui_hidden;
extern s32 current_view_index;
extern P_00384420 camera_views_00388ED8[];
extern u8 screen_tint_red;
extern u8 screen_tint_green;
extern u8 screen_tint_blue;
extern u8 screen_tint_alpha;
extern f32 screen_fade_black;
extern f32 screen_fade_white[2];
extern s32 split_screen_mode;
extern u8 banded_overlay_enabled;
extern s32 banded_overlay_record;
extern u8 D_100AE0[];
extern s32 display_is_50hz[];
extern f32 frame_timer_load;
extern s32 visibility_fallback_mode_00388ED8;
extern u8 tfrag_visible_list[];
extern u8 shrub_visible_list[];
extern Q_00384420 D_00225AA0;
extern Q_00384420 D_00334EC0;
extern void queue_clear_packet(s32);
extern void view_matrices_update(void);
extern void anim_pose_slots_update(void);
extern void occlusion_update(void);
extern void queue_frame_setup(void);
extern void sky_draw_pass(void);
extern void tfrag_draw(void);
extern void packet_add_irq_tag(s32);
extern void tie_display_list_build(void);
extern void packet_add_test_alpha_tex1(void);
extern void begin_dma_section(s32);
extern void dma_close_draw_section(void);
extern void packet_add_test_alpha(void);
extern void front_shrubs_draw(void);
extern void fill_screen_00388ED8(u8 *);
extern void draw_moby_display(void);
extern void moby_draw_all(void);
extern void packet_set_gs_register(s32, unsigned long);
extern void lens_flare_draw(void);
extern void flush_cache_syscall(s32);
extern void particle_draw_all(void);
extern void glow_draw_blur(s32);
extern void glow_draw_composite(void);
extern void depth_blur_draw(s32);
extern void reticle_markers_draw(s32);
extern void gfx_queue_fs_aa_resolve(void);
extern s32 screen_is_pending(s32);
extern void widget3d_set_aspect_correction(s32);
extern void gui_draw_hooks(void);
extern void hud_widgets_draw(void);
extern void gui_run_deferred_calls(void);
extern void front_gui_draw_context(s32);
extern void gui_run_deferred_calls_2(void);
extern void func_00381C70(void);
extern void vif0_send_chain(void *);
extern void packet_wait_flags(s32);
extern void tfrag_lights_apply(void *);
extern void patch_tfrag_gifs(void);
extern void tie_proc(void);
extern void patch_tie_gifs(void);
extern void moby_lights_apply(void *);
extern void shrub_patch_packet_textures(void);
extern void patch_moby_gifs(void);
extern void fog_apply(s32);
extern s32 D_001D9BF4_00389620;
extern s32 packet_write_ptr_00389620;
extern s32 texture_table_count;
extern long texture_cache_entries_00389620[];
extern s32 hud_header;
extern s32 hud_image_pages;
extern volatile s32 hud_palette_pages;
extern s32 texture_upload_count;
extern s32 vram_alloc_base;
extern s32 vram_alloc_ptr_00389620;
extern unsigned long screen_copy_tex0_256, screen_copy_tex0_64;
extern s32 indexed_frame_clut_block;
extern s32 gs_buffer_addresses_00389620[];
extern void font_textures_invalidate(void);
extern u32 *packet_write_ptr_00389750;
extern u32 *D_001D9BF4_00389750;
extern u32 *D_001D9BF8_00389750;
extern void texture_upload_queue_flush();
extern s32 packet_add_texflush_tex0_00389750();

/* localdecomp:start func_00389978 */
typedef struct { unsigned long tex0; u16 pixel_offset; u16 palette_offset; u8 width_log2; u8 height_log2; s16 psm; } TextureEntry;
typedef struct { s32 palette_src; s16 h4; s16 palette_block; s32 pixel_src; u8 width_log2; u8 height_log2; s16 pixel_block; } TextureUpload;
extern TextureEntry texture_cache_entries[];
extern TextureUpload texture_upload_queue[];
extern s32 gs_buffer_addresses[];
extern s32 vram_alloc_ptr;
extern s32 texture_upload_count;
extern s32 texture_data_base;
__asm__(".extern D_001D58E0, 8");
__asm__(".extern D_001D58E8, 8");
__asm__(".extern D_001D58F0, 4");
extern unsigned long screen_copy_tex0_256;
extern unsigned long screen_copy_tex0_64;
extern s32 indexed_frame_clut_block;
/* the packet pointer, reloaded after every store */
extern u32 *packet_write_ptr_00389978[1];
extern u8 screen_copy_256_packet[];
extern u8 screen_copy_64_packet[];
/* Returns the GS TEX0 value for texture texture_id, allocating video memory and queuing the
   pixel and palette upload on first use. Negative ids are screen buffers: -5 to -8 sample the
   frame or depth buffers directly, while -1/-2 (256x256) and -3/-4 (64x64) are reduced copies of
   the screen that are rendered once and then cached. */
long fx_tex0(s32 texture_id) {
    if (texture_id < 0) {
        if (texture_id == -5) {
            return ((unsigned long)(gs_buffer_addresses[2] >> 8) | ((unsigned long)(8) << 14) | ((unsigned long)(0x30) << 20) | ((unsigned long)(9) << 26) |
                ((unsigned long)(9) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(0) << 37) |
                ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(0) << 61));
        } else if (texture_id == -8) {
            return ((unsigned long)(gs_buffer_addresses[1] >> 8) | ((unsigned long)(8) << 14) | ((unsigned long)(0x1B) << 20) | ((unsigned long)(9) << 26) |
                ((unsigned long)(9) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(indexed_frame_clut_block) << 37) |
                ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(1) << 61));
        } else if (texture_id == -7) {
            return ((unsigned long)(gs_buffer_addresses[0] >> 8) | ((unsigned long)(8) << 14) | ((unsigned long)(0) << 20) | ((unsigned long)(9) << 26) |
                ((unsigned long)(9) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(0) << 37) |
                ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(0) << 61));
        } else if (texture_id == -6) {
            return ((unsigned long)(gs_buffer_addresses[1] >> 8) | ((unsigned long)(8) << 14) | ((unsigned long)(0) << 20) | ((unsigned long)(9) << 26) |
                ((unsigned long)(9) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(0) << 37) |
                ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(0) << 61));
        } else if (texture_id == -2 || texture_id == -1) {
            s32 buffer_addr;
            unsigned long value;
            if (screen_copy_tex0_256 != 0) return screen_copy_tex0_256;
            buffer_addr = (vram_alloc_ptr + 0x1FFF) & ~0x1FFF;
            vram_alloc_ptr = buffer_addr + 0x20000;
            packet_write_ptr_00389978[0][0] = 0x10000003;
            packet_write_ptr_00389978[0][1] = 0;
            packet_write_ptr_00389978[0][2] = 0;
            packet_write_ptr_00389978[0][3] = 0x50000003;
            packet_write_ptr_00389978[0][4] = 0x8001;
            packet_write_ptr_00389978[0][5] = 0x20000000;
            packet_write_ptr_00389978[0][6] = 0xEE;
            packet_write_ptr_00389978[0][7] = 0;
            *(unsigned long *)&packet_write_ptr_00389978[0][8] = (long)(buffer_addr >> 13) | 0x2040000;
            packet_write_ptr_00389978[0][10] = 0x4D;
            packet_write_ptr_00389978[0][11] = 0;
            *(unsigned long *)&packet_write_ptr_00389978[0][12] = ((unsigned long)(gs_buffer_addresses[1] >> 8) | ((unsigned long)(8) << 14) | ((unsigned long)(0) << 20) | ((unsigned long)(9) << 26) |
                ((unsigned long)(9) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(0) << 37) |
                ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(0) << 61));
            packet_write_ptr_00389978[0][14] = 7;
            packet_write_ptr_00389978[0][15] = 0;
            packet_write_ptr_00389978[0][16] = 0x3000002F;
            packet_write_ptr_00389978[0][17] = (u32)screen_copy_256_packet;
            packet_write_ptr_00389978[0][18] = 0;
            packet_write_ptr_00389978[0][19] = 0x5000002F;
            value = ((unsigned long)(buffer_addr >> 8) | ((unsigned long)(4) << 14) | ((unsigned long)(2) << 20) | ((unsigned long)(8) << 26) |
                ((unsigned long)(8) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(0) << 37) |
                ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(0) << 61));
            screen_copy_tex0_256 = value;
            packet_write_ptr_00389978[0] += 0x14;
            return value;
        } else if (texture_id == -4 || texture_id == -3) {
            s32 buffer_addr;
            unsigned long value;
            if (screen_copy_tex0_64 != 0) return screen_copy_tex0_64;
            buffer_addr = (vram_alloc_ptr + 0x1FFF) & ~0x1FFF;
            vram_alloc_ptr = buffer_addr + 0x2000;
            packet_write_ptr_00389978[0][0] = 0x10000003;
            packet_write_ptr_00389978[0][1] = 0;
            packet_write_ptr_00389978[0][2] = 0;
            packet_write_ptr_00389978[0][3] = 0x50000003;
            packet_write_ptr_00389978[0][4] = 0x8002;
            packet_write_ptr_00389978[0][5] = 0x10000000;
            packet_write_ptr_00389978[0][6] = 0xEE;
            packet_write_ptr_00389978[0][7] = 0;
            *(unsigned long *)&packet_write_ptr_00389978[0][8] = (long)(buffer_addr >> 13) | 0x2010000;
            packet_write_ptr_00389978[0][10] = 0x4D;
            packet_write_ptr_00389978[0][11] = 0;
            *(unsigned long *)&packet_write_ptr_00389978[0][12] = ((unsigned long)(gs_buffer_addresses[1] >> 8) | ((unsigned long)(8) << 14) | ((unsigned long)(0) << 20) | ((unsigned long)(9) << 26) |
                ((unsigned long)(9) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(0) << 37) |
                ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(0) << 61));
            packet_write_ptr_00389978[0][14] = 7;
            packet_write_ptr_00389978[0][15] = 0;
            packet_write_ptr_00389978[0][16] = 0x3000002F;
            packet_write_ptr_00389978[0][17] = (u32)screen_copy_64_packet;
            packet_write_ptr_00389978[0][18] = 0;
            packet_write_ptr_00389978[0][19] = 0x5000002F;
            value = ((unsigned long)(buffer_addr >> 8) | ((unsigned long)(1) << 14) | ((unsigned long)(2) << 20) | ((unsigned long)(6) << 26) |
                ((unsigned long)(6) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(0) << 37) |
                ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(0) << 61));
            screen_copy_tex0_64 = value;
            packet_write_ptr_00389978[0] += 0x14;
            return value;
        }
    } else {
        TextureEntry *entry = &texture_cache_entries[texture_id];
        if (entry->tex0 == 0) {
            s32 vram_addr = vram_alloc_ptr;
            s32 buffer_width_log2;
            s32 palette_block, pixel_block, upload_count;
            unsigned long value;
            buffer_width_log2 = entry->width_log2;
            buffer_width_log2 -= 6;
            if (buffer_width_log2 < 0) buffer_width_log2 = 0;
            palette_block = vram_addr >> 8;
            vram_addr += 0x400;
            pixel_block = vram_addr >> 8;
            value = ((unsigned long)(pixel_block) | ((unsigned long)(1 << buffer_width_log2) << 14) | ((unsigned long)(entry->psm) << 20) | ((unsigned long)(entry->width_log2) << 26) |
                ((unsigned long)(entry->height_log2) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(palette_block) << 37) |
                ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(4) << 61));
            vram_alloc_ptr = vram_addr + (1 << (entry->width_log2 + entry->height_log2));
            entry->tex0 = value;
            /* No room left in video memory: the value is returned but no upload is queued. */
            if (0x3FF000 - vram_top_reserved < vram_alloc_ptr) return value;
            upload_count = texture_upload_count;
            if (upload_count < 0x40) {
                TextureUpload *upload = &texture_upload_queue[upload_count];
                upload->palette_src = texture_data_base + (entry->palette_offset << 6);
                upload->h4 = 0;
                upload->palette_block = palette_block;
                texture_upload_queue[upload_count].pixel_src = texture_data_base + (entry->pixel_offset << 6);
                upload->width_log2 = entry->width_log2;
                upload->height_log2 = entry->height_log2;
                upload->pixel_block = pixel_block;
                texture_upload_count = upload_count + 1;
            }
        }
    }
    return texture_cache_entries[texture_id].tex0;
}
/* localdecomp:end func_00389978 */

/* localdecomp:start func_00389EF0 */
extern s32 vram_alloc_ptr;
extern s32 packet_write_ptr;
extern u8 texture_upload_packet_4bit[];
extern u8 texture_upload_packet_8bit[];
extern void copy_memory_aligned();
extern void packet_add_texflush_tex0();
/* Uploads a 2^width_log2 by 2^height_log2 texture from src to the next free video memory using a
   prepared transfer packet (a separate one for 4-bit pixels, psm 0x14). Returns the destination
   block number. */
s32 upload_texture(s32 src, s32 width_log2, s32 height_log2, s32 psm) {
    s32 buffer_width = width_log2 - 6;
    s32 quadwords;
    s32 vram_addr;
    s32 block;
    u8 *packet;
    if (buffer_width < 0) buffer_width = 0;
    quadwords = (1 << (width_log2 + height_log2)) >> 4;
    buffer_width = 1 << buffer_width;
    if (psm == 0x14) {
        quadwords = (1 << (width_log2 + height_log2)) >> 5;
        copy_memory_aligned(packet_write_ptr, texture_upload_packet_4bit, 0x70);
    } else {
        copy_memory_aligned(packet_write_ptr, texture_upload_packet_8bit, 0x70);
    }
    vram_addr = vram_alloc_ptr;
    block = vram_addr >> 8;
    vram_alloc_ptr = vram_addr + (quadwords << 4);
    packet = (u8 *)packet_write_ptr;
    *(u8 *)(packet + 0x26) = buffer_width;
    *(s32 *)(packet + 0x64) = src;
    *(s16 *)(packet + 0x24) = block;
    *(s32 *)(packet + 0x30) = 1 << width_log2;
    *(s32 *)(packet + 0x34) = 1 << height_log2;
    *(s32 *)(packet + 0x50) = quadwords | 0x8000;
    *(s32 *)(packet + 0x60) = quadwords | 0x30000000;
    *(s32 *)(packet + 0x6C) = quadwords | 0x50000000;
    packet_write_ptr = packet_write_ptr + 0x70;
    packet_add_texflush_tex0();
    return block;
}
/* localdecomp:end func_00389EF0 */

/* localdecomp:start func_0038A028 */
extern s32 vram_alloc_ptr;
extern s32 packet_write_ptr;
extern u8 palette_upload_packet_4bit[];
extern u8 palette_upload_packet_8bit[];
extern void copy_memory_aligned();
extern void packet_add_texflush_tex0();
/* Uploads a palette from src to the next free video memory: 0x100 bytes when psm is 0x14 (4-bit
   pixels), otherwise 0x400. Returns the destination block number. */
s32 upload_palette(s32 src, s32 psm) {
    u8 *packet;
    s32 block = vram_alloc_ptr >> 8;
    if (psm == 0x14) {
        copy_memory_aligned(packet_write_ptr, palette_upload_packet_4bit, 0x70);
        vram_alloc_ptr = vram_alloc_ptr + 0x100;
    } else {
        copy_memory_aligned(packet_write_ptr, palette_upload_packet_8bit, 0x70);
        vram_alloc_ptr = vram_alloc_ptr + 0x400;
    }
    packet = (u8 *)packet_write_ptr;
    *(s32 *)(packet + 0x64) = src;
    *(s16 *)(packet + 0x24) = block;
    packet_write_ptr = packet_write_ptr + 0x70;
    packet_add_texflush_tex0();
    return block;
}
/* localdecomp:end func_0038A028 */

/* localdecomp:start func_0038A0E0 */
/* Builds a GS TEX0 register value from the texture block, palette block, log2 width and height
   and pixel format, with the palette load control set to 4. */
unsigned long make_tex0(s32 texture_block, s32 palette_block, s32 width_log2, s32 height_log2, s32 psm) {
    s32 buffer_width = width_log2 - 6;
    if (buffer_width < 0) buffer_width = 0;
    buffer_width = 1 << buffer_width;
    return ((unsigned long)(texture_block) | ((unsigned long)(buffer_width) << 14) | ((unsigned long)(psm) << 20) | ((unsigned long)(width_log2) << 26) |
        ((unsigned long)(height_log2) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(palette_block) << 37) |
        ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(4) << 61));
}
/* localdecomp:end func_0038A0E0 */

/* localdecomp:start func_0038A140 */
extern s32 moby_draw_callback_count_0038A140;
extern s32 moby_draw_callbacks_0038A140[];
extern s32 moby_draw_callback_args[];
/* Appends a callback and its argument to the first per-frame callback list (at most 64 entries). */
void front_draw_callback_add(s32 callback_fn, s32 arg) {
    if (moby_draw_callback_count_0038A140 < 64) {
        moby_draw_callbacks_0038A140[moby_draw_callback_count_0038A140] = callback_fn;
        moby_draw_callback_args[moby_draw_callback_count_0038A140] = arg;
        moby_draw_callback_count_0038A140++;
    }
}
/* localdecomp:end func_0038A140 */

/* localdecomp:start func_0038A190 */
extern s32 moby_draw_callback_count_0038A190;
extern void (*moby_draw_callbacks[])(s32);
extern s32 moby_draw_callback_args[];
/* Calls every entry of the first callback list with its argument. The list is not cleared here. */
void front_draw_callbacks_run(void) {
    s32 i;
    for (i = 0; i < moby_draw_callback_count_0038A190; i++) moby_draw_callbacks[i](moby_draw_callback_args[i]);
}
/* localdecomp:end func_0038A190 */

/* localdecomp:start func_0038A208 */
extern s32 draw_callback_early_count_0038A208;
extern void (*draw_callbacks_early[])(s32);
extern s32 draw_callbacks_early_args[];
/* Calls every entry of the callback list at `draw_callbacks_early` with its argument. The list is not
   cleared here. */
void front_early_draw_callbacks_run(void) {
    s32 i;
    for (i = 0; i < draw_callback_early_count_0038A208; i++) draw_callbacks_early[i](draw_callbacks_early_args[i]);
}
/* localdecomp:end func_0038A208 */

/* localdecomp:start func_0038A280 */
extern s32 draw_callback_middle_count_0038A280;
extern void (*draw_callbacks_middle[])(s32);
extern s32 draw_callbacks_middle_args[];
/* Calls every entry of the callback list at `draw_callbacks_middle` with its argument. The list is not
   cleared here. */
void front_pre_moby_draw_callbacks_run(void) {
    s32 i;
    for (i = 0; i < draw_callback_middle_count_0038A280; i++) draw_callbacks_middle[i](draw_callbacks_middle_args[i]);
}
/* localdecomp:end func_0038A280 */

/* localdecomp:start func_0038A2F8 */
extern s32 moby_effect_callback_count_0038A2F8;
extern s32 moby_effect_callback_args[];
extern s32 moby_effect_callbacks_0038A2F8[];
/* Appends a callback and its argument to the callback list at `moby_effect_callbacks` (at most 64 entries). */
void front_draw_callback2_add(s32 callback_fn, s32 arg) {
    s32 count = moby_effect_callback_count_0038A2F8;
    if (count < 0x40) {
        moby_effect_callbacks_0038A2F8[count] = callback_fn;
        moby_effect_callback_args[count] = arg;
        moby_effect_callback_count_0038A2F8 = count + 1;
    }
}
/* localdecomp:end func_0038A2F8 */

/* localdecomp:start func_0038A348 */
extern s32 moby_effect_callback_count_0038A348;
extern void (*moby_effect_callbacks[])(s32);
extern s32 moby_effect_callback_args[];
/* Calls every entry of the callback list at `moby_effect_callbacks` with its argument. The list is not
   cleared here. */
void front_draw_callbacks2_run(void) {
    s32 i;
    for (i = 0; i < moby_effect_callback_count_0038A348; i++) moby_effect_callbacks[i](moby_effect_callback_args[i]);
}
/* localdecomp:end func_0038A348 */

/* localdecomp:start func_0038A3C0 */
extern int draw_callbacks_late_count_0038A3C0;
extern void (*draw_callbacks_late[])(int);
extern int draw_callbacks_late_args[];

/* Calls every entry of the callback list at `draw_callbacks_late` with its argument. The list is not
   cleared here. */
void front_frame_draw_callbacks_run(void) {
    int index;
    register void (**callbacks)(int) __asm__("$17");
    register int *arguments __asm__("$18");

    index = 0;
    if (draw_callbacks_late_count_0038A3C0 > 0) {
        arguments = draw_callbacks_late_args;
        __asm__ volatile("" : "+r"(arguments));
        callbacks = draw_callbacks_late;
        do {
            index++;
            (*callbacks)(*arguments);
            callbacks++;
            arguments++;
        } while (index < draw_callbacks_late_count_0038A3C0);
    }
}
/* localdecomp:end func_0038A3C0 */

/* localdecomp:start func_0038A438 */
typedef struct { f32 x, y, z, w; } V_385980;
typedef union { u128_t q; V_385980 v; } DecalVec4;
typedef struct { f32 x, y, u, v; } DecalCorner;
typedef struct { DecalVec4 v[4]; s32 col[4]; f32 uv[4][2]; long f70, f78, f80, f88; } DecalQuad;
extern long fx_tex0(s32);
extern void fx_quad_draw();
__asm__(".extern D_001D5900, 8");
extern s32 flat_decal_corners[2];
extern s32 flat_decal_count_0038A438;
extern DecalVec4 flat_decal_list[];
/* Draws the queued flat decals (probably blob shadows) with texture 0: each entry of the table
   at D_00227000 is a position with a size in w, followed by an axis, and becomes a quad lying in
   the plane perpendicular to that axis. */
void front_flat_decals_draw(void) {
    DecalQuad quad;
    DecalVec4 axis;
    s32 i, j, k;
    f32 along_axis, size;
    if (flat_decal_count_0038A438 == 0) return;
    quad.f78 = fx_tex0(0);
    quad.f80 = 0xFF9000000260UL;
    quad.f70 = 5;
    quad.f88 = 0x8000000044UL;
    for (j = 0; j < 4; j++) {
        quad.uv[j][0] = ((DecalCorner *)flat_decal_corners)[j].u;
        quad.uv[j][1] = ((DecalCorner *)flat_decal_corners)[j].v;
        quad.col[j] = 0x40808080;
    }
    for (i = 0; i < flat_decal_count_0038A438; i++) {
        axis.q = flat_decal_list[i * 2].q;
        vec_set_length((s32)&axis, (s32)&axis, 1.0f);
        size = ((DecalVec4 *)((u8 *)flat_decal_list + i * 32 - 16))->v.w;
        for (k = 0; k < 4; k++) {
            DecalCorner *corner = &((DecalCorner *)flat_decal_corners)[k];
            along_axis = corner->x * axis.v.x + corner->y * axis.v.y;
            quad.v[k].q = ((DecalVec4 *)((u8 *)flat_decal_list + i * 32 - 16))->q;
            quad.v[k].v.x += (corner->x - axis.v.x * along_axis) * size;
            quad.v[k].v.y += (corner->y - axis.v.y * along_axis) * size;
            quad.v[k].v.z -= axis.v.z * along_axis * size;
        }
        fx_quad_draw(&quad, 0, 0);
    }
}
/* localdecomp:end func_0038A438 */

/* localdecomp:start func_0038A618 */
extern u32 *packet_write_ptr_0038A618;
__asm__(".extern D_001DA050_g, 4");
extern u32 *packet_write_ptr_g;
__asm__(".extern D_001D9BC8_g, 4");
extern s32 frame_counter_total_g;
extern s32 frame_counter_total_0038A618;
extern u8 fade_frame_packet[];
extern void packet_wait_flags(s32);
extern s32 sce_gs_sync_v(s32);
extern void packet_buffers_reset(void);
extern void packet_buffer_kick(void);
extern void packet_buffer_swap();
extern void gfx_put_draw_env(void);
extern void queue_clear_packet(s32);
extern void gfx_queue_second_draw_env(void);
extern void packet_set_gs_register(s32, unsigned long);
/* Fades the screen to black over the given number of frames, waiting for each one, then presents
   one more frame. */
void fade_to_black(s32 frames) {
    s32 i;
    s32 keep_alpha;
    packet_wait_flags(1);
    i = frames - 1;
    sce_gs_sync_v(0);
    frame_counter_total_g = frame_counter_total_0038A618 + 1;
    packet_buffers_reset();
    while (i >= 0) {
        gfx_put_draw_env();
        queue_clear_packet(1);
        gfx_queue_second_draw_env();
        packet_set_gs_register(0x42, 0x8000000044UL);
        keep_alpha = (i << 7) / (i + 1);
        i--;
        packet_set_gs_register(1, (long)(0x80 - keep_alpha) << 24);
        packet_write_ptr_0038A618[0] = 0x30000014;
        packet_write_ptr_0038A618[1] = (u32)fade_frame_packet;
        packet_write_ptr_0038A618[2] = 0;
        packet_write_ptr_0038A618[3] = 0x50000014;
        packet_write_ptr_g = packet_write_ptr_0038A618 + 4;
        packet_wait_flags(1);
        sce_gs_sync_v(0);
        frame_counter_total_g = frame_counter_total_0038A618 + 1;
        packet_buffer_kick();
        packet_buffer_swap();
    }
    packet_wait_flags(1);
    sce_gs_sync_v(0);
    frame_counter_total_g = frame_counter_total_0038A618 + 1;
    packet_buffers_reset();
    gfx_put_draw_env();
    queue_clear_packet(1);
}
/* localdecomp:end func_0038A618 */

/* localdecomp:start func_0038A798 */
extern s32 movie_play_flags;
extern s32 scene_frame_count[];
extern s32 font_current_index;
extern s32 display_is_50hz[];
extern f32 fast_cos(f32);
extern void colour_lerp(s32, s32, f32);
extern void font_select(s32);
extern s32 text_get(s32);
extern void font_draw_string(f32, f32, f32, unsigned long, s32, s32, f32, s32, s32, unsigned long, f32, f32);
/* When `movie_play_flags` is 1, draws text string 0x244 near the top of the screen, pulsing between two
   colors over a 100-tick cycle. It sits higher in widescreen. */
void front_pulsing_top_message_draw(void) {
    f32 pulse, text_y;
    s32 saved_state, n;
    if (movie_play_flags == 1) {
        n = ((u8 *)display_is_50hz)[0xAD] ? 0x30 : 0x5A;
        pulse = (f32)(scene_frame_count[0] % 100) / 50.0f - 1.0f;
        if (pulse < -1.0f) pulse = -1.0f;
        if (1.0f < pulse) pulse = 1.0f;
        text_y = n;
        pulse = fast_cos(pulse * 3.1415927f);
        n = ((s32 (*)(s32, s32, f32))colour_lerp)(0x7FE0E0E0, 0x5F66CCFF, (pulse + 1.0f) * 0.5f);
        saved_state = font_current_index;
        font_select(0);
        font_draw_string(480.0f, text_y, 1.0f, n, text_get(0x244), -1, 1.0f, 2, 1, 0x80000000, 1.0f, 1.0f);
        font_select(saved_state);
    }
}
/* localdecomp:end func_0038A798 */

/* localdecomp:start func_0038A8F8 */
typedef struct { s16 start, end, text[7]; } SubtitleCue;
typedef struct { u8 pad[0x34]; s32 time; u8 pad38[0x14]; u8 *subs; } SubtitlePlayback;
extern SubtitlePlayback moby_display_holder;
extern u8 display_is_50hz_0038A8F8[];
typedef struct { s32 w, h; } ScreenExtent;
extern ScreenExtent screen_width_0038A8F8;
extern void font1_draw_centered(s32, s32, unsigned long, u8 *, s32);
extern void font1_draw_string(s32, s32, s32, u8 *, s32);
extern void font_set_window_forward(u16 *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void font1_text_box_draw(u16 *, unsigned long, u8 *, s32);
extern u32 libc_strlen(u8 *);
extern void draw_rounded_box(s32, s32, s32, s32, s32, s32);

/* from frontbin's func_0038A518 (src/frontbin/382380.c) */
/* Draws the subtitle lines that are active at the current playback time, in the selected
   language. Cue times are converted from 60 Hz to 50 Hz ticks. Lines starting with '*' show even
   with subtitles off ('**' ones at the upper left); a normal line gets a fading backing box, and
   only the first one active is drawn. */
void draw_subtitles(void) {
    SubtitleCue *cues_end;
    SubtitleCue *cue;
    s32 language;
    s32 line_y;
    s32 now_ticks, show_from, show_until;

    if (!moby_display_holder.subs) return;
    language = 0;
    if (display_is_50hz_0038A8F8[0xB7] == 5) language = display_is_50hz_0038A8F8[0xB7] - 2;
    else if (display_is_50hz_0038A8F8[0xB7] == 4) language = display_is_50hz_0038A8F8[0xB7];
    else if (display_is_50hz_0038A8F8[0xB7] >= 2 && display_is_50hz_0038A8F8[0xB7] < 6) language = display_is_50hz_0038A8F8[0xB7] - 1;

    cues_end = (SubtitleCue *)(moby_display_holder.subs + ((SubtitleCue *)moby_display_holder.subs)->text[0]);
    cue = (SubtitleCue *)moby_display_holder.subs;
    line_y = 0xD0;
    for (; cue < cues_end; cue++) {
        now_ticks = moby_display_holder.time;
        show_from = (cue->start * 5 + 2) / 6;
        if (now_ticks < show_from) continue;
        show_until = (cue->end * 5 + 2) / 6;
        if (show_until < now_ticks) continue;
        if (!display_is_50hz_0038A8F8[6] && moby_display_holder.subs[cue->text[language]] != '*') continue;
        if (moby_display_holder.subs[cue->text[language]] == '*') {
            s32 y = 0x40;
            s32 alpha = 0xB0000000;
            s32 now;
            if (moby_display_holder.subs[cue->text[language] + 1] != '*') y = screen_width_0038A8F8.h - 0xC8;
            else if (display_is_50hz_0038A8F8[0xAD]) y = 0x18;
            now = moby_display_holder.time;
            if ((cue->end * 5 + 2) / 6 - now < 0x12)
                alpha = (s32)((cue->end * 5 + 2) / 6 - (long)(now - 1)) << 27;
            else if (now - (cue->start * 5 + 2) / 6 < 0x12)
                alpha = (s32)(now - (long)((cue->start * 5 + 2) / 6 - 1)) << 27;
            if ((moby_display_holder.subs + cue->text[language])[1] != '*') {
                font1_draw_centered(0x100, line_y, alpha | 0xE0E0E0, (moby_display_holder.subs + cue->text[language]) + 1, -1);
                line_y += 0x14;
            } else {
                font1_draw_string(0x20, y, alpha | 0xE0E0E0, (moby_display_holder.subs + cue->text[language]) + 2, -1);
            }
        } else {
            u16 window[16];
            s32 fade = 0x80;
            s32 c, color, half_height, half_box_width, half_width, window_y;
            s32 screen_height = screen_width_0038A8F8.h;
            window_y = display_is_50hz_0038A8F8[0xAD] ? screen_height - 0x36 : screen_height - 0x64;
            if (show_until - now_ticks < 8) fade = (s32)(show_until - (long)(now_ticks - 1)) << 4;
            else if (now_ticks - show_from < 8) fade = (s32)(now_ticks - (long)(show_from - 1)) << 4;
            font_set_window_forward(window, 0xC8, 0x1A4, 0x28, 0x1D8, 0x100,
                          window_y, 0x12, 7);
            color = fade + (fade >> 1);
            color = color | (color << 8) | (color << 16) | (fade << 24);
            font1_text_box_draw(window, color, moby_display_holder.subs + cue->text[language], -1);
            window[5] -= 4;
            half_height = ((s16)window[7] >> 1) + 5;
            half_width = (s16)window[6] >> 1;
            half_box_width = half_width + 10;
            if ((s16)window[5] + half_height > screen_width_0038A8F8.h - 0x14)
                window[5] = screen_width_0038A8F8.h - (((s16)window[7] >> 1) + 0x19);
            /* The first draw call above only sizes the window (probably because of flag 4); the
               text is drawn after the backing box. Strings of 150 characters or more are not
               drawn. */
            window[9] &= ~4;
            if (libc_strlen(moby_display_holder.subs + cue->text[language]) < 0x96) {
                draw_rounded_box((s16)window[5] - half_height, (s16)window[5] + half_height, 0x100 - half_box_width, 0x100 + half_box_width,
                              (fade >> 1) + (fade >> 2), 0x40404);
                font1_text_box_draw(window, color, moby_display_holder.subs + cue->text[language], -1);
            }
            return;
        }
    }
}
/* localdecomp:end func_0038A8F8 */

/* localdecomp:start func_0038AD28 */
extern s32 letterbox_height_0038AD28;
extern s32 letterbox_active_0038AD28;
extern s32 screen_offset_x_0038AD28;
extern s32 screen_offset_y_0038AD28;
extern s32 gs_window_right;
extern s32 gs_window_bottom;
extern u8 option_widescreen[];
extern u8 rect_giftag_prim[];
extern u8 rect_giftag_vertices[];
/* Slides the cinematic letterbox bars in while `letterbox_active` is set and out otherwise, one pixel
   per call up to 52, and draws the black top and bottom bars. Nothing is drawn with the
   widescreen option on. */
void update_letterbox(void) {
    s32 bar_height, t, bar_height_fixed;
    u8 *dma_tag;
    u8 *prim_tag;
    u8 *prim_data;
    u8 *vertex_tag_slot;
    u8 *vertex_tag;
    u8 *vertices;
    if (letterbox_active_0038AD28 != 0) {
        if (letterbox_height_0038AD28 < 0x34) letterbox_height_0038AD28 = letterbox_height_0038AD28 + 1;
    } else {
        if (letterbox_height_0038AD28 == 0) return;
        letterbox_height_0038AD28 = letterbox_height_0038AD28 - 1;
    }
    bar_height = letterbox_height_0038AD28;
    if (bar_height == 0) return;
    if (option_widescreen[0] != 0) return;
    *(s32 *)(packet_write_ptr + 0) = 0x10000007;
    *(s32 *)(packet_write_ptr + 4) = 0;
    *(s32 *)(packet_write_ptr + 8) = 0;
    *(s32 *)(packet_write_ptr + 0xC) = 0x50000007;
    dma_tag = (u8 *)packet_write_ptr;
    packet_write_ptr = (s32)dma_tag + 0x10;
    *(u128_t *)(dma_tag + 0x10) = *(u128_t *)rect_giftag_prim;
    *(s16 *)packet_write_ptr = -0x7FFF;
    prim_tag = (u8 *)packet_write_ptr;
    prim_data = prim_tag + 0x10;
    packet_write_ptr = (s32)prim_data;
    *(long *)(prim_tag + 0x10) = 0x104;
    *(long *)(prim_data + 8) = 0x80000000UL;
    vertex_tag_slot = (u8 *)packet_write_ptr;
    packet_write_ptr = (s32)vertex_tag_slot + 0x10;
    *(u128_t *)(vertex_tag_slot + 0x10) = *(u128_t *)rect_giftag_vertices;
    *(s16 *)packet_write_ptr = -0x7FF8;
    bar_height_fixed = bar_height << 4;
    vertex_tag = (u8 *)packet_write_ptr;
    vertices = vertex_tag + 0x10;
    packet_write_ptr = (s32)vertices;
    *(long *)(vertex_tag + 0x10) = screen_offset_x_0038AD28 | ((long)screen_offset_y_0038AD28 << 16) | 0xFFFFF300000000UL;
    *(long *)(vertices + 8) = screen_offset_x_0038AD28 | ((long)(screen_offset_y_0038AD28 + bar_height_fixed) << 16) | 0xFFFFF300000000UL;
    *(long *)(vertices + 0x10) = gs_window_right | ((long)screen_offset_y_0038AD28 << 16) | 0xFFFFF300000000UL;
    *(long *)(vertices + 0x18) = gs_window_right | ((long)(screen_offset_y_0038AD28 + bar_height_fixed) << 16) | 0xFFFFF300000000UL;
    *(long *)(vertices + 0x20) = gs_window_right | ((long)gs_window_bottom << 16) | 0xFFFFF300000000UL;
    *(long *)(vertices + 0x28) = gs_window_right | ((long)(gs_window_bottom - bar_height_fixed) << 16) | 0xFFFFF300000000UL;
    *(long *)(vertices + 0x30) = screen_offset_x_0038AD28 | ((long)gs_window_bottom << 16) | 0xFFFFF300000000UL;
    *(long *)(vertices + 0x38) = screen_offset_x_0038AD28 | ((long)(gs_window_bottom - bar_height_fixed) << 16) | 0xFFFFF300000000UL;
    packet_write_ptr = packet_write_ptr + 0x40;
}
/* localdecomp:end func_0038AD28 */

/* localdecomp:start func_0038AFA0 */
typedef struct { s32 f0; u32 base_color; unsigned long base_blend; s32 first_height; u32 first_color; unsigned long first_blend; s32 second_height; u32 second_color; unsigned long second_blend; } BandedOverlay;
__asm__(".extern D_001D58B8_0038AFA0, 4");
extern BandedOverlay *banded_overlay_record_0038AFA0;
extern void packet_set_gs_register(s32, unsigned long);
extern void fx_screen_rect(s32, s32, s32, s32, unsigned long);
typedef struct { u8 p0[0x150]; s16 f150, f152; } OverlayScreenSize;
extern OverlayScreenSize screen_state_0038AFA0;
/* Draws the full-screen overlay described by the record at `banded_overlay_record`: a base fill, then two
   kinds of horizontal band alternating down the screen, each with its own height, color and
   blend mode. A color with zero alpha is skipped. */
void draw_banded_overlay(void) {
    s32 band_y = 0;
    s32 screen_height = screen_state_0038AFA0.f152;
    s32 band_bottom;
    if (banded_overlay_record_0038AFA0->base_blend) {
        packet_set_gs_register(0x42, banded_overlay_record_0038AFA0->base_blend & 0xFF000000FFUL);
    }
    if (banded_overlay_record_0038AFA0->base_color & 0xFF000000) {
        fx_screen_rect(0, screen_height, 0, screen_state_0038AFA0.f150, banded_overlay_record_0038AFA0->base_color);
    }
    if (screen_height > 0) {
        do {
            if (banded_overlay_record_0038AFA0->first_blend) {
                packet_set_gs_register(0x42, banded_overlay_record_0038AFA0->first_blend & 0xFF000000FFUL);
            }
            if (banded_overlay_record_0038AFA0->first_color & 0xFF000000) {
                band_bottom = (band_y + banded_overlay_record_0038AFA0->first_height >= screen_height - 1) ? screen_height - 1 : band_y + banded_overlay_record_0038AFA0->first_height;
                fx_screen_rect(band_y, band_bottom, 0, screen_state_0038AFA0.f150, banded_overlay_record_0038AFA0->first_color);
            }
            band_y += banded_overlay_record_0038AFA0->first_height;
            if (banded_overlay_record_0038AFA0->second_blend) {
                packet_set_gs_register(0x42, banded_overlay_record_0038AFA0->second_blend & 0xFF000000FFUL);
            }
            if (banded_overlay_record_0038AFA0->second_color & 0xFF000000) {
                band_bottom = (band_y + banded_overlay_record_0038AFA0->second_height >= screen_height - 1) ? screen_height - 1 : band_y + banded_overlay_record_0038AFA0->second_height;
                fx_screen_rect(band_y, band_bottom, 0, screen_state_0038AFA0.f150, banded_overlay_record_0038AFA0->second_color);
            }
            band_y += banded_overlay_record_0038AFA0->second_height;
        } while (band_y < screen_height);
    }
}
/* localdecomp:end func_0038AFA0 */

/* localdecomp:start func_0038B120 */
extern void packet_set_gs_register(s32, unsigned long);
extern void fx_screen_rect(s32, s32, s32, s32, unsigned long);
extern s32 gs_buffer_addresses[];
extern s16 screen_state[];
typedef struct { s32 f0; u32 color; unsigned long blend; } ScreenFill;
/* Fills the whole screen with the record's color, using its blend mode if it has one, with depth
   writes off. Does nothing visible when the color's alpha is zero. */
void fill_screen(ScreenFill *fill) {
    if (fill->blend) {
        packet_set_gs_register(0x42, fill->blend & 0xFF000000FFUL);
    }
    if (fill->color & 0xFF000000) {
        packet_set_gs_register(0x4E, ((gs_buffer_addresses[2] >> 13) | 0x1000000) | 0x100000000UL);
        fx_screen_rect(0, screen_state[0xA9], 0, screen_state[0xA8], fill->color);
        packet_set_gs_register(0x4E, 0x1000000 | (gs_buffer_addresses[2] >> 13));
    }
    if (fill->blend) {
        packet_set_gs_register(0x42, 0x8000000044UL);
    }
}
/* localdecomp:end func_0038B120 */

/* localdecomp:start func_0038B200 */
extern u32 *packet_write_ptr_0038B200;
extern u8 screen_cover_packet[];
/* Covers the screen with the color (r, g, b, a) by setting it and then sending the prepared
   packet at `screen_cover_packet`, with depth writes off. */
void fill_screen_rgba(s32 r, s32 g, s32 b, s32 a) {
    packet_set_gs_register(0x4E, ((gs_buffer_addresses[2] >> 13) | 0x31000000) | (0x8000UL << 17));
    packet_set_gs_register(1, (long)r | ((long)g << 8) | ((long)b << 16) | ((long)a << 24));
    packet_write_ptr_0038B200[0] = 0x30000014;
    packet_write_ptr_0038B200[1] = (u32)screen_cover_packet;
    packet_write_ptr_0038B200[2] = 0;
    packet_write_ptr_0038B200[3] = 0x50000014;
    packet_write_ptr_0038B200 += 4;
    packet_set_gs_register(0x4E, 0x31000000 | (gs_buffer_addresses[2] >> 13));
}
/* localdecomp:end func_0038B200 */

/* localdecomp:start func_0038B310 */
extern s32 screen_offset_x_0038B310;
extern s32 screen_offset_y_0038B310;
extern u8 rect_giftag_prim[];
extern u8 rect_giftag_vertices[];
/* Draws a flat, untextured rectangle from (x0, y0) to (x1, y1) in screen pixels. Note that the y
   pair comes first in the arguments. */
void fx_screen_rect(s32 y0, s32 y1, s32 x0, s32 x1, unsigned long color) {
    u8 *dma_tag;
    u8 *prim_tag;
    u8 *vertices;
    u8 *vertex_tag_slot;
    u8 *vertex_tag;
    u8 *prim_data;
    *(s32 *)(packet_write_ptr + 0) = 0x10000005;
    *(s32 *)(packet_write_ptr + 4) = 0;
    *(s32 *)(packet_write_ptr + 8) = 0;
    *(s32 *)(packet_write_ptr + 0xC) = 0x50000005;
    dma_tag = (u8 *)packet_write_ptr;
    packet_write_ptr = (s32)dma_tag + 0x10;
    *(u128_t *)(dma_tag + 0x10) = *(u128_t *)rect_giftag_prim;
    *(s16 *)packet_write_ptr = -0x7FFF;
    prim_tag = (u8 *)packet_write_ptr;
    prim_data = prim_tag + 0x10;
    packet_write_ptr = (s32)prim_data;
    *(long *)(prim_tag + 0x10) = 0x144;
    *(unsigned long *)(prim_data + 8) = color;
    vertex_tag_slot = (u8 *)packet_write_ptr;
    packet_write_ptr = (s32)vertex_tag_slot + 0x10;
    *(u128_t *)(vertex_tag_slot + 0x10) = *(u128_t *)rect_giftag_vertices;
    *(s16 *)packet_write_ptr = -0x7FFC;
    vertex_tag = (u8 *)packet_write_ptr;
    vertices = vertex_tag + 0x10;
    packet_write_ptr = (s32)vertices;
    *(long *)(vertex_tag + 0x10) = ((x0 << 4) + screen_offset_x_0038B310 - 8) | ((long)((y0 << 4) + screen_offset_y_0038B310 - 8) << 16) | 0xFFFFF000000000UL;
    *(long *)(vertices + 8) = ((x1 << 4) + screen_offset_x_0038B310 - 8) | ((long)((y0 << 4) + screen_offset_y_0038B310 - 8) << 16) | 0xFFFFF000000000UL;
    *(long *)(vertices + 0x10) = ((x0 << 4) + screen_offset_x_0038B310 - 8) | ((long)((y1 << 4) + screen_offset_y_0038B310 - 8) << 16) | 0xFFFFF000000000UL;
    *(long *)(vertices + 0x18) = ((x1 << 4) + screen_offset_x_0038B310 - 8) | ((long)((y1 << 4) + screen_offset_y_0038B310 - 8) << 16) | 0xFFFFF000000000UL;
    packet_write_ptr = packet_write_ptr + 0x20;
}
/* localdecomp:end func_0038B310 */
