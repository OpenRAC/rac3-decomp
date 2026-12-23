#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_05.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/arc_burst_update.h"
#include "vu0.h"

/* localdecomp:start func_L05_0036B268 */
typedef int u128_0036B268 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_0036B268;
typedef struct { V_0036B268 v0; u8 pad10[0x20]; } ArcBurstDamageInfo;
typedef struct { s32 w0; s32 w4; s32 w8; } ArcBurstPvars;
typedef struct { u8 pad00[1]; u8 b1; u8 pad02[0x6A]; f32 f6C; u8 pad70[0x80]; } ArcBurstWeaponRow;
typedef struct { u8 pad00[0x25C0]; u8 *w25C0; } ArcBurstHero;

extern ArcBurstHero hero;
extern u8 item_weapon_rows[];
extern ArcBurstWeaponRow weapon_table_daxx[];
extern u8 *coll_query_moby_list[];
extern u128_0036B268 collision_hit_point;
extern u8 arc_burst_arcs_0036B268[];
extern void arc_burst_draw(u8 *);
extern s32 timer_tick(void *);
extern void arc_burst_spawn_effects(u8 *);
extern s32 ball_damage(void *, s32, void *, s32, f32);
extern u8 *moby_damage_record(void *);
extern void gravity_up(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void arc_add(u8 *, u8 *, s32);
extern void func_L01_0034C9F0(void *, s32, s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void damage_queue(void *, void *);
extern f32 rand_angle(void);
extern void dir_from_angles(void *, f32, f32, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void arcs_update();
extern void draw_callback_add(void *, void *);
extern void moby_remove(void *);

/* Update for a short-lived electric burst: each frame it damages the mobys within 10 units and
   sends lightning arcs to those it can hurt and to one random spot. When its timer runs out it
   frees its arcs and removes itself. */
void arc_burst_update(u8 *moby) {
    ArcBurstPvars *pvars;
    V_0036B268 arc_end;
    V_0036B268 height_offset;
    V_0036B268 push;
    ArcBurstDamageInfo damage_info;
    s32 hit_count;
    s32 i;
    u8 **hit_list;
    f32 angle;
    f32 damage;

    pvars = *(ArcBurstPvars **)(moby + 0x68);
    if (timer_tick(pvars) == 0) {
        arc_burst_spawn_effects(moby);
        hit_count = ball_damage(moby + 0x10, 1, moby, 0, 10.0f);
        if (hit_count != 0 && weapon_table_daxx[item_weapon_rows[0x3F]].b1 != 0 && hit_count > 0) {
            hit_list = coll_query_moby_list;
            for (i = hit_count; i != 0; i--, hit_list++) {
                u8 *t = moby_damage_record(*hit_list);
                if (t == 0) {
                    continue;
                }
                if ((*(u16 *)(*hit_list + 0x34) & 0x4000) == 0) {
                    continue;
                }
                if (*hit_list == hero.w25C0) {
                    continue;
                }
                gravity_up(moby + 0x10, &height_offset);
                vec_set_length(&height_offset, &height_offset, *(f32 *)(t + 0x10));
                vec_add_ba(&arc_end, *hit_list + 0x10, &height_offset);
                arc_add(moby, (u8 *)&arc_end, 4);
                if (pvars->w0 == 0x1D) {
                    if (weapon_table_daxx[item_weapon_rows[0x3F]].b1 >= 2) {
                        func_L01_0034C9F0(*hit_list, 0x3F, pvars->w4);
                    }
                }
                vec_sub_ba(&push, *hit_list + 0x10, moby + 0x10);
                vec_set_length(&push, &push, 1.5f);
                vec_set_length(&damage_info, &damage_info, 2.0f);
                {
                    ArcBurstWeaponRow *r = &weapon_table_daxx[item_weapon_rows[0x3F]];
                    damage = r->f6C * 0.001f;
                }
                if (pvars->w8 != 0) {
                    damage_info_fill(&damage_info, moby, 0x110000, damage, &push);
                } else {
                    damage_info_fill(&damage_info, moby, 0x210000, damage, &push);
                }
                damage_info.v0 = push;
                *(s32 *)((u8 *)&damage_info + 0x20) = 1;
                damage_info.v0.w = 5627.925f;
                *((u8 *)&damage_info + 0x18) = 5;
                *((u8 *)&damage_info + 0x19) = 3;
                *(u16 *)((u8 *)&damage_info + 0x1A) = *(u16 *)(*hit_list + 0xAA);
                damage_queue(*hit_list, &damage_info);
            }
        }
        angle = rand_angle();
        dir_from_angles(&arc_end, 7.0f, angle, rand_angle());
        vec_add_ab(&arc_end, &arc_end, moby + 0x10);
        if (coll_line(moby + 0x10, &arc_end, 0, moby, 0) != 0) {
            *(u128_0036B268 *)&arc_end = collision_hit_point;
        }
        arc_add(moby, (u8 *)&arc_end, 4);
        arcs_update(moby);
        draw_callback_add(arc_burst_draw, moby);
    } else {
        s32 j;
        for (j = 15; j >= 0; j--) {
            u8 *e = arc_burst_arcs_0036B268 + j * 0xB0;
            *(s32 *)(e + 0x9C) = 0;
        }
        moby_remove(moby);
    }
}
/* localdecomp:end func_L05_0036B268 */

/* localdecomp:start func_L05_0036B5E0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0036B5E0;
typedef struct { u8 pad0[8]; s32 w8; } S_0036B5E0;

extern u8 *particle_texture_lists_daxx[];
extern void gravity_direction(void *, void *, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern void dir_from_angles(void *, f32, f32, f32);
extern f32 rand_range_signed(f32, f32);
extern s32 rand_int(s32, s32);
extern u8 *particle_spawn_glow(void *, void *, s32, s32, f32, s32, s32, f32, s32, s32, s32);
extern void rand_direction(void *, f32, f32);
extern void vec_set_length(void *, void *, f32);
extern void particle_spawn_ray(void *, void *, s32, f32);

/* Emits the burst's per-frame effects: three rising puffs and a ray. pvars+8 selects the
   alternate color and sprite. */
void arc_burst_spawn_effects(u8 *moby) {
    S_0036B5E0 *pvars;
    V4_0036B5E0 unused_out;
    V4_0036B5E0 vel;
    V4_0036B5E0 pos;
    s32 i;
    s32 colour;
    f32 elevation;
    f32 azimuth;
    f32 size;
    u8 *particle;

    pvars = *(S_0036B5E0 **)(moby + 0x68);
    gravity_direction(moby + 0x10, &unused_out, 1);
    for (i = 2; i >= 0; i--) {
        colour = 0x4F808080;
        elevation = rand_range(-0.9599311f, -1.3962634f);
        azimuth = rand_angle();
        dir_from_angles(&vel, rand_range(0.0f, 0.5f) * 0.020000001f, azimuth, elevation);
        size = rand_range(0.65f, 0.85f) * 210000.0f;
        pos.x = *(f32 *)(moby + 0x10) + rand_range_signed(0.0f, 0.3f);
        pos.y = *(f32 *)(moby + 0x14) + rand_range_signed(0.0f, 0.3f);
        pos.z = *(f32 *)(moby + 0x18) + rand_range_signed(0.0f, 0.3f);
        if (pvars->w8 != 0) {
            colour = 0x4F202080;
        }
        particle = particle_spawn_glow(&pos, &vel, colour, 0x08101010, size, rand_int(17, 29), 1, 0.5f, 1, -1, 1);
        if (particle != 0) {
            if (pvars->w8 != 0) {
                particle[2] = particle_texture_lists_daxx[0x16C / 4][0];
            } else {
                particle[2] = particle_texture_lists_daxx[0x16C / 4][1];
            }
        }
    }
    rand_direction(&vel, 0.0f, 0.025f);
    vec_add_ba(&vel, &vel, moby + 0x10);
    vec_sub_ba(&pos, moby + 0x10, &vel);
    vec_set_length(&pos, &pos, -0.015000001f);
    particle_spawn_ray(&vel, &pos, 0x11, 5.0f);
}
/* localdecomp:end func_L05_0036B5E0 */

/* localdecomp:start func_L05_0036B870 */
extern u8 arc_burst_arcs_0036B870[];
extern s32 D_L05_001E16E0_0036B870;
extern f32 D_L05_001E16E4_0036B870;
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);
extern void arc_draw_0036B870(void *a0, u8 *s);

/* Draw callback for the burst: draws its arcs, flares at the ends of those fully extended, and a
   central flash that grows and fades. */
void arc_burst_draw(u8 *moby) {
    s32 i;
    u8 *arc;

    for (i = 0; i < 16; i++) {
        arc = arc_burst_arcs_0036B870 + i * 0xB0;
        if (*(u8 **)(arc + 0x9C) != moby) {
            continue;
        }
        arc_draw_0036B870(moby, arc);
        if (*(s32 *)(arc + 0xA0) != 0) {
            continue;
        }
        fx_billboard(arc + 0x30, 0x39, 0x3F7F0000, 1, rand_range(0.125f, 0.25f) * 5.0f, 1.25f, rand_angle());
        fx_billboard(arc + 0x30, 0x39, 0x5F7F7F7F, 1, rand_range(0.0625f, 0.125f) * 5.0f, 1.24f, rand_angle());
        fx_billboard(arc + 0x30, 0xB, 0x103F0000, 1, rand_range(0.15f, 0.35f) * 5.0f, 1.23f, 0.0f);
    }
    fx_billboard(moby + 0x10, 0x1A, ((D_L05_001E16E0_0036B870 + 0x14) << 24) | 0xFF0032, 1, D_L05_001E16E4_0036B870, 0.5f, 0.0f);
    fx_billboard(moby + 0x10, 0x3D, (D_L05_001E16E0_0036B870 << 24) | 0xFF0032, 1, D_L05_001E16E4_0036B870, 0.5f, 0.0f);
    fx_billboard(moby + 0x10, 0x3D, (D_L05_001E16E0_0036B870 << 24) | 0xFF0032, 1, D_L05_001E16E4_0036B870 + D_L05_001E16E4_0036B870, 0.5f, 0.0f);
    D_L05_001E16E4_0036B870 = D_L05_001E16E4_0036B870 + 0.3f;
    D_L05_001E16E0_0036B870 -= 6;
    if (D_L05_001E16E0_0036B870 < 0) {
        D_L05_001E16E0_0036B870 = 0;
    }
}
/* localdecomp:end func_L05_0036B870 */

/* localdecomp:start func_L05_0036BAD0 */
extern void vec_cubic(void *, void *, void *, void *, void *, f32);
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 rand_int(s32, s32);
extern void arc_l05_ribbon_draw(void *, s32, void *, s32);

/* Draws one arc: 17 jittered points on a cubic curve from the arc's start to its current end, as
   a ribbon that is brighter while more than 7 frames of life remain. */
void arc_draw(void *moby, u8 *arc) {
    vu0_v4 points[17];
    vu0_v4 control_1;
    vu0_v4 control_2;
    vu0_v4 jitter;
    vu0_q qc;
    s32 i;

    for (i = 0; i < 16; i++) {
        *(vu0_q *)&control_1 = *(vu0_q *)arc;
        __asm__("lqc2 %0, %1" : "=j"(qc) : "m"(*(vu0_v4 *)(arc + 0x30)));
        *(vu0_q *)&control_2 = *(vu0_q *)(arc + 0x10);
        vec_add_ba(&control_1, &control_1, arc + 0x20);
        {
            vu0_q qb, qr;
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(control_2));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qb), "j"(qc));
            __asm__("sqc2 %1, %0" : "=m"(control_2) : "j"(qr));
        }
        vec_cubic(&points[i], arc + 0x20, arc + 0x30, &control_1, &control_2, (f32)i / 15.0f);
        *(s32 *)&jitter.w = 0;
        jitter.x = rand_range(-1.0f, 1.0f);
        jitter.y = rand_range(-1.0f, 1.0f);
        jitter.z = rand_range(-1.0f, 1.0f);
        vec_set_length(&jitter, &jitter, 0.075f);
        vec_add_ab(&points[i], &points[i], &jitter);
    }
    if (*(s32 *)(arc + 0x98) >= 8) {
        arc_l05_ribbon_draw(moby, rand_int(0x40, 0x80), points, 0x11);
    } else {
        arc_l05_ribbon_draw(moby, rand_int(0, 0x40), points, 0x11);
    }
}
/* localdecomp:end func_L05_0036BAD0 */

/* localdecomp:start func_L05_0036BC98 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u128_t q0;
    u128_t q10;
    f32 x20, y24, z28, p2C;
    u128_t q30;
    u128_t q40;
    f32 f50, f54, f58, f5C, f60, f64, f68, f6C, f70, f74, f78, f7C, f80, f84, f88, f8C, f90, f94;
    s32 w98;
    s32 w9C;
    s32 wA0;
    s32 wA4;
    s32 wA8;
    s32 pAC;
} P_0036BC98;

extern P_0036BC98 arc_burst_arcs[];
extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);

/* Claims a free slot of the 16-entry arc table for owner: an arc from the owner's position to
   *pos that takes arg frames to extend, with random wobble settings. Does nothing if all are in
   use. */
void arc_add(u8 *owner, u8 *pos, s32 frames) {
    s32 i;
    P_0036BC98 *arc;
    P_0036BC98 *arcs = arc_burst_arcs;

    for (i = 0; i < 16; i++) {
        arc = &arcs[i];
        if (arc->w9C == 0) {
            arc->w9C = (s32)owner;
            *(u128_t *)&arc->x20 = *(u128_t *)(owner + 0x10);
            arc->q40 = *(u128_t *)pos;
            arc->x20 += rand_range(-0.1f, 0.1f);
            arc->y24 += rand_range(-0.1f, 0.1f);
            arc->z28 += rand_range(-0.1f, 0.1f);
            arc->f50 = rand_range(-3.1415927f, 3.1415927f);
            arc->f54 = rand_range(-3.1415927f, 3.1415927f);
            arc->f58 = rand_range(-3.1415927f, 3.1415927f);
            arc->f74 = rand_range(-3.1415927f, 3.1415927f);
            arc->f78 = rand_range(-3.1415927f, 3.1415927f);
            arc->f7C = rand_range(-3.1415927f, 3.1415927f);
            arc->f5C = rand_range_signed(0.001f, 0.005f);
            arc->f60 = rand_range_signed(0.001f, 0.005f);
            arc->f64 = rand_range_signed(0.001f, 0.005f);
            arc->f80 = rand_range_signed(0.001f, 0.005f);
            arc->f84 = rand_range_signed(0.001f, 0.005f);
            arc->f88 = rand_range_signed(0.001f, 0.005f);
            arc->f68 = rand_range(3.25f, 4.75f);
            arc->f6C = rand_range(3.25f, 4.75f);
            arc->f70 = rand_range(3.25f, 4.75f);
            arc->f8C = rand_range(3.25f, 4.75f);
            arc->f90 = rand_range(3.25f, 4.75f);
            arc->f94 = rand_range(3.25f, 4.75f);
            arc->w98 = 17;
            qzero(&arc->q0);
            arc->wA4 = arc->wA0 = frames;
            qzero(&arc->q10);
            arc->wA8 = 0;
            return;
        }
    }
}
/* localdecomp:end func_L05_0036BC98 */

/* localdecomp:start func_L05_0036BF28 */
#include "vu0.h"

typedef struct {
    f32 rot[3];
    f32 pad0C;
    f32 rot2[3];
    f32 pad1C;
    vu0_q pos;
    vu0_q out;
    vu0_q target;
    f32 ang[3];
    f32 spd[3];
    f32 amp[3];
    f32 ang2[3];
    f32 spd2[3];
    f32 amp2[3];
    s32 life;
    void *owner;
    s32 time;
    s32 total;
    s32 flag;
    u8 padAC[4];
} ArcBurstArc;
typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
} ArcBurstMoby;
extern ArcBurstArc arc_burst_arcs_0036BF28[16];
extern f32 rand_range(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec3_lerp(void *, void *, void *, f32);
extern s32 timer_tick(void *);

/* Advances the arcs belonging to moby o: keeps them attached to it, wobbles their control
   points, grows each toward its target and frees it after its life runs out. */
void arcs_update(ArcBurstMoby *moby) {
    vu0_q to_target;
    ArcBurstArc *arc;
    ArcBurstArc *arcs;
    s32 i;

    arcs = arc_burst_arcs_0036BF28;
    for (i = 0; i < 16; i++) {
        arc = &arcs[i];
        if (arc->owner != moby) {
            continue;
        }
        ((f32 *)&arc->pos)[0] += rand_range(-0.1f, 0.1f);
        ((f32 *)&arc->pos)[1] += rand_range(-0.1f, 0.1f);
        ((f32 *)&arc->pos)[2] += rand_range(-0.1f, 0.1f);
        vec_sub_ba(&to_target, &arc->target, &arc->pos);
        arc->pos = moby->pos;
        vec_add_ba(&arc->target, &arc->pos, &to_target);
        if (arc->time != 0) {
            arc->ang[0] = angle_add(arc->ang[0], arc->spd[0] * 100.0f);
            arc->ang[1] = angle_add(arc->ang[1], arc->spd[1] * 100.0f);
            arc->ang[2] = angle_add(arc->ang[2], arc->spd[2] * 100.0f);
            arc->ang2[0] = angle_add(arc->ang2[0], arc->spd2[0] * 100.0f);
            arc->ang2[1] = angle_add(arc->ang2[1], arc->spd2[1] * 100.0f);
            arc->ang2[2] = angle_add(arc->ang2[2], arc->spd2[2] * 100.0f);
        } else {
            arc->ang[0] = angle_add(arc->ang[0], arc->spd[0] * 50.0f);
            arc->ang[1] = angle_add(arc->ang[1], arc->spd[1] * 50.0f);
            arc->ang[2] = angle_add(arc->ang[2], arc->spd[2] * 50.0f);
            arc->ang2[0] = angle_add(arc->ang2[0], arc->spd2[0] * 50.0f);
            arc->ang2[1] = angle_add(arc->ang2[1], arc->spd2[1] * 50.0f);
            arc->ang2[2] = angle_add(arc->ang2[2], arc->spd2[2] * 50.0f);
        }
        arc->rot[0] = fast_cos(arc->ang[0]) * arc->amp[0];
        arc->rot[1] = fast_sin(arc->ang[1]) * arc->amp[1];
        arc->rot[2] = -fast_sin(arc->ang[2]) * arc->amp[2];
        arc->rot2[0] = fast_cos(arc->ang2[0]) * arc->amp2[0];
        arc->rot2[1] = fast_sin(arc->ang2[1]) * arc->amp2[1];
        arc->rot2[2] = -fast_sin(arc->ang2[2]) * arc->amp2[2];
        vec3_lerp(&arc->out, &arc->pos, &arc->target, 1.0f - (f32)arc->time / (f32)arc->total);
        if (timer_tick(&arc->time) != 0) {
            if (arc->flag == 0) {
                arc->flag = 1;
            }
            if (timer_tick(&arc->life) != 0) {
                arc->owner = 0;
            }
        }
    }
}
/* localdecomp:end func_L05_0036BF28 */
