#include "common.h"
#include "names/levels/data_05.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l05_001e2680.h"
#include "vu0.h"

/* localdecomp:start func_L05_003BD448 */
typedef int u128_3BD448 __attribute__((mode(TI)));
typedef struct { s16 h[4]; } ZapStrandTimers;
typedef struct { u8 pad[0x32]; s16 h32; } M_3BD448;
typedef struct { u8 pad[0x20]; u8 b20; } M20_3BD448;

extern ZapStrandTimers zap_path_rebuild_timers[];
extern ZapStrandTimers zap_path_rebuild_periods_daxx[];
extern s32 zap_lifetime_frames_daxx;
__asm__(".extern D_L05_001DEAE0, 4");
extern u8 *moby_spawn(s32, s32);
extern f32 rand_angle(void);

/* Spawns a zap (class 0x1B6F) at *a0 aimed at *a3 for the owner a1, following the owner's joint
   t0 and using path slot t1. Owners of class 0x1BF6 get a ten times longer lifetime. */
u8 *scoutbot_zap(u8 *start, u8 *owner, s32 a2, u8 *target, s32 joint, s32 slot) {
    u8 *zap;
    u8 *pvars;
    s32 i;
    s32 frames;

    zap = moby_spawn(0x1B6F, 0x80);
    if (zap != 0) {
        pvars = *(u8 **)(zap + 0x68);
        *(s32 *)(pvars + 0x60) = slot;
        zap[0x30] = 0xFF;
        ((M20_3BD448 *)zap)->b20 = 0;
        ((M_3BD448 *)zap)->h32 = 0xFF;
        zap[0x31] = 1;
        *(u8 **)(zap + 0xB8) = owner;
        *(u128_3BD448 *)(pvars + 0x30) = *(u128_3BD448 *)target;
        *(u128_3BD448 *)(zap + 0x10) = *(u128_3BD448 *)start;
        frames = (zap_lifetime_frames_daxx * 5 + 2) / 6;
        *(s32 *)(pvars + 0x10) = frames;
        if (*(s16 *)(owner + 0xAA) == 0x1BF6) {
            *(s32 *)(pvars + 0x10) = frames * 10;
        }
        *(s32 *)(pvars + 0x1C) = joint;
        *(f32 *)(pvars + 0x14) = 1.0f / (f32)*(s32 *)(pvars + 0x10);
        *(f32 *)(zap + 0xF0) = rand_angle();
        *(f32 *)(zap + 0xF4) = rand_angle();
        *(f32 *)(zap + 0xF8) = rand_angle();
        *(f32 *)(pvars + 0x0) = rand_angle();
        *(f32 *)(pvars + 0x4) = rand_angle();
        *(f32 *)(pvars + 0x8) = rand_angle();
        for (i = 0; i < 3; i++) {
            zap_path_rebuild_timers[*(s32 *)(pvars + 0x60)].h[i] = -1;
            zap_path_rebuild_periods_daxx[*(s32 *)(pvars + 0x60)].h[i] = 5;
        }
        zap[0x20] = 0;
    }
    return zap;
}
/* localdecomp:end func_L05_003BD448 */

/* localdecomp:start func_L05_003BD5E0 */
typedef struct {
    u8 pad[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0x47];
    u8 *vars;
    u8 pad6C[0x3E];
    s16 type;
    u8 padAC[0xC];
    void *parent;
} ZapMoby;

extern void moby_point_position(void *, s32, void *);
extern void gravity_direction(void *, void *, s32);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern f32 rand_range(f32, f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void vec_scale(void *, void *, f32);
extern u8 *moby_damage_record(void *);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 ball_damage(void *, s32, void *, void *, f32);
/* called with three arguments here; its definition below takes one */
extern void zap_impact_smoke();
extern s32 timer_tick(void *);
extern void moby_remove(void *);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void draw_callback_add(void *, void *);
extern void zap_draw();

extern ZapMoby *hero_moby[];
extern void zap_paths_update(u8 *);
extern s32 zap_lifetime_frames_daxx;
__asm__(".extern D_L05_001DEAE0, 4");
extern f32 zap_curve_start_handle_drop_daxx;
__asm__(".extern D_L05_001DEAE4, 4");
extern vu0_v4 collision_hit_point[];
extern u8 particle_texture_lists_daxx[];
extern u8 triple_beam_aim_offset_from[8];
__asm__(".extern D_L05_001D66B0, 16");

/* Update for a zap: keeps its start on the owner's joint, on its first frame traces to the
   target and damages what it hits, then sparks and draws until its time runs out or it leaves
   the world. */
void zap_update(ZapMoby *zap) {
    vu0_v4 joint_pos, p10, p20, direction, hit, push;
    struct { u8 pad[0x18]; u8 a18; u8 a19; u16 type; u8 pad1C[0x14]; } damage;
    u8 *pvars = zap->vars;
    f32 angle;
    s32 i;
    u8 *particle;
    u8 *tbl;

    moby_point_position(zap->parent, *(s32 *)(pvars + 0x1C), &joint_pos);
    *(vu0_q *)&zap->pos = *(vu0_q *)&joint_pos;
    gravity_direction(&zap->pos, &p10, 1);
    *(vu0_q *)&p20 = *(vu0_q *)&zap->pos;
    vec_sub_ba(&direction, pvars + 0x30, &zap->pos);
    vec_set_length(&direction, &direction, 1.0f);
    angle = fast_atan2(*(f32 *)(pvars + 0x30) - (*hero_moby)->pos.x, *(f32 *)(pvars + 0x34) - (*hero_moby)->pos.y);
    if (angle < 1.57079637f) {
        angle = rand_range(0.0f, -0.785398185f);
    } else {
        angle = rand_range(0.0f, 0.785398185f);
    }
    *(vu0_q *)(pvars + 0x40) = *(vu0_q *)&zap->pos;
    *(f32 *)(pvars + 0x48) -= zap_curve_start_handle_drop_daxx;
    vec_sub_ba(pvars + 0x40, pvars + 0x40, &zap->pos);
    vec_rotate_axis(pvars + 0x40, pvars + 0x40, &direction, angle);
    vec_add_ab(pvars + 0x40, &zap->pos, pvars + 0x40);
    switch (zap->state) {
    case 0:
        if (((ZapMoby *)zap->parent)->type != 0x1BF6) {
            if (coll_line(&zap->pos, pvars + 0x30, 2, zap->parent, 0)) {
                *(vu0_q *)(pvars + 0x30) = *(vu0_q *)collision_hit_point;
            }
            if (coll_line(&zap->pos, pvars + 0x30, 0, zap->parent, 0)) {
                f32 scale;
                u8 *other;
                *(vu0_q *)&hit = *(vu0_q *)collision_hit_point;
                vec_sub_ba(&push, pvars + 0x30, &zap->pos);
                vec_set_length(&push, &push, 1.0f);
                vec_scale(&push, &push, 1.0f);
                push.w = 5627.9248046875f;
                scale = 1.0f;
                other = moby_damage_record(zap->parent);
                if (other) {
                    scale = (f32)other[0x14];
                }
                damage_info_fill(&damage, zap, 1, scale, &push);
                damage.a18 = 1;
                damage.a19 = 1;
                damage.type = zap->type;
                ball_damage(&hit, 0, zap, &damage, 0.25f);
                other = *(u8 **)((u8 *)collision_hit_point - 8);
                if (!other) {
                    zap_impact_smoke(&hit, 15, zap);
                } else if (*(s32 *)(other + 0x98)) {
                    zap_impact_smoke(&hit, 10, zap);
                }
                zap->state = 1;
                *(s32 *)(pvars + 0x10) = (zap_lifetime_frames_daxx * 5 + 2) / 6;
                if (((ZapMoby *)zap->parent)->type == 0x1BF6) {
                    *(s32 *)(pvars + 0x10) <<= 3;
                }
            } else {
                zap->state = 1;
                *(s32 *)(pvars + 0x10) = (zap_lifetime_frames_daxx * 5 + 2) / 6;
                if (((ZapMoby *)zap->parent)->type == 0x1BF6) {
                    *(s32 *)(pvars + 0x10) <<= 3;
                }
            }
        } else {
            zap->state = 1;
            *(s32 *)(pvars + 0x10) = (zap_lifetime_frames_daxx * 5 + 2) / 6;
            if (((ZapMoby *)zap->parent)->type == 0x1BF6) {
                *(s32 *)(pvars + 0x10) <<= 3;
            }
        }
        break;
    case 1:
        if (timer_tick(pvars + 0x10)) {
            *(s32 *)(pvars + 0xC) = 0;
            zap_path_rebuild_timers[*(s32 *)(pvars + 0x60)].h[0] = 0;
            moby_remove(zap);
            return;
        }
        tbl = particle_texture_lists_daxx;
        for (i = 9; i >= 0; i--) {
            f32 size = rand_range(0.15f, 0.25f) * 210000.0f;
            /* both outcomes are the same colour (the sibling `zap_draw` picks two); the test leaves no
             * code, but the two-way set keeps the constant in $s0 across both spawner calls */
            u32 col = 0x1010FF;
            if (((ZapMoby *)zap->parent)->type == 0x1BF6) {
                col = 0x1010FF;
            }
            particle = particle_spawn_flame(&zap->pos, triple_beam_aim_offset_from, 2, col, 2, 127, 16, size, size, 0.0f, 0);
            if (particle) {
                particle[2] = **(u8 **)(tbl + 0x64);
            }
            particle = particle_spawn_flame(&zap->pos, triple_beam_aim_offset_from, 2, col, -1, 127, 16, size, size, 0.0f, 0);
            if (particle) {
                particle[2] = **(u8 **)(tbl + 0x1A0);
            }
        }
        if (*(s32 *)(pvars + 0x10) >= 6) {
            zap_paths_update((u8 *)zap);
        }
        draw_callback_add(zap_draw, zap);
        break;
    }
    if (zap->pos.x < 2.0f || zap->pos.x > 1021.0f || zap->pos.y < 2.0f || zap->pos.y > 1021.0f || zap->pos.z < 2.0f || zap->pos.z > 1021.0f) {
        zap_path_rebuild_timers[*(s32 *)(pvars + 0x60)].h[0] = 0;
        moby_remove(zap);
    }
}
/* localdecomp:end func_L05_003BD5E0 */

/* localdecomp:start func_L05_003BDB68 */
extern u8 zap_strand_points_daxx[];
typedef struct {
    u8 pad0[0x10];
    s32 frames_left;
    u8 pad14[0x60 - 0x14];
    s32 slot;
} ZapVars;

typedef struct {
    u8 pad0[0x68];
    ZapVars *pvars;
    u8 pad6C[0xB8 - 0x6C];
    u8 *owner;
} ZapDrawMoby;

extern void zap_strand_draw(void *, s32, s32, f32, f32, f32, s32, s32, s32);

/* Draw callback for a zap: draws its four lightning strands, thickening over the first frames.
   The owner's class picks the colors. */
void zap_draw(ZapDrawMoby *zap) {
    s32 colour = 0xFF1010;
    s32 main_colour = 0xFF2020;
    f32 half = 0.5f;
    ZapVars *pvars;
    s32 owner_class;
    s32 n;

    owner_class = *(s16 *)(zap->owner + 0xAA);
    pvars = zap->pvars;
    if (owner_class == 0x1BF6 || owner_class == 0x1BDC || owner_class == 0x1B6C) {
        colour = 0x1010FF;
        main_colour = 0x2020FF;
    }
    if (pvars->frames_left < 8) {
        n = pvars->frames_left * 3;
        zap_strand_draw((zap_strand_points_daxx + pvars->slot * 0x280 + 0), n, n, half * 0.12f, half * 0.22f, 0.2f, 10, 0x7F7F7F, main_colour);
        zap_strand_draw((zap_strand_points_daxx + pvars->slot * 0x280 + 160), pvars->frames_left * 2, pvars->frames_left * 2, half * 0.1f, half * 0.19f, 0.2f, 10, 0x7F7F7F, colour);
        zap_strand_draw((zap_strand_points_daxx + pvars->slot * 0x280 + 320), pvars->frames_left * 2, pvars->frames_left * 2, half * 0.1f, half * 0.19f, 0.2f, 10, 0x7F7F7F, colour);
        zap_strand_draw((zap_strand_points_daxx + pvars->slot * 0x280 + 480), pvars->frames_left * 2, pvars->frames_left * 2, 0.03f, 0.09f, 0.2f, 10, 0x7F7F7F, colour);
        return;
    }
    if (*(s16 *)(zap->owner + 0xAA) == 0x1BF6) {
        zap_strand_draw((zap_strand_points_daxx + pvars->slot * 0x280 + 0), 0x80, 0x80, 0.2f, 0.4f, 0.5f, 10, 0x7F7F7F, colour);
        zap_strand_draw((zap_strand_points_daxx + pvars->slot * 0x280 + 160), 0x40, 0x40, 0.15f, 0.2f, 0.5f, 10, 0x7F7F7F, colour);
        zap_strand_draw((zap_strand_points_daxx + pvars->slot * 0x280 + 320), 0x40, 0x40, 0.15f, 0.2f, 0.5f, 10, 0x7F7F7F, colour);
        zap_strand_draw((zap_strand_points_daxx + pvars->slot * 0x280 + 480), 0x40, 0x40, 0.15f, 0.2f, 0.5f, 10, 0x7F7F7F, colour);
    } else {
        zap_strand_draw((zap_strand_points_daxx + pvars->slot * 0x280 + 0), 0x32, 0x32, 0.04f, 0.15f, 0.2f, 10, 0x7F7F7F, colour);
        zap_strand_draw((zap_strand_points_daxx + pvars->slot * 0x280 + 160), 0xF, 0xF, 0.03f, 0.09f, 0.2f, 10, 0x7F7F7F, colour);
        zap_strand_draw((zap_strand_points_daxx + pvars->slot * 0x280 + 320), 0xF, 0xF, 0.03f, 0.09f, 0.2f, 10, 0x7F7F7F, colour);
        zap_strand_draw((zap_strand_points_daxx + pvars->slot * 0x280 + 480), 0xF, 0xF, 0.03f, 0.09f, 0.2f, 10, 0x7F7F7F, colour);
    }
}
/* localdecomp:end func_L05_003BDB68 */

/* localdecomp:start func_L05_003BDFA8 */
extern void vec_scale(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern u8 *particle_spawn_smoke(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern vu0_v4 hero_gravity_down;
extern vu0_v4 view_position;

/* Spawns 20 smoke particles scattered around the point pos. */
void zap_impact_smoke(vu0_v4 *pos) {
    vu0_v4 d;
    vu0_v4 velocity;
    vu0_v4 spawn_pos;
    u8 *particle;
    u8 *particle_data;
    s32 i;
    s32 k;
    f32 size;

    vec_sub_ab(&d, &view_position, pos);
    for (i = 0; i < 20; i++) {
        vec_scale(&velocity, &hero_gravity_down, -(rand_range(0.2f, 3.0f) * 0.020000001f));
        k = (s32)rand_range_signed(1.0f, 2.0f);
        size = rand_range(0.3f, 0.75f) * 210000.0f;
        spawn_pos.x = pos->x + rand_range_signed(0.0f, 0.2f);
        spawn_pos.y = pos->y + rand_range_signed(0.0f, 0.2f);
        spawn_pos.z = pos->z + rand_range_signed(0.0f, 0.2f);
        particle = particle_spawn_smoke(&spawn_pos, 0.0f, 1.0f, 1.01f, size, k, &velocity, 0x7F202020, 0);
        if (particle != 0) {
            *(s16 *)(particle + 0xA) = 0x4B;
            particle_data = particle + 0x20;
            particle[0x3] = 0x44;
            particle[0x9] = 0x44;
            *(f32 *)(particle_data + 0x1C) = 4.0f;
            *(s32 *)(particle_data + 0x4) = 3;
            particle_data[0xA] = 0x30;
            particle_data[0xB] = particle[0xA];
        }
    }
}
/* localdecomp:end func_L05_003BDFA8 */

/* localdecomp:start func_L05_003BE190 */
typedef struct {
    vu0_v4 m[4];
    s32 col[4];
    f32 uv[8];
    long x70, x78, x80, x88;
} __attribute__((aligned(16))) Q_003BE190;

extern void vec3_cross(void *, void *, void *);
extern f32 vec_length(void *);
extern void vec_scale(void *, void *, f32);
extern void fx_quad_draw(void *, void *, s32);
extern long fx_tex0(s32);
extern void packet_set_gs_register(s32, unsigned long);

/* Draws a glowing path through n points as camera-facing quads: a core of half width w0 and an
   outer layer of half width w1 whose segments are lengthened by the fraction k. a1 and a2 are
   the layers' alphas, c0 and c1 their colors. */
void zap_strand_draw(void *path, s32 core_alpha, s32 glow_alpha, f32 core_width, f32 glow_width, f32 overlap, s32 count, s32 core_colour, s32 glow_colour) {
    Q_003BE190 core;
    Q_003BE190 glow;
    vu0_v4 perp;
    vu0_v4 r;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 v;
    vu0_v4 w;
    vu0_v4 t;
    vu0_v4 u;
    vu0_v4 c;
    vu0_v4 s;
    vu0_v4 *points = path;
    s32 col0;
    s32 col1;
    f32 len;
    f32 m0;
    f32 m1;
    f32 l0;
    f32 l1;
    s32 i;

    core.x78 = fx_tex0(0xE);
    col0 = core_colour | (core_alpha << 24);
    core.x88 = 0x8000000048L;
    core.x80 = 0xFF9000000260L;
    core.x70 = 0;
    core.col[0] = core.col[1] = core.col[2] = core.col[3] = col0;
    glow.x78 = fx_tex0(0x10);
    glow.x88 = core.x88;
    glow.x80 = core.x80;
    glow.x70 = core.x70;
    col1 = glow_colour | (glow_alpha << 24);
    glow.col[0] = glow.col[1] = glow.col[2] = glow.col[3] = col1;
    glow.uv[0] = 0.0f;
    glow.uv[1] = 0.0f;
    glow.uv[2] = 0.0f;
    glow.uv[3] = 1.0f;
    glow.uv[4] = 1.0f;
    glow.uv[5] = 0.0f;
    glow.uv[6] = 1.0f;
    glow.uv[7] = 1.0f;
    core.uv[0] = 0.0f;
    core.uv[1] = 0.0f;
    core.uv[2] = 0.0f;
    core.uv[3] = 1.0f;
    core.uv[4] = 1.0f;
    core.uv[5] = 0.0f;
    core.uv[6] = 1.0f;
    core.uv[7] = 1.0f;

    vec_sub_ab(&a, &points[0], &view_position);
    vec_sub_ab(&b, &points[1], &points[0]);
    vec3_cross(&perp, &b, &a);
    m0 = vec_length(&perp);
    if (m0 != 0.0f) {
        m0 = 1.0f / m0;
    }
    vec_scale(&perp, &perp, core_width * m0);
    vec_add_ba(&core.m[0], &points[0], &perp);
    vec_sub_ab(&core.m[1], &points[0], &perp);

    for (i = 1; i < count - 1; i++) {
        vec_sub_ab(&a, &points[i], &view_position);
        vec_sub_ab(&b, &points[i + 1], &points[i]);
        vec3_cross(&perp, &b, &a);
        m1 = vec_length(&perp);
        if (m1 != 0.0f) {
            m1 = 1.0f / m1;
        }
        vec_scale(&perp, &perp, core_width * m1);
        vec_add_ba(&core.m[2], &points[i], &perp);
        vec_sub_ab(&core.m[3], &points[i], &perp);
        if (i == 1) {
            core.col[0] = core.col[1] = core_colour;
        } else if (i == count - 2) {
            core.col[2] = core.col[3] = core_colour;
        } else if (i == 2) {
            core.col[0] = core.col[1] = col0;
        }
        fx_quad_draw(&core, 0, 0);
        core.m[0] = core.m[2];
        core.m[1] = core.m[3];
    }

    for (i = 0; i < count - 1; i++) {
        vec_sub_ab(&t, &points[i], &view_position);
        vec_sub_ab(&u, &points[i + 1], &view_position);
        l0 = vec_length(&t);
        l1 = vec_length(&u);
        if (l1 < l0) {
            if (l1 == 0.0f) {
                u = t;
            } else {
                vec_scale(&u, &u, l0 / l1);
            }
        } else {
            if (l0 == 0.0f) {
                t = u;
            } else {
                vec_scale(&t, &t, l1 / l0);
            }
        }
        vec_add_ba(&v, &view_position, &t);
        vec_add_ab(&w, &view_position, &u);
        vec_sub_ba(&b, &w, &v);
        vec_scale(&s, &b, overlap);
        vec_sub_ab(&v, &v, &s);
        vec_add_ab(&w, &w, &s);
        vec_sub_ab(&c, &view_position, &v);
        vec3_cross(&perp, &c, &b);
        len = vec_length(&perp);
        if (len != 0.0f) {
            len = 1.0f / len;
        }
        vec_scale(&r, &perp, glow_width * len);
        vec_add_ba(&glow.m[0], &v, &r);
        vec_sub_ab(&glow.m[1], &v, &r);
        vec_add_ba(&glow.m[2], &w, &r);
        vec_sub_ab(&glow.m[3], &w, &r);
        if (i == 0) {
            glow.col[0] = glow.col[1] = glow_colour;
        } else if (i == count - 2) {
            glow.col[2] = glow.col[3] = glow_colour;
        } else if (i == 1) {
            glow.col[0] = glow.col[1] = col1;
        }
        fx_quad_draw(&glow, 0, 0);
    }
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L05_003BE190 */
