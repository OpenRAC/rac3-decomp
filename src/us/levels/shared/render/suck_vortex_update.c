#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_render_records.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_weapons.h"
#include "structs/weapon.h"
#include "structs/render_types.h"


/* localdecomp:start func_L01_00363E98 */
extern struct Hero hero_us;
extern struct CameraForward camera_forward_us;
extern vu0_v4 D_L01_001E1B40 __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001E1B50 __attribute__((section(".sdata")));
extern f32 D_L01_001E1B60_00363E98;
extern f32 suck_ring_spacing_us;
extern s16 D_L01_001E1B90_00363E98[] __attribute__((section(".sdata")));
extern vu0_v4 D_L01_0028E420[];
extern s32 suck_wander_frame_us;
extern f32 suck_ring_pulse_phase_us;
extern void vec3_cross_us(void *, void *, void *);
void suck_vortex_start(struct Moby *moby, vu0_v4 *pos);
extern SuckVortexBolt D_L01_0028CB20[];
extern vu0_v4 suck_ring_points_us[][20];
extern vu0_v4 suck_ring_unit_circle_us[];
extern f32 suck_ring_bend_spring_us[] __attribute__((section(".sdata")));
extern vu0_v4 coll_hit_point_us_l01;
extern struct WeaponRow weapon_table_l01_us[];
extern u8 *particle_type_textures_us[];
extern u8 item_weapon_rows_us[];
void suck_vortex_tube_draw(void);
__asm__(".extern D_L01_001DD7C8, 4");
__asm__(".extern D_L01_001DD7CC, 4");

/*
 * NTSC-U version of `suck_vortex_update` in src/levels/shared/render/suck_vortex_refract_draw.c:
 * the ring centres move over 60 frames (PAL: 50) and the bolts keep 0.95 of their speed a frame
 * (PAL: 0.94).
 */
/* The Suck Cannon's vortex: bends the ten ring centres toward the aim, rebuilds the rings and moves
 * the 200 bolt particles along them. */
void suck_vortex_update_us(struct Moby *moby, vu0_v4 *pos) {
    extern void vec_scale_us(vu0_q *, vu0_q *, f32);
    extern void vec_set_length_us(void *, void *, f32);
    extern void vec_rotate_by_matrix_us(void *, void *, void *);
    extern void vec3_lerp_us(void *, void *, void *, f32);
    extern void vec_rotate_axis_us(void *, void *, void *, f32);
    extern f32 vec3_dot_us(void *, void *);
    extern f32 vec_length_us(void *);
    extern f32 vec_distance_xy_us(void *, void *);
    extern f32 fast_sin_us(f32);
    extern f32 fast_asin_us(f32);
    extern f32 angle_add_us(f32, f32);
    extern f32 angle_sub_us(f32, f32);
    extern f32 camera_angle_spring_us(f32 *, f32, f32, f32, f32, f32);
    extern f32 rand_range_us(f32, f32);
    extern s32 rand_below_us(s32);
    extern s32 rand_int_us(s32, s32);
    extern s32 coll_line_us(void *, void *, s32, void *, s32);
    extern void draw_callback_add(void *, void *);
    extern struct SuckVortexParticle *particle_spawn_smoke_us(void *, f32, f32, f32, s32, f32, void *, u32, s32);
    extern void particle_free_us(void *);
    extern void math_lerp_vec4_us(void *, void *, void *, f32);
    vu0_v4 step;
    vu0_v4 fwd;
    struct CameraForward m;
    vu0_v4 tip;
    vu0_v4 from;
    vu0_v4 to;
    vu0_v4 up;
    vu0_v4 d;
    vu0_v4 e;
    vu0_v4 base[3];
    vu0_v4 axis;
    vu0_v4 bend;
    vu0_v4 v100;
    vu0_v4 v110;
    vu0_v4 frame[3];
    vu0_v4 v150;
    vu0_v4 v160;
    vu0_v4 v170;
    f32 t;
    f32 w;
    f32 dt;
    f32 ang;
    f32 rot;
    f32 turn;
    f32 len;
    f32 blen;
    f32 sc;
    f32 size;
    s32 n;
    s32 a;
    s32 b;
    s32 i;
    s32 j;
    s32 k;
    s32 r;
    s32 seg;

    suck_vortex_start(moby, pos);
    if ((hero_us.state == 0x1D || hero_us.state == 1) && (hero_us.body_moby->mode_flags & 1)) {
        m = camera_forward_us;
    } else if (hero_us.gun_points_up == 1) {
        vec_scale_us((vu0_q *)&m.unk_00, (vu0_q *)&moby->matrix[1], -1.0f);
        m.unk_10 = moby->matrix[0];
        m.unk_20 = moby->matrix[2];
    } else {
        m = (*(SuckHeroView *)&hero_us).aim_matrix;
    }
    vec_set_length_us(&step, &m.unk_00, suck_ring_spacing_us);
    vec_set_length_us(&fwd, &m.unk_20, 1.0f);
    D_L01_0028E420[0] = *pos;
    vec_set_length_us(&tip, &m.unk_00, suck_ring_spacing_us * 10.0f);
    vec_add_ab(&tip, &tip, pos);
    if (coll_line_us(pos, &tip, 0x14, hero_us.body_moby, 0)) {
        n = vec_distance_xy_us(&coll_hit_point_us_l01, pos) / suck_ring_spacing_us;
        for (a = n; a < 10; a++) {
            if (D_L01_001E1B90_00363E98[a] > 0x20) {
                D_L01_001E1B90_00363E98[a] = 0x20;
            }
            D_L01_001E1B90_00363E98[a] -= 4;
            if (D_L01_001E1B90_00363E98[a] < 0) {
                D_L01_001E1B90_00363E98[a] = 0;
            }
        }
        for (b = n - 1; b >= 0; b--) {
            D_L01_001E1B90_00363E98[b] = D_L01_001E1B90_00363E98[b + 1] + 0x20;
        }
    } else {
        D_L01_001E1B90_00363E98[0] += 4;
        for (b = 1; b < 10; b++) {
            D_L01_001E1B90_00363E98[b] = D_L01_001E1B90_00363E98[b - 1] - 0x20;
        }
    }
    vec_rotate_by_matrix_us(&from, &D_L01_001E1B40, &m);
    vec_add_ba(&from, &from, &step);
    vec_rotate_by_matrix_us(&to, &D_L01_001E1B50, &m);
    vec_add_ab(&to, &to, &step);
    w = (f32)suck_wander_frame_us / 60.0f;
    suck_wander_frame_us++;
    step.x = from.x + (to.x - from.x) * w;
    step.y = from.y + (to.y - from.y) * w;
    step.z = from.z + (to.z - from.z) * w;
    if (suck_wander_frame_us >= 60) {
        D_L01_001E1B40 = D_L01_001E1B50;
        vec_set_length_us(&up, &m.unk_00, suck_ring_spacing_us);
        *(vu0_q *)&d = 0;
        *(vu0_q *)&e = 0;
        d.z = 0.1f;
        d.w = 1.0f;
        e.x = 1.0f;
        e.w = 1.0f;
        rot = angle_add_us(D_L01_001E1B60_00363E98, rand_range_us(45.0f, 315.0f) * 0.01745329238474369f);
        vec_rotate_axis_us(&D_L01_001E1B50, &d, &e, rot);
        D_L01_001E1B60_00363E98 = rot;
        suck_wander_frame_us = 0;
    }
    suck_ring_pulse_phase_us = angle_add_us(suck_ring_pulse_phase_us, 0.1f);
    base[2] = up = m.unk_20;
    vec3_cross_us(&base[1], &step, &base[2]);
    vec_set_length_us(&base[1], &base[1], 1.0f);
    vec3_cross_us(&base[0], &base[2], &base[1]);
    for (j = 0; j < 20; j++) {
        vec_scale_us((vu0_q *)&d, (vu0_q *)&suck_ring_unit_circle_us[j], 0.1f);
        vec_rotate_by_matrix_us(&d, &d, base);
        vec_add_ab(&suck_ring_points_us[0][j], &D_L01_0028E420[0], &d);
    }
    for (i = 1; i < 10; i++) {
        vec_sub_ab(&d, &D_L01_0028E420[i], &D_L01_0028E420[i - 1]);
        e = step;
        vec3_cross_us(&axis, &e, &d);
        len = vec3_dot_us(&d, &e);
        ang = 1.5707963705062866f - fast_asin_us(len / (vec_length_us(&d) * suck_ring_spacing_us));
        turn = camera_angle_spring_us(&suck_ring_bend_spring_us[i], 0.0f, ang, 0.05999999865889549f, 0.20000000298023224f, 0.0f);
        dt = angle_sub_us(ang, turn);
        if (fabs_asm(dt) > 0.3141592741012573f) {
            turn = angle_add_us(turn, angle_sub_us(dt, 0.3141592741012573f));
        }
        vec_rotate_axis_us(&bend, &d, &axis, turn);
        vec_set_length_us(&v100, &bend, suck_ring_spacing_us);
        vec3_lerp_us(&bend, &bend, &v100, 1.0f);
        blen = vec_length_us(&bend);
        if (blen > 2.0f) {
            vec_scale_us((vu0_q *)&bend, (vu0_q *)&bend, 2.0f / blen);
        }
        if (i >= 6) {
            vec3_lerp_us(&bend, &bend, &d, (f32)i / 10.0f + 0.0f);
        }
        vec_add_ab(&D_L01_0028E420[i], &D_L01_0028E420[i - 1], &bend);
        v110 = step;
        if (fabs_asm(step.z) > suck_ring_spacing_us * 0.75f) {
            frame[2] = up;
            vec3_cross_us(&v150, &frame[2], &step);
            vec_sub_ba(&v170, &D_L01_0028E420[i - 2], &D_L01_0028E420[i - 1]);
            vec3_cross_us(&v160, &frame[2], &v170);
            if (vec3_dot_us(&v150, &v160) > 0.0f) {
                vec_scale_us((vu0_q *)&frame[2], (vu0_q *)&frame[2], -1.0f);
            }
        } else {
            frame[2] = m.unk_20;
        }
        vec_set_length_us(&frame[0], &v110, 1.0f);
        vec3_cross_us(&frame[1], &frame[0], &frame[2]);
        vec_set_length_us(&frame[1], &frame[1], 1.0f);
        vec3_cross_us(&frame[2], &frame[1], &frame[0]);
        up = frame[2];
        for (j = 0; j < 20; j++) {
            sc = (f32)i * 0.20000000298023224f + 0.10000000149011612f;
            sc += fast_sin_us(angle_add_us(suck_ring_pulse_phase_us + (f32)i * 0.699999988079071f, 0.0f)) * 0.10000000149011612f;
            vec_scale_us((vu0_q *)&v150, (vu0_q *)&suck_ring_unit_circle_us[j], sc);
            vec_rotate_by_matrix_us(&v150, &v150, frame);
            vec_add_ab(&suck_ring_points_us[i][j], &D_L01_0028E420[i], &v150);
        }
        vec_set_length_us(&step, &bend, suck_ring_spacing_us);
    }
    draw_callback_add(suck_vortex_tube_draw, moby);
    {
        s32 lvl;
        u32 color;
        s32 spawned;
        u32 tint;
        struct SuckVortexParticle *p;
        struct SuckVortexRecord *q;

        lvl = (weapon_table_l01_us + item_weapon_rows_us[0x87])->level;
        color = 0x7F7F7F7F;
        if (lvl >= 2) {
            color = 0x7F406080;
        }
        spawned = 0;
        for (k = 0; k < 200; k++) {
            if (D_L01_0028CB20[k].part == 0 && spawned < 5) {
                for (r = 9; r >= 0 && D_L01_001E1B90_00363E98[r] < 0x20; r--) {
                }
                if (r > 0) {
                    if (r >= 2 && rand_below_us(10) == 0) {
                        d = D_L01_0028E420[r];
                        qzero(&e);
                        tint = 0x2F7F7F7F;
                        size = rand_range_us(0.09000000357627869f, 0.20999999344348907f) * 210000.0f;
                        if (lvl >= 2) {
                            size = rand_range_us(0.12999999523162842f, 0.25f) * 210000.0f;
                            tint = 0x273538;
                        }
                        p = particle_spawn_smoke_us(&d, 0.0f, 1.0f, 1.0f, rand_int_us(1, 6), size, &e, tint, 0);
                        D_L01_0028CB20[k].part = p;
                        if (p != 0) {
                            struct SuckVortexRecord *qa;
                            if (lvl >= 2) {
                                p->unk_02 = particle_type_textures_us[0x61][rand_below_us(3) + 10];
                                p->unk_03 = 0x44;
                            } else {
                                p->unk_02 = particle_type_textures_us[0x61][3];
                                p->unk_03 = rand_below_us(4) ? 0x48 : 0x44;
                            }
                            qa = (u8 *)p + 0x20;
                            p->unk_0A = 200;
                            qa->unk_0A = 0x2F;
                            qa->unk_04 = 2;
                            qa->unk_0B = 200;
                            spawned++;
                        }
                        D_L01_0028CB20[k].fast = 1;
                        D_L01_0028CB20[k].ring = r;
                        D_L01_0028CB20[k].dist = 0.0f;
                        D_L01_0028CB20[k].t = 0.0f;
                        D_L01_0028CB20[k].seg = rand_below_us(20);
                        D_L01_0028CB20[k].rate = rand_range_us(0.20000000298023224f, 0.5f);
                        D_L01_0028CB20[k].speed = rand_range_us(0.5f, 0.8999999761581421f);
                    } else {
                        d = D_L01_0028E420[r];
                        qzero(&e);
                        p = particle_spawn_smoke_us(&d, 0.0f, 1.0f, 1.0f, 6, rand_range_us(90000.0f, 270000.0f), &e, color, 0);
                        D_L01_0028CB20[k].part = p;
                        if (p != 0) {
                            p->unk_03 = rand_below_us(4) ? 0x48 : 0x44;
                            p->unk_0A = 200;
                            q = (u8 *)p + 0x20;
                            q->unk_04 = 2;
                            q->unk_0A = 0x1A;
                            q->unk_0B = 200;
                            spawned++;
                        }
                        D_L01_0028CB20[k].ring = r;
                        D_L01_0028CB20[k].dist = 0.0f;
                        D_L01_0028CB20[k].t = 0.0f;
                        D_L01_0028CB20[k].seg = rand_below_us(20);
                        D_L01_0028CB20[k].rate = rand_range_us(0.10000000149011612f, 0.30000001192092896f);
                        D_L01_0028CB20[k].speed = rand_range_us(0.10000000149011612f, 0.4000000059604645f);
                    }
                }
            }
            if (D_L01_0028CB20[k].part != 0) {
                vec_sub_ba(&d, &D_L01_0028E420[D_L01_0028CB20[k].ring - 1], &D_L01_0028E420[D_L01_0028CB20[k].ring]);
                len = vec_length_us(&d);
                D_L01_0028CB20[k].dist += D_L01_0028CB20[k].speed;
                ((struct SuckVortexPart *)D_L01_0028CB20[k].part)->unk_0A = 200;
                if (D_L01_0028CB20[k].dist > len) {
                    if (--D_L01_0028CB20[k].ring <= 0) {
                        particle_free_us(D_L01_0028CB20[k].part);
                        D_L01_0028CB20[k].part = 0;
                        D_L01_0028CB20[k].fast = 0;
                    } else {
                        D_L01_0028CB20[k].dist -= len;
                        vec_sub_ba(&d, &D_L01_0028E420[D_L01_0028CB20[k].ring - 1], &D_L01_0028E420[D_L01_0028CB20[k].ring]);
                        len = vec_length_us(&d);
                    }
                }
                if (D_L01_0028CB20[k].part != 0) {
                    t = D_L01_0028CB20[k].dist / len;
                    if (D_L01_0028CB20[k].ring == 2) {
                        ((struct SuckVortexPart *)D_L01_0028CB20[k].part)->unk_0A = 100;
                    } else if (D_L01_0028CB20[k].ring < 2) {
                        ((struct SuckVortexPart *)D_L01_0028CB20[k].part)->unk_0A = (1.0f - t) * 100.0f;
                        if (((struct SuckVortexPart *)D_L01_0028CB20[k].part)->unk_0A < 0x3D) {
                            ((struct SuckVortexPart *)D_L01_0028CB20[k].part)->unk_0A = 0x3C;
                        }
                    }
                    if (D_L01_0028CB20[k].ring == 1) {
                        vec_sub_ba(&e, pos, D_L01_0028CB20[k].part + 0x10);
                        vec_set_length_us(&e, &e, D_L01_0028CB20[k].speed);
                        vec_add_ba(D_L01_0028CB20[k].part + 0x10, D_L01_0028CB20[k].part + 0x10, &e);
                        ((struct SuckVortexPart *)D_L01_0028CB20[k].part)->unk_0C *= 0.949999988079071f;
                    } else {
                        vec_scale_us((vu0_q *)&d, (vu0_q *)&d, t);
                        vec_add_ba(D_L01_0028CB20[k].part + 0x10, &D_L01_0028E420[D_L01_0028CB20[k].ring], &d);
                        seg = D_L01_0028CB20[k].seg;
                        vec_sub_ba(&e, &suck_ring_points_us[D_L01_0028CB20[k].ring][seg], &D_L01_0028E420[D_L01_0028CB20[k].ring]);
                        vec_sub_ba(&axis, &suck_ring_points_us[D_L01_0028CB20[k].ring - 1][seg], &D_L01_0028E420[D_L01_0028CB20[k].ring - 1]);
                        math_lerp_vec4_us(&bend, &e, &axis, t);
                        seg = (seg + 19) % 20;
                        vec_sub_ba(&v100, &suck_ring_points_us[D_L01_0028CB20[k].ring][seg], &D_L01_0028E420[D_L01_0028CB20[k].ring]);
                        vec_sub_ba(&v110, &suck_ring_points_us[D_L01_0028CB20[k].ring - 1][seg], &D_L01_0028E420[D_L01_0028CB20[k].ring - 1]);
                        math_lerp_vec4_us(&frame[0], &v100, &v110, t);
                        math_lerp_vec4_us(&bend, &bend, &frame[0], D_L01_0028CB20[k].t);
                        D_L01_0028CB20[k].t += D_L01_0028CB20[k].rate;
                        if (D_L01_0028CB20[k].t >= 1.0f) {
                            D_L01_0028CB20[k].t -= 1.0f;
                            D_L01_0028CB20[k].seg = seg;
                        }
                        if (D_L01_0028CB20[k].fast != 0) {
                            vec_scale_us((vu0_q *)&bend, (vu0_q *)&bend, 2.0f);
                        }
                        vec_add_ba(D_L01_0028CB20[k].part + 0x10, D_L01_0028CB20[k].part + 0x10, &bend);
                    }
                }
            }
        }
    }
}
/* localdecomp:end func_L01_00363E98 */