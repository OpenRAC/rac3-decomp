#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/hud_sprites_draw.h"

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
typedef struct { u8 p0[0x10]; u8 pos[0x10]; u8 b20; } LensFlareSource;
typedef struct {
    LensFlareSource *obj; s32 state; f32 f8; s32 pC;
    s16 h10[16]; s16 h30[16]; s32 c50[16]; f32 f90[16]; f32 fD0[16];
} LensFlare;
extern LensFlare lens_flare;
extern s32 screen_center_x, screen_center_y, screen_offset_x_00385400, screen_offset_y_00385400;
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

LINKER_REMNANT("asm/boot_elf/remnants", func_00386100);

typedef struct { u8 p0[0x20]; u8 b20; } HudSpriteOwner;
typedef struct { u8 p0[0x10]; f32 f10; u8 p14[0xC]; HudSpriteOwner *f20; u8 b24; u8 b25; u8 p26[0xA]; f32 f30, f34; u8 p38[8]; } QueuedHudSprite;
typedef struct { QueuedHudSprite e[14]; s32 n; } HudSpriteQueue;
extern HudSpriteQueue D_00224BC0_00386108;
extern s32 hero_state[];
extern s32 split_screen_mode;
extern s32 screen_width, screen_height, screen_offset_x_00386108, screen_offset_y_00386108;
extern void lock_reticle(void);
extern void world_to_screen(f32 *, void *);
extern void reticle_marker_draw(void *, f32, f32);
/* localdecomp:start func_00386108 */
/* Draws the reticle, then the queued HUD sprites that belong to view a and whose owner object is
   still alive; each is placed either at a projected world position or at a fraction of the
   screen size. Hero state 0x74 discards the queue instead. The queue is emptied afterwards
   unless `split_screen_mode` is set. */
void reticle_markers_draw(s32 view) {
    f32 screen_pos[2];
    s32 i;
    QueuedHudSprite *sprite;
    if (hero_state[0] == 0x74) {
        D_00224BC0_00386108.n = 0;
        return;
    }
    lock_reticle();
    if (D_00224BC0_00386108.n == 0) return;
    for (i = 0; i < D_00224BC0_00386108.n; i++) {
        sprite = &D_00224BC0_00386108.e[i];
        if (sprite->b25 != view || sprite->f20 == 0 || sprite->f20->b20 == 0xFE || sprite->f20->b20 == 0xFD) continue;
        if (sprite->b24 != 0) {
            world_to_screen(screen_pos, sprite);
            screen_pos[0] = (screen_pos[0] - (f32)screen_offset_x_00386108) * 0.0625f;
            screen_pos[1] = (screen_pos[1] - (f32)screen_offset_y_00386108) * 0.0625f;
        } else {
            screen_pos[0] = (f32)screen_width * sprite->f30;
            screen_pos[1] = (f32)screen_height * sprite->f34;
        }
        if (split_screen_mode != 0) sprite->f10 *= 0.75f;
        reticle_marker_draw(sprite, screen_pos[0], screen_pos[1]);
    }
    if (split_screen_mode == 0) D_00224BC0_00386108.n = 0;
}
/* localdecomp:end func_00386108 */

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
extern s32 find_camera_environment_region_003862D0(void *, f32 *, s32 *);
/* localdecomp:start func_003862D0 */
extern EnvFogVolume env_fog_volumes_003862D0[];
extern s32 find_camera_environment_region_003862D0_003862D0(void *, f32 *, s32 *);
/* Retail stores these through `lui $at`: the assembler's expansion of a store to a global it
   does not know to be small (SN's single-pass Ps2EeAs had not seen their sizes yet). Each is
   declared sized (gcc leaves the store to the assembler as one macro) with an `.extern X, 16` hint before its first use (docs/wiki/Matching-Patterns.md). */
extern u8 fog_color_r_003862D0, fog_color_g, fog_color_b;
extern f32 fog_near_distance_003862D0, fog_far_distance, fog_near_intensity, fog_far_intensity;
__asm__(".extern D_001D9C44_003862D0, 16");
__asm__(".extern D_001D9C45, 16");
__asm__(".extern D_001D9C46, 16");
__asm__(".extern D_001D9C48_003862D0, 16");
__asm__(".extern D_001D9C4C, 16");
__asm__(".extern D_001D9C50, 16");
__asm__(".extern D_001D9C54, 16");

/* Sets the fog color, distances and intensities for position pos: if it lies in an environment
   volume that has fog, blends that volume's two fog settings by how far through it pos is.
   Otherwise the current values are kept. */
void fog_update_from_volume(void *pos) {
    f32 blend;
    s32 idx;
    EnvFogVolume *volume;
    u32 weight1, weight0;
    s32 c0, c1;
    f32 inv_blend;
    u32 a, b;
    u32 r1, r0, g1, g0, b1, b0;
    f32 p6C, p5C, p74, p64, p70, p60, p78, p68;

    if (find_camera_environment_region_003862D0_003862D0(pos, &blend, &idx) == 0) {
        return;
    }
    volume = &env_fog_volumes_003862D0[idx];
    if (!(volume->f50 & 2)) {
        return;
    }
    weight1 = (s32)(blend * 255.0f);
    weight0 = 255 - weight1;
    inv_blend = 1.0f - blend;
    c1 = volume->c1;
    c0 = volume->c0;
    r1 = (c1 & 0xFF) * weight1;
    g1 = ((c1 >> 8) & 0xFF) * weight1;
    b1 = (c1 >> 16) & 0xFF;
    r0 = (c0 & 0xFF) * weight0;
    g0 = ((c0 >> 8) & 0xFF) * weight0;
    b0 = (c0 >> 16) & 0xFF;
    p6C = volume->f6C * blend;
    p5C = volume->f5C * inv_blend;
    p74 = volume->f74 * blend;
    p64 = volume->f64 * inv_blend;
    p70 = volume->f70 * blend;
    p60 = volume->f60 * inv_blend;
    p78 = volume->f78 * blend;
    p68 = volume->f68 * inv_blend;
    a = (s32)(r1 + r0) >> 8;
    b = (s32)(g1 + g0) >> 8;
    fog_color_b = (s32)(b1 * weight1 + b0 * weight0) >> 8;
    fog_color_r_003862D0 = a;
    fog_color_g = b;
    fog_near_distance_003862D0 = (p6C + p5C) * 1024.0f;
    fog_far_distance = (p74 + p64) * 1024.0f;
    fog_near_intensity = 255.0f - (p70 + p60) * 255.0f;
    fog_far_intensity = 255.0f - (p78 + p68) * 255.0f;
}
/* localdecomp:end func_003862D0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00386448);

typedef struct { u8 p0[0x140]; f32 f140, f144, f148; } S_222340_381DD0;
typedef struct { u8 p0[0x1A0]; f32 f1A0, f1A4; u8 p1A8[0x220 - 0x1A8]; f32 f220; } S_225980_381DD0;
extern S_222340_381DD0 view_matrices;
extern S_225980_381DD0 render_view_state;
extern void mat4_identity();
extern void mat4_multiply();
extern void vec_scale(f32 *, void *, f32);
extern void vec4_transform();
/* localdecomp:start func_00386488 */
typedef struct {
    float unk0;
    float unk4;
    float unk8;
} ScreenPoint;
typedef struct {
    char pad_0[0x30];
    float v30;
    float v34;
    float v38;
    char pad_3C[4];
    float v40;
    char pad_44[0x3C];
    char blk80[0x0C];
    float v8C;
    float v90;
    float v94;
    float v98;
    float v9C;
} WorldToScreenLocals;


/* Projects a world position to the screen: writes x and y in 1/16 pixel units and the depth
   divided by 1024 into the three floats at the first argument. */
void world_to_screen(f32 *screen_out_f, void *world_pos)
{
    ScreenPoint *screen_out = (ScreenPoint *)screen_out_f;
    WorldToScreenLocals L;
    float scale;
    float y;
    float x;
    mat4_identity(&L);
    L.v30 = -view_matrices.f140 * 1024.0f;
    L.v34 = -view_matrices.f144 * 1024.0f;
    L.v38 = -view_matrices.f148 * 1024.0f;
    mat4_multiply(&L.v40, (char *)&view_matrices + 0x40, &L);
    vec_scale((f32 *)&L.blk80, world_pos, 1024.0f);
    L.v8C = 1.0f;
    vec4_transform(&L.v90, &L.blk80, &L.v40);
    scale = render_view_state.f220 / L.v9C;
    x = L.v90 * scale + render_view_state.f1A0;
    y = L.v94 * scale + render_view_state.f1A4;
    screen_out->unk8 = L.v98 * 0.0009765625f;
    L.v90 = x;
    L.v94 = y;
    screen_out->unk0 = x * 16.0f;
    screen_out->unk4 = y * 16.0f;
}
/* localdecomp:end func_00386488 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003865C8);
