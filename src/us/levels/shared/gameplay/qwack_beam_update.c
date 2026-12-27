#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/shared_gameplay_records.h"
#include "structs/hero.h"
#include "structs/gameplay_types.h"
#include "structs/globals_gameplay.h"
#include "structs/particle.h"
#include "structs/enemy.h"

/*
 * NTSC-U version of `qwack_beam_update` in src/levels/shared/gameplay/qwack_update.c: the
 * direction's length and the two timer reloads are used as they are, the four effects last 30
 * frames and the per-frame step is a 60th; PAL scales each for its 50 Hz frame (length x 1.2, (n *
 * 5 + 2) / 6, 25 frames, a 50th). The byte stored as a float is read as element 3 of its four-byte
 * word: a small-data name plus an offset is two instructions to the compiler, which keeps the load
 * out of the loop branch's delay slot as in the disc.
 */
/* localdecomp:start func_L01_0037E830 */
typedef struct {
    vu0_q pos;     /* 0x00 */
    u8 *target;         /* 0x10 */
    u8 pad_14[0x48 - 0x14];
    f32 yaw;            /* 0x48 */
    f32 pitch;          /* 0x4C */
} Vars;
extern f32 D_L01_001DDBC4_0037E830;
extern f32 D_L01_001E1E50_0037E830;
__asm__(".extern D_L01_001E1E50_0037E830, 16");
extern vu0_q qwack_beam_points_us[];
extern s32 qwack_pulse_spawn_timer_us;
extern u8 D_L01_001E1F00_0037E830[3] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E1F00_0037E830, 16");
extern vu0_q qwack_pulse_directions_us[3] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E1E90, 48");
__asm__(".extern D_L01_001DDBC4_0037E830, 4");
__asm__(".extern D_L01_001E1F04, 16");
extern f32 D_L01_001E1EF0_0037E830[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E1EF0_0037E830, 12");
extern f32 D_L01_001E1ED0_0037E830[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E1ED0_0037E830, 12");
extern vu0_q D_L01_001E1E60_0037E830[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E1E60_0037E830, 48");
extern s32 D_L01_001E1EC0_0037E830[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E1EC0_0037E830, 12");
extern f32 D_L01_001E1EE0_0037E830[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E1EE0_0037E830, 12");
extern f32 D_L01_001E1E54_0037E830;
__asm__(".extern D_L01_001E1E54_0037E830, 16");
extern s8 D_L01_001DDC70_0037E830[4];
extern vu0_q qwack_beam_spiral_path_a_us[];
extern vu0_q qwack_beam_spiral_path_b_us[];
extern vu0_q qwack_beam_tube_rings_us[][20];
extern struct CollResult D_L01_001EAA80_0037E830;
extern struct Hero D_001A4BE0_0037E830;
extern struct WeaponRow weapon_table_l01_us[];
extern u8 item_weapon_rows_us[];
extern u8 hero_gravity_down_us[];
extern u8 *particle_type_textures_us[];
extern u8 zero_vector_us_l01[8];
extern f32 D_L01_001DDC00_0037E830, qwack_beam_spiral_turn_speed_us, D_L01_001DDC0C_0037E830, D_L01_001DDC14_0037E830, D_L01_001DDC18_0037E830, D_L01_001DDC1C_0037E830;
extern f32 D_L01_001DDC3C_0037E830, D_L01_001DDC40_0037E830, D_L01_001DDC44_0037E830, D_L01_001DDC4C_0037E830, D_L01_001DDC50_0037E830, D_L01_001DDC58_0037E830;
extern f32 qwack_pulse_end_size_us, D_L01_001DDC6C_0037E830, qwack_pulse_alpha_fade_us;
extern s32 D_L01_001DDC04_0037E830, D_L01_001DDC54_0037E830, D_L01_001DDC5C_0037E830, D_L01_001DDC60_0037E830;


__asm__(".extern D_L01_001DDC00_0037E830, 4");
__asm__(".extern D_L01_001DDC04_0037E830, 4");
__asm__(".extern D_L01_001DDC08, 4");
__asm__(".extern D_L01_001DDC0C_0037E830, 4");
__asm__(".extern D_L01_001DDC14_0037E830, 4");
__asm__(".extern D_L01_001DDC18_0037E830, 4");
__asm__(".extern D_L01_001DDC1C_0037E830, 4");
__asm__(".extern D_L01_001DDC3C_0037E830, 4");
__asm__(".extern D_L01_001DDC40_0037E830, 4");
__asm__(".extern D_L01_001DDC44_0037E830, 4");
__asm__(".extern D_L01_001DDC4C_0037E830, 4");
__asm__(".extern D_L01_001DDC50_0037E830, 4");
__asm__(".extern D_L01_001DDC54_0037E830, 4");
__asm__(".extern D_L01_001DDC58_0037E830, 4");
__asm__(".extern D_L01_001DDC5C_0037E830, 4");
__asm__(".extern D_L01_001DDC60_0037E830, 4");
__asm__(".extern D_L01_001DDC68, 4");
__asm__(".extern D_L01_001DDC6C_0037E830, 4");
__asm__(".extern D_L01_001DDC78, 4");


/* Stores a vector register to memory. */
static __inline__ void vst_0037F948(void *d, vu0_q r) {
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)d) : "j"(r));
}
/* d = a + b on x, y and z, loading a first. */
static __inline__ void vadd_ab_0037F948(void *d, void *a, void *b) {
    vu0_q qa, qb, qr;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    vst_0037F948(d, qr);
}
/* d = a + b on x, y and z, loading b first. */
static __inline__ void vadd_ba_0037F948(void *d, void *a, void *b) {
    vu0_q qa, qb, qr;
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    vst_0037F948(d, qr);
}
/* Stores qa - qb (x, y and z) to d. */
static __inline__ void vsubst_0037F948(void *d, vu0_q qa, vu0_q qb) {
    vu0_q qr;
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    vst_0037F948(d, qr);
}
/* d = a - b on x, y and z, loading a first. */
static __inline__ void vsub_ab_0037F948(void *d, void *a, void *b) {
    vu0_q qa, qb;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    vsubst_0037F948(d, qa, qb);
}
/* d = a - b on x, y and z, loading b first. */
static __inline__ void vsub_ba_0037F948(void *d, void *a, void *b) {
    vu0_q qa, qb;
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)b));
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)a));
    vsubst_0037F948(d, qa, qb);
}
/* Returns the current weapon table row of item 0x8F, the Qwack-O-Ray. */
static __inline__ u8 weapon_0037F948(void) {
    return item_weapon_rows_us[0x8F];
}
/* Returns the level of the Qwack-O-Ray's current row. */
static __inline__ u8 level_0037F948(void) {
    return (weapon_table_l01_us + weapon_0037F948())->level;
}
/* Updates the Qwack-O-Ray beam for one frame: finds where it ends (the locked target, or the
   first thing in the way), bends its 12 points towards that end, builds the three spiral paths
   round them, spawns sparks and runs the pulses traveling along it. */
void qwack_beam_update_us(void *obj) {
    extern void qwack_beam_reset(u8 *);
    extern void qwack_beam_draw_us(u8 *);
    extern f32 angle_wrap(f32);
    extern void vec_set_length_us(void *, void *, f32);
    extern void fe_func_0038CE20(void *, void *, f32);
    extern f32 *moby_damage_record_us(void *);
    extern void fe_func_00382760(void *, f32, f32, f32);
    extern s32 coll_line_us(void *, void *, s32, void *, s32);
    extern f32 fe_func_0038CE68(void *, void *);
    extern f32 vec_length_us(void *);
    extern void vec_copy_unless_flag(void *, void *);
    extern void fe_func_0038CDF8(void *, void *, void *, f32);
    extern void fe_func_0038CE90(void *, void *, void *);
    extern void vec_rotate_axis_us(void *, void *, void *, f32);
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    extern void vec4_transform_us(void *, void *, void *);
    extern void draw_callback_add(void *, void *);
    extern f32 rand_range_us(f32, f32);
    extern s32 fe_func_00382468(s32);
    extern f32 rand_range_signed_us(f32, f32);
    extern struct Particle *particle_spawn_sparkle(void *, s32, f32, f32, u32, s32, s32, void *, f32, s32);
    extern struct Particle *particle_spawn_homing_spark(void *, s32, f32, f32, s32, s32, s32, void *, u8 *);
    extern s32 fe_func_0038CAD0(void *);
    vu0_v4 bend;
    vu0_v4 seg;
    vu0_v4 up;
    vu0_v4 end;
    vu0_v4 tmp;
    u8 *hits[128];
    vu0_v4 dir;
    vu0_v4 a;
    struct Moby *self = obj;
    Vars *vars = self->pvar;
    struct DamageRecord *rec;
    f32 dist;
    f32 size;
    s32 n;
    s32 tries;
    s32 i;
    s32 j;
    s32 k;
    s32 q;
    s32 sgn;
    s32 c0;
    s32 c1;
    struct Particle *p;

    up.x = 0.0f;
    up.w = 1.0f;
    qwack_beam_reset(self);
    D_L01_001E1E54_0037E830 = angle_wrap(D_L01_001E1E54_0037E830 + qwack_beam_spiral_turn_speed_us);
    vec_set_length_us(&bend, &self->matrix[1], -D_L01_001E1E50_0037E830);
    if (vars->target != 0 && (rec = moby_damage_record_us(vars->target)) != 0) {
        fe_func_0038CE20(&tmp, vars->target + 0xE0, rec->aim_height);
        vadd_ba_0037F948(&end, vars->target + 0x10, &tmp);
    } else {
        fe_func_00382760(&end, D_L01_001DDBC4_0037E830, vars->yaw, vars->pitch);
        vadd_ab_0037F948(&end, &end, vars);
    }
    n = 0;
    dist = D_L01_001DDBC4_0037E830;
    tries = 0;
    if (vars->target == 0) {
        *(vu0_q *)&tmp = *(vu0_q *)vars;
        while (coll_line_us(&tmp, &end, 20, D_001A4BE0_0037E830.body_moby, 0) != 0 && ++tries < 7) {
            struct Moby *m = D_L01_001EAA80_0037E830.moby;
            vu0_v4 b;
            f32 d;

            if (m != 0 && (m->oclass == 0x1BC3 || m->oclass == 0x189B)) {
                hits[n++] = m;
                m->collision = 0;
                if (n < 128) {
                    *(vu0_q *)&tmp = *(vu0_q *)&D_L01_001EAA80_0037E830.pos;
                    continue;
                }
            }
            vec_sub_ba(&dir, vars, &*(vu0_q *)&D_L01_001EAA80_0037E830.pos);
            d = fe_func_0038CE68(&D_001A4BE0_0037E830.body_moby->matrix[2], &dir);
            fe_func_0038CE20(&a, &D_001A4BE0_0037E830.body_moby->matrix[2], d);
            vec_sub_ab(&b, &dir, &a);
            dist = vec_length_us(&b);
            break;
        }
        {
            s32 h;

            for (h = 0; h < n; h++) {
                ((struct QwackBeamHits *)hits[h])->unk_98 = ((QwackBeamHitsUnk24 *)((struct QwackBeamHits *)hits[h])->unk_24)->unk_10;
            }
        }
    } else {
        f32 d;

        vec_sub_ba(&tmp, vars, vars->target + 0x10);
        d = fe_func_0038CE68(&D_001A4BE0_0037E830.body_moby->matrix[2], &tmp);
        fe_func_0038CE20(&dir, &D_001A4BE0_0037E830.body_moby->matrix[2], d);
        vec_sub_ab(&a, &tmp, &dir);
        dist = vec_length_us(&a);
    }
    D_L01_001E1E50_0037E830 = dist * D_L01_001DDC00_0037E830;
    qwack_beam_points_us[0] = *(vu0_q *)vars;
    qwack_beam_spiral_path_a_us[0] = *(vu0_q *)vars;
    qwack_beam_spiral_path_b_us[0] = *(vu0_q *)vars;
    for (i = 1; i < 12; i++) {
        {
        vu0_v4 b;
        vu0_v4 mat[4];
        f32 t;
        f32 s;
        f32 len;
        f32 r;
        f32 ang;

        vec_copy_unless_flag(&qwack_beam_points_us[i], &qwack_beam_points_us[i]);
        t = (f32)i * D_L01_001DDC00_0037E830;
        s = 0.9f + (0.4f - 0.9f) * t;
        vec_sub_ab(&seg, &qwack_beam_points_us[i], qwack_beam_points_us + i - 1);
        if (i > D_L01_001DDC04_0037E830 && vars->target != 0) {
            vec_sub_ab(&tmp, vars->target + 0x10, &qwack_beam_points_us[i]);
            vec_set_length_us(&tmp, &tmp, D_L01_001E1E50_0037E830);
            fe_func_0038CDF8(&bend, &bend, &tmp, 0.2f);
        }
        fe_func_0038CDF8(&tmp, &seg, &bend, s);
        len = vec_length_us(&tmp);
        if (len == 0.0f) {
            qwack_beam_points_us[i] = *(qwack_beam_points_us + i - 1);
        } else {
            fe_func_0038CE20(&tmp, &tmp, D_L01_001E1E50_0037E830 / len);
            vec_add_ba(&qwack_beam_points_us[i], qwack_beam_points_us + i - 1, &tmp);
        }
        vec_sub_ab(&dir, &qwack_beam_points_us[i], qwack_beam_points_us + i - 1);
        fe_func_0038CE90(&a, &dir, hero_gravity_down_us);
        vec_set_length_us(&a, &a, D_L01_001DDC18_0037E830 + (D_L01_001DDC1C_0037E830 - D_L01_001DDC18_0037E830) * t);
        for (j = 0; j < 20; j++) {
            vec_rotate_axis_us(&b, &a, &dir, (f32)j * D_L01_001DDC14_0037E830);
            vec_add_ab(&qwack_beam_tube_rings_us[i][j], &b, &qwack_beam_points_us[i]);
        }
        *(vu0_q *)&mat[3] = qwack_beam_points_us[i];
        vec_set_length_us(&mat[0], &dir, 1.0f);
        vec_set_length_us(&mat[1], &a, 1.0f);
        fe_func_0038CE90(&mat[2], &mat[1], &mat[0]);
        r = D_L01_001DDC3C_0037E830 + (D_L01_001DDC40_0037E830 - D_L01_001DDC3C_0037E830) * t;
        ang = angle_wrap(D_L01_001E1E54_0037E830 + D_L01_001DDC0C_0037E830 * (f32)i);
        up.y = r * fast_sin_us(ang);
        up.z = r * fast_cos_us(ang);
        vec4_transform_us(&qwack_beam_spiral_path_a_us[i], &up, mat);
        up.z = -up.z;
        vec4_transform_us(&qwack_beam_spiral_path_b_us[i], &up, mat);
        }
    }
    draw_callback_add(qwack_beam_draw_us, self);
    size = rand_range_us(0.1f, 1.7f);
    c0 = 0x7F7F1010;
    c1 = 0x7FFF4F10;
    sgn = fe_func_00382468(2);
    if (sgn == 0) {
        sgn--;
    }
    if (level_0037F948() >= 4) {
        c0 = 0x7F10107F;
        c1 = 0x7F104FFF;
    }
    if (fe_func_00382468(2) == 0) {
        *(vu0_q *)&tmp = *(qwack_beam_spiral_path_a_us + 11);
        p = particle_spawn_sparkle(&tmp, 30, size * 0.1f, size, c0, 0, sgn, zero_vector_us_l01, 0.003f, 1);
        if (p != 0) {
            p->texture = particle_type_textures_us[97][7];
        }
        sgn = -sgn;
        p = particle_spawn_sparkle(&tmp, 30, size * 0.07f, size * 0.7f, 0x7F7F7F7F, 1, sgn, zero_vector_us_l01, 0.003f, 1);
        if (p != 0) {
            p->texture = particle_type_textures_us[97][7];
        }
    }
    if (fe_func_00382468(2) == 0) {
        *(vu0_q *)&tmp = *(qwack_beam_spiral_path_b_us + 11);
        p = particle_spawn_sparkle(&tmp, 30, size * 0.1f, size, c1, 0, sgn, zero_vector_us_l01, 0.003f, 1);
        if (p != 0) {
            p->texture = particle_type_textures_us[97][7];
        }
        sgn = -sgn;
        p = particle_spawn_sparkle(&tmp, 30, size * 0.07f, size * 0.7f, 0x7F7F7F7F, 1, sgn, zero_vector_us_l01, 0.003f, 1);
        if (p != 0) {
            p->texture = particle_type_textures_us[97][7];
        }
    }
    vec_sub_ab(&dir, &qwack_beam_points_us[1], &qwack_beam_points_us[0]);
    vec_set_length_us(&dir, &dir, D_L01_001DDC44_0037E830);
    if (fe_func_00382468(2) == 0) {
        s32 k0;
        s32 k1;
        s32 k2;
        s32 k3;
        s32 k4;
        s32 sel;
        s32 cnt;
        f32 r1;

        vec_set_length_us(&a, &self->matrix[1], D_L01_001DDC50_0037E830);
        vec_add_ab(&tmp, &qwack_beam_points_us[0], &a);
        k0 = 0x7FFF7F30;
        k1 = 0x7FFF6400;
        k2 = 0x7FFF2020;
        k3 = 0x7FFF7F00;
        k4 = 0x7FFF2020;
        if (level_0037F948() >= 4) {
            k0 = 0x7F307FFF;
            k1 = 0x7F0064FF;
            k2 = 0x7F2020FF;
            k3 = 0x7F4080FF;
            k4 = 0x7F204080;
        }
        {
            s32 cols[5] = {k0, k1, k2, k3, k4};
            vu0_v4 d;
            vu0_v4 e;

            sel = cols[fe_func_00382468(5)];
            r1 = rand_range_signed_us(0.0f, D_L01_001DDC4C_0037E830);
            vec_rotate_axis_us(&d, &dir, hero_gravity_down_us, rand_range_signed_us(0.0f, D_L01_001DDC4C_0037E830));
            fe_func_0038CE90(&e, &dir, hero_gravity_down_us);
            vec_rotate_axis_us(&d, &d, &e, r1);
            cnt = (s32)(dist * 1.2f / D_L01_001DDC44_0037E830);
            if (vars->target != 0) {
                cnt *= 3;
            }
            p = particle_spawn_homing_spark(&tmp, cnt, size * 0.1f, size, sel, 0, sgn, &d, vars->target);
            if (p != 0) {
                p->texture = particle_type_textures_us[97][6];
            }
            p = particle_spawn_homing_spark(&tmp, cnt, size * 0.07f, size * 0.7f, 0x7F7F7F7F, 1, -sgn, &d, vars->target);
            if (p != 0) {
                p->texture = particle_type_textures_us[97][6];
            }
        }
    }
    if (fe_func_0038CAD0(&qwack_pulse_spawn_timer_us) != 0) {
        qwack_pulse_spawn_timer_us = D_L01_001DDC54_0037E830;
        for (k = 0; k < 3; k++) {
            if (D_L01_001E1F00_0037E830[k] == 0) {
                D_L01_001E1F00_0037E830[k] = 1;
                D_L01_001E1EC0_0037E830[k] = D_L01_001DDC5C_0037E830;
                D_L01_001E1EE0_0037E830[k] = 0.0f;
                D_L01_001E1EF0_0037E830[k] = D_L01_001DDC6C_0037E830;
                D_L01_001E1ED0_0037E830[k] = (f32)D_L01_001DDC70_0037E830[3];
                D_L01_001E1E60_0037E830[k] = *(vu0_q *)vars;
                vec_sub_ba(&a, &qwack_beam_points_us[1], &qwack_beam_points_us[0]);
                vec_set_length_us(&qwack_pulse_directions_us[k], &a, 1.0f);
                break;
            }
        }
    }
    for (q = 0; q < 3; q++) {
        if (D_L01_001E1F00_0037E830[q] != 0) {
            if (fe_func_0038CAD0(&D_L01_001E1EC0_0037E830[q]) != 0) {
                D_L01_001E1F00_0037E830[q] = 0;
            } else {
                vu0_v4 b;
                f32 step;
                f32 frac;
                f32 rem;
                f32 len;
                s32 at;

                if (D_L01_001E1EC0_0037E830[q] < D_L01_001DDC60_0037E830) {
                    D_L01_001E1ED0_0037E830[q] -= qwack_pulse_alpha_fade_us;
                }
                step = D_L01_001DDC58_0037E830 * 0.0166666675f;
                D_L01_001E1EE0_0037E830[q] += step;
                frac = D_L01_001E1EE0_0037E830[q] / D_L01_001DDBC4_0037E830;
                if (frac > 1.0f) {
                    frac = 1.0f;
                }
                D_L01_001E1EF0_0037E830[q] = D_L01_001DDC6C_0037E830 + (qwack_pulse_end_size_us - D_L01_001DDC6C_0037E830) * frac;
                if (D_L01_001E1EE0_0037E830[q] >= D_L01_001DDBC4_0037E830) {
                    fe_func_0038CE20(&a, &qwack_pulse_directions_us[q], step);
                    vec_add_ab(&D_L01_001E1E60_0037E830[q], &D_L01_001E1E60_0037E830[q], &a);
                } else {
                    at = (s32)(D_L01_001E1EE0_0037E830[q] / D_L01_001E1E50_0037E830);
                    rem = D_L01_001E1EE0_0037E830[q] - (f32)at * D_L01_001E1E50_0037E830;
                    D_L01_001E1E60_0037E830[q] = qwack_beam_points_us[at];
                    if (at == 11) {
                        vsub_ab_0037F948(&a, &qwack_beam_points_us[11], &qwack_beam_points_us[10]);
                    } else {
                        vsub_ba_0037F948(&a, qwack_beam_points_us + at + 1, &qwack_beam_points_us[at]);
                    }
                    len = vec_length_us(&a);
                    if (len != 0.0f) {
                        len = 1.0f / len;
                        fe_func_0038CE20(&b, &a, rem * len);
                        vec_add_ba(&D_L01_001E1E60_0037E830[q], &D_L01_001E1E60_0037E830[q], &b);
                        vec_set_length_us(&b, &a, len);
                        fe_func_0038CDF8(&qwack_pulse_directions_us[q], &qwack_pulse_directions_us[q], &b, 0.1f);
                        vec_set_length_us(&qwack_pulse_directions_us[q], &qwack_pulse_directions_us[q], 1.0f);
                    }
                }
            }
        }
    }
}
/* localdecomp:end func_L01_0037E830 */
