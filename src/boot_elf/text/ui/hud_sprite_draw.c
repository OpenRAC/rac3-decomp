#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/hud_sprite_draw.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void colour_lerp(s32, s32, f32);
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
extern void camera_select(s32);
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

/* localdecomp:start func_00385778 */
typedef struct {
    u8 p0[0x10]; f32 f10; s32 f14; s32 f18; f32 f1C; u8 p20[6]; s16 h26; f32 f28; s32 f2C;
    u8 p30[8]; f32 f38; f32 f3C;
} HudSprite;
extern void hud_sprite(f32, f32, f32, f32, f32, s32, s32, long, s32, s32, s32, s32, f32, f32);
extern long fx_tex0(s32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
/* Draws one queued HUD sprite record at screen position (x, y). Its mode (+0x2C) selects several
   copies stepped in rotation (0), four mirrored quadrants around the point (1), or one sprite
   anchored at its middle (2). */
void reticle_marker_draw(HudSprite *sprite, f32 x, f32 y) {
    long tex;
    f32 w, h, angle;
    f32 down_step[4], across_step[4];
    s32 i;
    if (sprite == 0) return;
    w = sprite->f38;
    h = sprite->f3C;
    tex = fx_tex0(sprite->f18);
    angle = sprite->f1C;
    switch (sprite->f2C) {
    case 0:
        for (i = 0; i < sprite->h26; i++) {
            hud_sprite(x, y, w * sprite->f10, h * sprite->f10, angle, 0x3F, 0x3F, tex, 0xFFFFF3, sprite->f14, 0, 0, 0.0f, 0.0f);
            angle = ((f32 (*)(f32, f32))angle_add)(angle, sprite->f28);
        }
        break;
    case 1:
        down_step[0] = h * fast_sin(angle) * sprite->f10;
        down_step[1] = h * fast_cos(angle) * sprite->f10;
        across_step[0] = w * fast_cos(angle) * sprite->f10;
        across_step[1] = -w * fast_sin(angle) * sprite->f10;
        hud_sprite(x, y, w * sprite->f10, h * sprite->f10, angle, 0x3F, 0x3F, tex, 0xFFFFF3, sprite->f14, 0, 0, 0.0f, 0.0f);
        hud_sprite(x + across_step[0], y + across_step[1], w * sprite->f10, h * sprite->f10, angle, 0x3F, 0x3F, tex, 0xFFFFF3, sprite->f14, 1, 0, 0.0f, 0.0f);
        hud_sprite(x - down_step[0], y - down_step[1], w * sprite->f10, h * sprite->f10, angle, 0x3F, 0x3F, tex, 0xFFFFF3, sprite->f14, 0, 1, 0.0f, 0.0f);
        hud_sprite(x + across_step[0] - down_step[0], y + across_step[1] - down_step[1], w * sprite->f10, h * sprite->f10, angle, 0x3F, 0x3F, tex, 0xFFFFF3, sprite->f14, 1, 1, 0.0f, 0.0f);
        break;
    case 2:
        hud_sprite(x, y, w * sprite->f10, h * sprite->f10, angle, 0x3F, 0x3F, tex, 0xFFFFF3, sprite->f14, 0, 0, 0.5f, 0.5f);
        break;
    }
}
/* localdecomp:end func_00385778 */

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
extern TargetHealth *moby_damage_record(u8 *);
extern void world_to_screen(f32 *, void *);
extern f32 vec_distance(void *, void *);
extern f32 fast_atan2(f32, f32);
extern void hud_sprite(f32, f32, f32, f32, f32, s32, s32, long, s32, s32, s32, s32, f32, f32);
extern void hud_arc(s32, s32, s32, s32, s32 *, s32 *, s32, s32, f32, f32);
extern long fx_tex0(s32);
/* localdecomp:start func_00385A98 */
__asm__(".extern D_001D57C8, 4");
__asm__(".extern D_001D57CC, 4");
__asm__(".extern D_001D57D0, 4");
__asm__(".extern D_001D57D4, 4");
__asm__(".extern D_001D57D8, 4");
__asm__(".extern D_001D57E8, 4");
__asm__(".extern D_001D57F8, 4");
__asm__(".extern D_001D5804, 4");
__asm__(".extern D_001D5808, 4");
__asm__(".extern D_001D580C, 4");
__asm__(".extern D_001D5810, 4");
__asm__(".extern D_001D5814, 4");
__asm__(".extern D_001D5818, 4");
__asm__(".extern D_001D581C, 4");
__asm__(".extern D_001D5820, 4");
__asm__(".extern D_001D5824, 4");
__asm__(".extern D_001D5828, 4");
__asm__(".extern D_001D582C, 4");
__asm__(".extern D_001D5830, 4");
__asm__(".extern D_001D5834, 4");
/* Draws the targeting reticle on the hero's current target: three spinning, four-part rings that
   fade in and out as the target changes, sized by camera distance. If the target has a health
   record, also draws an arc gauge showing how much of its maximum remains, probably. */
void lock_reticle(void) {
    f32 scr[4];
    f32 pos[2];
    V4_3813E0 v;
    s32 rgb4[4];
    s32 clr2[4];
    u8 *target;
    TargetHealth *target_info;
    f32 max_health, health, radius, size;
    s32 i;
    if (hero.f1430 == 0 && hero.f1464 == 0.0f) return;
    if (hero.f1430 != (s32)hero.f1460) {
        approach_float(&hero.f1464, 0.0f, reticle_fade_speed * 0.020000001f);
        if (hero.f1464 <= 0.0f) hero.f1460 = (u8 *)hero.f1430;
    } else if (hero.f1430 != 0 && hero.f1464 < 1.0f) {
        approach_float(&hero.f1464, 1.0f, reticle_fade_speed * 0.020000001f);
        hero.f1468 = ((f32 (*)(f32, f32))angle_add)(hero.f1468, reticle_spin_speed * 0.017453292f * 0.020000001f);
    }
    hero.f1468 = ((f32 (*)(f32, f32))angle_add)(hero.f1468, reticle_spin_speed * 0.017453292f * 0.020000001f);
    target = hero.f1460;
    if (target == 0) return;
    if (hero.f1464 == 0.0f) return;
    health = 0.0f;
    target_info = moby_damage_record(target);
    max_health = health;
    if (target_info != 0) {
        Q_3813E0 qa, qb;
        vec_set_length((s32)&v, (s32)(target + 0xE0), target_info->f10);
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(v));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(V4_3813E0 *)(target + 0x10)));
        __asm__("vadd.xyz %0, %0, %1" : "+j"(qa) : "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(v) : "j"(qa));
        max_health = (f32)target_info->h4;
        health = target_info->f0;
    } else {
        v = *(V4_3813E0 *)(target + 0x10);
    }
    radius = 0.75f;
    world_to_screen(scr, &v);
    pos[0] = (scr[0] - (f32)screen_offset_x_00385A98) * 0.0625f;
    pos[1] = (scr[1] - (f32)screen_offset_y_00385A98) * 0.0625f;
    if (target_info != 0) radius = target_info->f10;
    if (radius > 2.0f) radius = 2.0f;
    size = fast_atan2(vec_distance(camera_views, target + 0x10), radius) * reticle_size_scale;
    if (size > reticle_size_max) size = reticle_size_max;
    else if (size < reticle_size_min) size = reticle_size_min;
    for (i = 0; i < 3; i++) {
        f32 ring_angle, ring_size;
        long tex;
        s32 rgba;
        switch (i) {
        case 0: ring_angle = hero.f1468; break;
        case 1: ring_angle = -hero.f1468; break;
        case 2: default: ring_angle = reticle_outer_ring_angle * 0.017453292f; break;
        }
        tex = fx_tex0(i + 0x33);
        rgba = ((s32 (*)(s32, s32, f32))colour_lerp)((&reticle_ring_faded_colours)[i], (&reticle_ring_colours)[i], hero.f1464);
        ring_size = (((&reticle_ring_start_scales)[i] - 1.0f) * (1.0f - hero.f1464) + 1.0f) * size;
        hud_sprite(pos[0], pos[1], ring_size, ring_size, ring_angle, 0x40, 0x40, tex, 0xFFFFF3, rgba, 0, 0, 0.0f, 0.0f);
        hud_sprite(pos[0], pos[1], ring_size, ring_size, ((f32 (*)(f32, f32))angle_add)(ring_angle, 1.5707964f), 0x40, 0x40, tex, 0xFFFFF3, rgba, 0, 0, 0.0f, 0.0f);
        hud_sprite(pos[0], pos[1], ring_size, ring_size, ((f32 (*)(f32, f32))angle_add)(ring_angle, 3.1415927f), 0x40, 0x40, tex, 0xFFFFF3, rgba, 0, 0, 0.0f, 0.0f);
        hud_sprite(pos[0], pos[1], ring_size, ring_size, angle_sub(ring_angle, 1.5707964f), 0x40, 0x40, tex, 0xFFFFF3, rgba, 0, 0, 0.0f, 0.0f);
    }
    if (max_health != 0.0f) {
        long x, y;
        f32 arc_half;
        f32 health_end;
        s32 rgba;
        clr2[0] = reticle_gauge_outer_colour_0;
        clr2[1] = reticle_gauge_outer_colour_1;
        clr2[2] = reticle_gauge_outer_colour_2;
        clr2[3] = reticle_gauge_outer_colour_3;
        rgba = ((s32 (*)(s32, s32, f32))colour_lerp)(reticle_gauge_back_colour & 0xFFFFFF, reticle_gauge_back_colour, hero.f1464);
        rgb4[3] = rgba;
        rgb4[2] = rgba;
        rgb4[1] = rgba;
        rgb4[0] = rgba;
        x = (s32)scr[0];
        y = (s32)scr[1];
        arc_half = reticle_gauge_arc_scale * fast_atan2(reticle_gauge_ref_health, max_health);
        hud_arc(x, y, (s32)(size * (f32)reticle_gauge_inner_scale), (s32)(size * (f32)reticle_gauge_outer_scale), rgb4, clr2, reticle_gauge_texture, 0x10, arc_half, -arc_half);
        rgba = ((s32 (*)(s32, s32, f32))colour_lerp)(reticle_gauge_fill_colour & 0xFFFFFF, reticle_gauge_fill_colour, hero.f1464);
        rgb4[3] = rgba;
        rgb4[2] = rgba;
        rgb4[1] = rgba;
        rgb4[0] = rgba;
        health_end = arc_half - (arc_half + arc_half) * (health / max_health);
        hud_arc(x, y, (s32)(size * (f32)reticle_gauge_inner_scale), (s32)(size * (f32)reticle_gauge_outer_scale), rgb4, clr2, reticle_gauge_texture, 0x10, arc_half, health_end);
    }
}
/* localdecomp:end func_00385A98 */
