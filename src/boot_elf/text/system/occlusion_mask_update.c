#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/occlusion_mask_update.h"
#include "vu0.h"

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
extern f32 screen_fade_black;
typedef struct { u8 pad[0xC8]; f32 fC8; f32 fCC; u8 fD0[0x460 - 0xD0]; } S_3807F0;
extern f32 approach_float(f32 *, f32, f32);
extern s32 timer_tick(void *);
extern f32 screen_fade_white;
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
extern s32 camera_select(s32);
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
extern long fx_tex0(s32);
extern void fx_screen_rect_textured(s32, s32, s32, s32, s32, s32, s32, s32, long, long);
typedef struct {
    u8 p0[0x10]; f32 f10; s32 f14; s32 f18; f32 f1C; u8 p20[6]; s16 h26; f32 f28; s32 f2C;
    u8 p30[8]; f32 f38; f32 f3C;
} S_3810C0;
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
typedef struct { f32 f0; s16 h4; u8 p6[0xA]; f32 f10; } P_3813E0;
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
/* localdecomp:start func_00386B10 */
extern void (*camera_view_callbacks_00382B20[1])(s32);
void occlusion_cell_lookup_pair(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, f32 fparg0);
typedef struct { u8 pad[0x140]; f32 x, y, z; } OcclusionCameraView;
typedef struct { f32 x, y, z, w; u8 d[1][0x80]; } OcclusionDirectionTable;
extern OcclusionCameraView view_matrices_xr00386B10;
extern OcclusionDirectionTable *occlusion_octant_table_xr00386B10, *occlusion_direction_table_xr00386B10, *occlusion_direction_table_alt_xr00386B10;
extern s32 visibility_fallback_mode;
extern s32 occlusion_mask_update();
extern void fill_words(void *, s32, s32);
extern s32 occlusion_mask_update(void);
void func_00389D60(void (*callback)(s32), s32 argument);
void func_00389F18(void (*callback)(s32), s32 argument);
extern void (*draw_callbacks_late_00389FE0)(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void (*draw_callbacks_late[])(int);

/* Fills the visibility mask at `occlusion_mask` for the camera position, using the grid cell (4 units
   per side) that holds it. Without one, it ORs together the neighboring cells, or falls back as
   `visibility_fallback_mode` says: last cell found, everything visible, or a table picked by the camera's
   direction from a center point. The last bit is always set. */
s32 occlusion_mask_update(void) {
    f32 center[4];
    f32 rel[4];
    s32 x = view_matrices_xr00386B10.x * 0.25f;
    s32 y = view_matrices_xr00386B10.y * 0.25f;
    s32 z = view_matrices_xr00386B10.z * 0.25f;
    u8 *mask = (u8 *)occlusion_cell_lookup(x, y, z);
    if (mask != 0) {
        occlusion_cell_missing = 0;
        copy_qwords(occlusion_mask, mask, 0x80);
        occlusion_last_masks[current_view_index] = mask;
    } else {
        occlusion_cell_missing = 1;
        if (visibility_fallback_mode == 0) {
            s32 a = ((s32 (*)(s32, s32, s32, s32, s32, s32, f32))occlusion_cell_lookup_pair)(x - 1, y, z, x + 1, y, z, view_matrices_xr00386B10.x * 0.25f - x);
            s32 b = ((s32 (*)(s32, s32, s32, s32, s32, s32, f32))occlusion_cell_lookup_pair)(x, y - 1, z, x, y + 1, z, view_matrices_xr00386B10.y * 0.25f - y);
            s32 c = ((s32 (*)(s32, s32, s32, s32, s32, s32, f32))occlusion_cell_lookup_pair)(x, y, z - 1, x, y, z + 1, view_matrices_xr00386B10.z * 0.25f - z);
            if (a != 0 || b != 0 || c != 0) {
                zero_qwords(occlusion_mask_merged, 0x80);
                if (a != 0) or_qwords(occlusion_mask_merged, occlusion_mask_merged, a, 0x80);
                if (b != 0) or_qwords(occlusion_mask_merged, occlusion_mask_merged, b, 0x80);
                if (c != 0) or_qwords(occlusion_mask_merged, occlusion_mask_merged, c, 0x80);
                mask = occlusion_mask_merged;
                occlusion_last_masks[current_view_index] = mask;
                copy_qwords(occlusion_mask, mask, 0x80);
            }
        }
        if (mask == 0) {
            switch (visibility_fallback_mode) {
            /* One mask per octant around the table's center. */
            case 2:
                if (occlusion_octant_table_xr00386B10 != 0) {
                    OcclusionDirectionTable *table = occlusion_octant_table_xr00386B10;
                    s32 a = view_matrices_xr00386B10.x - table->x > 0.0f;
                    s32 b = view_matrices_xr00386B10.y - table->y > 0.0f;
                    s32 c = view_matrices_xr00386B10.z - table->z > 0.0f;
                    copy_qwords(occlusion_mask, table->d[c + b * 2 + a * 4], 0x80);
                    break;
                }
                goto case0;
            /* One mask per direction from the center: 64 azimuth steps of 64 elevation steps. */
            case 3:
                if (occlusion_direction_table_xr00386B10 != 0) {
                    s32 idx = 0;
                    center[0] = occlusion_direction_table_xr00386B10->x;
                    center[1] = occlusion_direction_table_xr00386B10->y;
                    center[2] = occlusion_direction_table_xr00386B10->z;
                    center[3] = 0.0f;
                    rel[0] = view_matrices_xr00386B10.x - center[0];
                    rel[1] = view_matrices_xr00386B10.y - center[1];
                    rel[2] = view_matrices_xr00386B10.z - center[2];
                    rel[3] = 0.0f;
                    if (rel[0] > 0.0f && rel[1] > 0.0f) {
                        idx = (s32)(fast_atan2(rel[0], rel[1]) * 32.0f / 3.1415927f) << 6;
                        rel[0] = vec_distance_xy(&view_matrices_xr00386B10.x, center);
                    } else if (rel[0] <= 0.0f && rel[1] > 0.0f) {
                        idx = 0x400;
                        if (rel[0] == 0.0f) rel[0] = rel[1];
                        else {
                            idx = ((s32)(fast_atan2(rel[1], 0.0f - rel[0]) * 32.0f / 3.1415927f) << 6) + 0x400;
                            rel[0] = vec_distance_xy(camera_eye_position, center);
                        }
                    } else if (rel[0] < 0.0f && rel[1] < 0.0f) {
                        idx = (s32)(fast_atan2(0.0f - rel[0], 0.0f - rel[1]) * 32.0f / 3.1415927f) << 6;
                        rel[0] = 0.0f - vec_distance_xy(camera_eye_position, center);
                    } else if (rel[0] >= 0.0f && rel[1] < 0.0f) {
                        idx = 0x400;
                        if (rel[0] == 0.0f) rel[0] = rel[1];
                        else {
                            idx = ((s32)(fast_atan2(0.0f - rel[1], rel[0]) * 32.0f / 3.1415927f) << 6) + 0x400;
                            rel[0] = 0.0f - vec_distance_xy(camera_eye_position, center);
                        }
                    }
                    if (rel[2] > 0.0f && rel[0] > 0.0f) {
                        idx += (s32)(fast_atan2(rel[2], rel[0]) * 32.0f / 3.1415927f);
                    } else if (rel[2] <= 0.0f && rel[0] > 0.0f) {
                        idx += 0x10;
                        if (rel[2] != 0.0f) idx += (s32)(fast_atan2(rel[0], 0.0f - rel[2]) * 32.0f / 3.1415927f);
                    } else if (rel[2] < 0.0f && rel[0] <= 0.0f) {
                        idx += 0x20;
                        if (rel[0] != 0.0f) idx += (s32)(fast_atan2(0.0f - rel[2], 0.0f - rel[0]) * 32.0f / 3.1415927f);
                    } else if (rel[2] >= 0.0f && rel[0] < 0.0f) {
                        idx += 0x30;
                        if (rel[2] != 0.0f) idx += (s32)(fast_atan2(0.0f - rel[0], rel[2]) * 32.0f / 3.1415927f);
                    }
                    copy_qwords(occlusion_mask, occlusion_direction_table_xr00386B10->d[idx], 0x80);
                    break;
                }
            case0:
            case 0:
                if (occlusion_last_masks[current_view_index] != 0) {
                    copy_qwords(occlusion_mask, occlusion_last_masks[current_view_index], 0x80);
                    break;
                }
            case 1:
                fill_words(occlusion_mask, -1, 0x80);
                break;
            case 4:
                if (occlusion_direction_table_alt_xr00386B10 != 0) {
                    s32 idx = 0;
                    center[0] = occlusion_direction_table_alt_xr00386B10->x;
                    center[1] = occlusion_direction_table_alt_xr00386B10->y;
                    center[2] = occlusion_direction_table_alt_xr00386B10->z;
                    center[3] = 0.0f;
                    rel[0] = view_matrices_xr00386B10.x - center[0];
                    rel[1] = view_matrices_xr00386B10.y - center[1];
                    rel[2] = view_matrices_xr00386B10.z - center[2];
                    rel[3] = 0.0f;
                    if (rel[0] > 0.0f && rel[1] > 0.0f) {
                        idx = (s32)(fast_atan2(rel[0], rel[1]) * 32.0f / 3.1415927f) << 6;
                        rel[0] = vec_distance_xy(&view_matrices_xr00386B10.x, center);
                    } else if (rel[0] <= 0.0f && rel[1] > 0.0f) {
                        idx = 0x400;
                        if (rel[0] == 0.0f) rel[0] = rel[1];
                        else {
                            idx = ((s32)(fast_atan2(rel[1], 0.0f - rel[0]) * 32.0f / 3.1415927f) << 6) + 0x400;
                            rel[0] = vec_distance_xy(camera_eye_position, center);
                        }
                    } else if (rel[0] < 0.0f && rel[1] < 0.0f) {
                        idx = (s32)(fast_atan2(0.0f - rel[0], 0.0f - rel[1]) * 32.0f / 3.1415927f) << 6;
                        rel[0] = 0.0f - vec_distance_xy(camera_eye_position, center);
                    } else if (rel[0] >= 0.0f && rel[1] < 0.0f) {
                        idx = 0x400;
                        if (rel[0] == 0.0f) rel[0] = rel[1];
                        else {
                            idx = ((s32)(fast_atan2(0.0f - rel[1], rel[0]) * 32.0f / 3.1415927f) << 6) + 0x400;
                            rel[0] = 0.0f - vec_distance_xy(camera_eye_position, center);
                        }
                    }
                    if (rel[2] > 0.0f && rel[0] > 0.0f) {
                        idx += (s32)(fast_atan2(rel[2], rel[0]) * 32.0f / 3.1415927f);
                    } else if (rel[2] <= 0.0f && rel[0] > 0.0f) {
                        idx += 0x10;
                        if (rel[2] != 0.0f) idx += (s32)(fast_atan2(rel[0], 0.0f - rel[2]) * 32.0f / 3.1415927f);
                    } else if (rel[2] < 0.0f && rel[0] <= 0.0f) {
                        idx += 0x20;
                        if (rel[0] != 0.0f) idx += (s32)(fast_atan2(0.0f - rel[2], 0.0f - rel[0]) * 32.0f / 3.1415927f);
                    } else if (rel[2] >= 0.0f && rel[0] < 0.0f) {
                        idx += 0x30;
                        if (rel[2] != 0.0f) idx += (s32)(fast_atan2(0.0f - rel[0], rel[2]) * 32.0f / 3.1415927f);
                    }
                    copy_qwords(occlusion_mask, occlusion_direction_table_alt_xr00386B10->d[idx], 0x80);
                } else if (occlusion_last_masks[current_view_index] != 0) {
                    copy_qwords(occlusion_mask, occlusion_last_masks[current_view_index], 0x80);
                } else {
                    fill_words(occlusion_mask, -1, 0x80);
                }
                break;
            }
        }
    }
    {
        u8 *mask_bytes = (u8 *)occlusion_mask;
        mask_bytes[0x7F] |= 0x80;
    }
}
/* localdecomp:end func_00386B10 */

/* localdecomp:start func_003875F8 */
extern s32 occlusion_mask_update();
extern void fill_words();
extern s32 occlusion_update_mode;
extern s32 occlusion_mask[];

/* Updates the visibility mask according to `occlusion_update_mode`: 0 marks everything visible, 2 computes it
   from the camera position, and any other value leaves it alone. */
void occlusion_update(void) {
    if (occlusion_update_mode == 0) {
        fill_words(occlusion_mask, -1, 0x80);
    } else if (occlusion_update_mode == 2) {
        occlusion_mask_update();
    }
}
/* localdecomp:end func_003875F8 */

/* localdecomp:start func_00387648 */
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
/* Derives the screen center and GS offsets from the display width and height, and resets the
   renderer's projection, clip and fog constants to their defaults. */
void screen_params_init(void) {
    screen_width_00387648 = (s16)screen_state.f150;
    screen_height_00387648 = (s16)screen_state.f152;
    screen_center_x_00387648 = screen_width_00387648 >> 1;
    screen_center_y_00387648 = screen_height_00387648 >> 1;
    screen_offset_x_00387648 = (0x800 - screen_center_x_00387648) << 4;
    screen_offset_y_00387648 = (0x800 - screen_center_y_00387648) << 4;
    gs_window_right = (screen_center_x_00387648 + 0x800) << 4;
    gs_window_bottom = (screen_center_y_00387648 + 0x800) << 4;
    render_view_state_00387648.fA0 = 32.0f;
    render_view_state_00387648.fA4 = 1048576.0f;
    render_view_state_00387648.fB0 = 0.62f;
    render_view_state_00387648.f210 = (f32)screen_width_00387648 * 0.5f;
    render_view_state_00387648.f214 = (f32)screen_height_00387648 * 0.5f;
    render_view_state_00387648.f1A0 = 2048.0f;
    render_view_state_00387648.f1A4 = 2048.0f;
    render_view_state_00387648.f218 = render_view_state_00387648.f210 * 4.0f;
    render_view_state_00387648.f21C = render_view_state_00387648.f214 * 4.0f;
    render_view_state_00387648.f22C = 524288.0f;
    render_view_state_00387648.f238 = 255.0f;
    render_view_state_00387648.f244 = screen_width_00387648 - 1;
    render_view_state_00387648.f24C = screen_height_00387648 - 1;
    render_view_state_00387648.f228 = 0.0f;
    render_view_state_00387648.f23C = 0.0f;
    render_view_state_00387648.f240 = 0;
    render_view_state_00387648.f248 = 0;
    render_view_state_00387648.f268 = 0;
}
/* localdecomp:end func_00387648 */
