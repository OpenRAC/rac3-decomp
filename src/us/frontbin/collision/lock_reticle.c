#include "common.h"
#include "names/us/frontbin.h"

/* NTSC-U frontbin counterpart of func_003856B8 (PAL) and func_U_00385A70 (boot_elf). */
typedef struct { u8 pad0[0x50]; void *f50; u8 pad54[0x460 - 0x54]; } CameraViewSlot;
extern CameraViewSlot camera_views_us[];
extern void vec_set_length(s32, s32, f32);
extern void angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern void colour_lerp(s32, s32, f32);
extern f32 approach_float(f32 *, f32, f32);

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
extern ReticleHeroView hero_us;
extern f32 reticle_size_scale_us, reticle_size_max_us, reticle_size_min_us, reticle_fade_speed_us, reticle_outer_ring_angle_us, reticle_spin_speed_us, reticle_gauge_ref_health_us, reticle_gauge_arc_scale_us;
extern s32 reticle_ring_colours_us, reticle_ring_faded_colours_us;
extern f32 reticle_ring_start_scales_us;
extern s32 reticle_gauge_texture_us, reticle_gauge_outer_colour_0_us, reticle_gauge_outer_colour_1_us, reticle_gauge_outer_colour_2_us, reticle_gauge_outer_colour_3_us, reticle_gauge_inner_scale_us, reticle_gauge_outer_scale_us, reticle_gauge_back_colour_us, reticle_gauge_fill_colour_us;
extern s32 D_001D4BD0_003813E0, D_001D4BD4_003813E0;
extern TargetHealth *moby_damage_record(u8 *);
extern void world_to_screen(f32 *, void *);
extern f32 vec_distance(void *, void *);
extern f32 fast_atan2(f32, f32);
extern void hud_sprite(f32, f32, f32, f32, f32, s32, s32, long, s32, s32, s32, s32, f32, f32);
extern void hud_arc(s32, s32, s32, s32, s32 *, s32 *, s32, s32, f32, f32);
extern long fx_tex0(s32);
/* localdecomp:start func_U_003813E0 */
__asm__(".extern D_U_001D57C8, 4");
__asm__(".extern D_U_001D57CC, 4");
__asm__(".extern D_U_001D57D0, 4");
__asm__(".extern D_U_001D57D4, 4");
__asm__(".extern D_U_001D57D8, 4");
__asm__(".extern D_U_001D57E8, 4");
__asm__(".extern D_U_001D57F8, 4");
__asm__(".extern D_U_001D5804, 4");
__asm__(".extern D_U_001D5808, 4");
__asm__(".extern D_U_001D580C, 4");
__asm__(".extern D_U_001D5810, 4");
__asm__(".extern D_U_001D5814, 4");
__asm__(".extern D_U_001D5818, 4");
__asm__(".extern D_U_001D581C, 4");
__asm__(".extern D_U_001D5820, 4");
__asm__(".extern D_U_001D5824, 4");
__asm__(".extern D_U_001D5828, 4");
__asm__(".extern D_U_001D582C, 4");
__asm__(".extern D_U_001D5830, 4");
__asm__(".extern D_U_001D5834, 4");
void lock_reticle_us(void) {
    f32 scr[4];
    f32 pos[2];
    V4_3813E0 v;
    s32 rgb4[4];
    s32 clr2[4];
    u8 *obj;
    TargetHealth *info;
    f32 total, part, zoom, size;
    s32 i;
    if (hero_us.f1430 == 0 && hero_us.f1464 == 0.0f) return;
    if (hero_us.f1430 != (s32)hero_us.f1460) {
        approach_float(&hero_us.f1464, 0.0f, reticle_fade_speed_us * 0.0166666675f);
        if (hero_us.f1464 <= 0.0f) hero_us.f1460 = (u8 *)hero_us.f1430;
    } else if (hero_us.f1430 != 0 && hero_us.f1464 < 1.0f) {
        approach_float(&hero_us.f1464, 1.0f, reticle_fade_speed_us * 0.0166666675f);
        hero_us.f1468 = ((f32 (*)(f32, f32))angle_add)(hero_us.f1468, reticle_spin_speed_us * 0.017453292f * 0.0166666675f);
    }
    hero_us.f1468 = ((f32 (*)(f32, f32))angle_add)(hero_us.f1468, reticle_spin_speed_us * 0.017453292f * 0.0166666675f);
    obj = hero_us.f1460;
    if (obj == 0) return;
    if (hero_us.f1464 == 0.0f) return;
    part = 0.0f;
    info = moby_damage_record(obj);
    total = part;
    if (info != 0) {
        Q_3813E0 qa, qb;
        vec_set_length((s32)&v, (s32)(obj + 0xE0), info->f10);
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(v));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(V4_3813E0 *)(obj + 0x10)));
        __asm__("vadd.xyz %0, %0, %1" : "+j"(qa) : "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(v) : "j"(qa));
        total = (f32)info->h4;
        part = info->f0;
    } else {
        v = *(V4_3813E0 *)(obj + 0x10);
    }
    zoom = 0.75f;
    world_to_screen(scr, &v);
    pos[0] = (scr[0] - (f32)D_001D4BD0_003813E0) * 0.0625f;
    pos[1] = (scr[1] - (f32)D_001D4BD4_003813E0) * 0.0625f;
    if (info != 0) zoom = info->f10;
    if (zoom > 2.0f) zoom = 2.0f;
    size = fast_atan2(vec_distance(camera_views_us, obj + 0x10), zoom) * reticle_size_scale_us;
    if (size > reticle_size_max_us) size = reticle_size_max_us;
    else if (size < reticle_size_min_us) size = reticle_size_min_us;
    for (i = 0; i < 3; i++) {
        f32 ang, sc;
        long tex;
        s32 rgba;
        switch (i) {
        case 0: ang = hero_us.f1468; break;
        case 1: ang = -hero_us.f1468; break;
        case 2: default: ang = reticle_outer_ring_angle_us * 0.017453292f; break;
        }
        tex = fx_tex0(i + 0x33);
        rgba = ((s32 (*)(s32, s32, f32))colour_lerp)((&reticle_ring_faded_colours_us)[i], (&reticle_ring_colours_us)[i], hero_us.f1464);
        sc = (((&reticle_ring_start_scales_us)[i] - 1.0f) * (1.0f - hero_us.f1464) + 1.0f) * size;
        hud_sprite(pos[0], pos[1], sc, sc, ang, 0x40, 0x40, tex, 0xFFFFF3, rgba, 0, 0, 0.0f, 0.0f);
        hud_sprite(pos[0], pos[1], sc, sc, ((f32 (*)(f32, f32))angle_add)(ang, 1.5707964f), 0x40, 0x40, tex, 0xFFFFF3, rgba, 0, 0, 0.0f, 0.0f);
        hud_sprite(pos[0], pos[1], sc, sc, ((f32 (*)(f32, f32))angle_add)(ang, 3.1415927f), 0x40, 0x40, tex, 0xFFFFF3, rgba, 0, 0, 0.0f, 0.0f);
        hud_sprite(pos[0], pos[1], sc, sc, angle_sub(ang, 1.5707964f), 0x40, 0x40, tex, 0xFFFFF3, rgba, 0, 0, 0.0f, 0.0f);
    }
    if (total != 0.0f) {
        long x, y;
        f32 half;
        f32 half2;
        s32 rgba;
        clr2[0] = reticle_gauge_outer_colour_0_us;
        clr2[1] = reticle_gauge_outer_colour_1_us;
        clr2[2] = reticle_gauge_outer_colour_2_us;
        clr2[3] = reticle_gauge_outer_colour_3_us;
        rgba = ((s32 (*)(s32, s32, f32))colour_lerp)(reticle_gauge_back_colour_us & 0xFFFFFF, reticle_gauge_back_colour_us, hero_us.f1464);
        rgb4[3] = rgba;
        rgb4[2] = rgba;
        rgb4[1] = rgba;
        rgb4[0] = rgba;
        x = (s32)scr[0];
        y = (s32)scr[1];
        half = reticle_gauge_arc_scale_us * fast_atan2(reticle_gauge_ref_health_us, total);
        hud_arc(x, y, (s32)(size * (f32)reticle_gauge_inner_scale_us), (s32)(size * (f32)reticle_gauge_outer_scale_us), rgb4, clr2, reticle_gauge_texture_us, 0x10, half, -half);
        rgba = ((s32 (*)(s32, s32, f32))colour_lerp)(reticle_gauge_fill_colour_us & 0xFFFFFF, reticle_gauge_fill_colour_us, hero_us.f1464);
        rgb4[3] = rgba;
        rgb4[2] = rgba;
        rgb4[1] = rgba;
        rgb4[0] = rgba;
        half2 = half - (half + half) * (part / total);
        hud_arc(x, y, (s32)(size * (f32)reticle_gauge_inner_scale_us), (s32)(size * (f32)reticle_gauge_outer_scale_us), rgb4, clr2, reticle_gauge_texture_us, 0x10, half, half2);
    }
}
/* localdecomp:end func_U_003813E0 */
