#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_16.h"
#include "names/us/levels/shared.h"

/* NTSC-U Kerwan uses its regional particle offset and 60 Hz lifetime counts. */
/* localdecomp:start func_L16_003E5420 */
#include "vu0.h"
#include "structs/moby.h"

typedef struct {
    u8 pad0[0xC];
    f32 angle;
    vu0_v4 pos;
    s32 unk_20;
    s32 unk_24;
    s32 unk_28;
    s32 unk_2C;
    u8 pad30[0xB0 - 0x30];
} EnergyBallArc;

extern EnergyBallArc energy_ball_arcs_us[];

typedef struct {
    f32 unk_00;
    u8 pad4[0x14];
    f32 size;
    s32 first;
    u8 pad20[0x10];
    vu0_v4 drift;
} EnergyBallArcVars;

extern s32 energy_ball_surface_arc_params_us;
__asm__(".extern D_U_001DF5A0, 4");
extern s32 energy_ball_free_arc_params_us;
__asm__(".extern D_U_001DF5E0, 4");
extern f32 energy_ball_arc_reach_scale_us; __asm__(".extern D_U_001DF534, 4");
extern s32 energy_ball_arc_core_colour_us; __asm__(".extern D_U_001DF538, 4");
extern s32 energy_ball_arc_halo_colour_us; __asm__(".extern D_U_001DF53C, 4");
extern s32 energy_ball_small_arc_core_colour_us; __asm__(".extern D_U_001DF540, 4");
extern s32 energy_ball_small_arc_halo_colour_us; __asm__(".extern D_U_001DF544, 4");
extern s32 energy_ball_surface_strike_odds_us; __asm__(".extern D_U_001DF548, 4");
extern f32 energy_ball_arc_length_min_us; __asm__(".extern D_U_001DF550, 4");
extern f32 energy_ball_arc_length_max_us; __asm__(".extern D_U_001DF554, 4");
extern f32 energy_ball_missed_strike_length_bonus_us; __asm__(".extern D_U_001DF558, 4");
extern f32 energy_ball_arc_life_min_us; __asm__(".extern D_U_001DF55C, 4");
extern f32 energy_ball_arc_life_max_us; __asm__(".extern D_U_001DF560, 4");
extern s32 energy_ball_spark_count_us; __asm__(".extern D_U_001DF564, 4");
extern f32 energy_ball_spark_speed_min_us; __asm__(".extern D_U_001DF568, 4");
extern f32 energy_ball_spark_speed_max_us; __asm__(".extern D_U_001DF56C, 4");
extern f32 energy_ball_spark_rise_min_us; __asm__(".extern D_U_001DF570, 4");
extern f32 energy_ball_spark_rise_max_us; __asm__(".extern D_U_001DF574, 4");
extern f32 D_U_001DF578; __asm__(".extern D_U_001DF578, 4");
extern vu0_v4 coll_hit_point_us;

extern void fx_curve_wobble_init_us(void *, void *);
extern void curve_handles_wobble(void *, void *);
extern f32 angle_wrap_us(f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 rand_angle_us(void);
extern f32 rand_range_us(f32, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern s32 rand_below_us(s32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern f32 dist2_xy(void *, void *);
extern void math_lerp_vec4_us(void *, void *, void *, f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern u8 *particle_spawn_three_phase_us(void *, void *, void *, s32, s32, s32, s32, s32, s32);

/* Sets a horizontal vector from a yaw and a radius, with z cleared. */
static __inline__ void polar_003E7350(vu0_v4 *v, f32 ang, f32 r) {
    v->x = fast_cos_us(ang) * r;
    v->y = fast_sin_us(ang) * r;
    v->z = 0.0f;
}

/* Updates the energy ball's 32 lightning arcs. In the shockwave state they form a ring of the
   ball's radius; otherwise they move with the ball and, when they expire or stretch too far,
   restrike from its surface, sometimes hitting nearby geometry with sparks. */
void kerwan_energy_ball_arcs_update_us(u8 *self, void *vec, s32 init) {
    EnergyBallArcVars *st = (EnergyBallArcVars *)((struct Moby *)self)->pvar;
    vu0_v4 v;
    vu0_v4 w;
    vu0_v4 p;
    vu0_v4 c;
    s32 i, n, j, k, m, z, flag, fl;
    vu0_v4 *pp;
    vu0_v4 *src;
    f32 a, b, lim, dz;

    if (self[0x20] == 2) {
        if (init) {
            for (i = 0; i < 32; i = n) {
                n = i + 1;
                fx_curve_wobble_init_us(&energy_ball_arcs_us[st->first + i], &energy_ball_surface_arc_params_us);
                energy_ball_arcs_us[st->first + i].angle = angle_wrap_us((f32)i * 3.1415927f * 2.0f * 0.03125f);
                energy_ball_arcs_us[st->first + i].pos.w = angle_wrap_us((f32)n * 3.1415927f * 2.0f * 0.03125f);
            }
        }
        for (j = 0; j < 32; j++) {
            a = energy_ball_arcs_us[st->first + j].angle;
            b = energy_ball_arcs_us[st->first + j].pos.w;
            v.x = fast_cos_us(a) * st->size;
            v.y = fast_sin_us(a) * st->size;
            v.z = 0.0f;
            vec_add_ab(&energy_ball_arcs_us[st->first + j], &((struct Moby *)self)->position, &v);
            v.x = fast_cos_us(b) * st->size;
            v.y = fast_sin_us(b) * st->size;
            v.z = 0.0f;
            vec_add_ab(&energy_ball_arcs_us[st->first + j].pos, &((struct Moby *)self)->position, &v);
            energy_ball_arcs_us[st->first + j].angle = a;
            energy_ball_arcs_us[st->first + j].pos.w = b;
        }
    } else {
        lim = energy_ball_arc_reach_scale_us * st->size;
        lim = lim * lim;
        for (i = 0; i < 32; i++) {
            flag = 0;
            if (energy_ball_arcs_us[st->first + i].angle <= 0.0f) {
                vec_add_ab(&energy_ball_arcs_us[st->first + i], &energy_ball_arcs_us[st->first + i], vec);
                vec_add_ba(&energy_ball_arcs_us[st->first + i].pos, &energy_ball_arcs_us[st->first + i].pos, &st->drift);
                if (lim < dist2_xy(&energy_ball_arcs_us[st->first + i], &energy_ball_arcs_us[st->first + i].pos))
                    flag = 1;
            } else {
                vec_add_ab(&energy_ball_arcs_us[st->first + i], &energy_ball_arcs_us[st->first + i], vec);
                vec_add_ba(&energy_ball_arcs_us[st->first + i].pos, &energy_ball_arcs_us[st->first + i].pos, vec);
                energy_ball_arcs_us[st->first + i].angle -= 1.0f;
                if (energy_ball_arcs_us[st->first + i].angle <= 0.0f)
                    flag = 1;
            }
            if (init || flag) {
                b = rand_angle_us();
                a = rand_angle_us();
                dir_from_angles_us(&v, st->size * 0.5f * st->unk_00, b, a);
                vec_add_ab(&v, &v, &((struct Moby *)self)->position);
                dir_from_angles_us(&w, energy_ball_arc_reach_scale_us * st->size * st->unk_00, b, a);
                vec_add_ab(&w, &w, &v);
                z = rand_below_us(energy_ball_surface_strike_odds_us) == 0;
                if (z && coll_line_us(&v, &w, 0, 0, 0)) {
                    *(vu0_v4 *)&energy_ball_arcs_us[st->first + i] = v;
                    src = &coll_hit_point_us;
                    pp = &energy_ball_arcs_us[st->first + i].pos;
                    *pp = *src;
                    energy_ball_arcs_us[st->first + i].angle = 0.0f;
                    fx_curve_wobble_init_us(&energy_ball_arcs_us[st->first + i], &energy_ball_surface_arc_params_us);
                    for (k = 0; k < energy_ball_spark_count_us; k++) {

                        a = rand_angle_us();
                        b = rand_range_us(energy_ball_spark_speed_min_us, energy_ball_spark_speed_max_us);
                        polar_003E7350(&p, a, b);
                        p.z = rand_range_us(energy_ball_spark_rise_min_us, energy_ball_spark_rise_max_us);
                        p.w = D_U_001DF578;
                        dz = 0.072222225f;
                        c = p;
                        c.z -= dz;
                        particle_spawn_three_phase_us(&energy_ball_arcs_us[st->first + i].pos, &p, &c,
                                          colour_lerp_us(0x80081620, 0x80102540, rand_range_us(0.0f, 1.0f)),
                                          colour_lerp_us(0x60081620, 0x60102540, rand_range_us(0.0f, 1.0f)),
                                          10, 0x23, 7, 0x1003c);
                    }
                } else {
                    *(vu0_v4 *)&energy_ball_arcs_us[st->first + i] = v;
                    math_lerp_vec4_us(&energy_ball_arcs_us[st->first + i].pos, &v, &w, rand_range_us(energy_ball_arc_length_min_us, energy_ball_arc_length_max_us) + (z ? energy_ball_missed_strike_length_bonus_us : 0.0f));
                    energy_ball_arcs_us[st->first + i].angle = rand_range_us(energy_ball_arc_life_min_us, energy_ball_arc_life_max_us);
                    fx_curve_wobble_init_us(&energy_ball_arcs_us[st->first + i], &energy_ball_free_arc_params_us);
                }
                for (m = 0; m < 32; m++) {
                    if (st->size < 0.5f) {
                        energy_ball_arcs_us[st->first + i].unk_20 = energy_ball_small_arc_core_colour_us;
                        energy_ball_arcs_us[st->first + i].unk_24 = energy_ball_small_arc_core_colour_us;
                        energy_ball_arcs_us[st->first + i].unk_24 &= 0xFFFFFF;
                        energy_ball_arcs_us[st->first + i].unk_28 = energy_ball_small_arc_halo_colour_us;
                        energy_ball_arcs_us[st->first + i].unk_2C = energy_ball_small_arc_halo_colour_us;
                        energy_ball_arcs_us[st->first + i].unk_2C &= 0xFFFFFF;
                    } else {
                        energy_ball_arcs_us[st->first + i].unk_20 = energy_ball_arc_core_colour_us;
                        energy_ball_arcs_us[st->first + i].unk_24 = energy_ball_arc_core_colour_us;
                        energy_ball_arcs_us[st->first + i].unk_24 &= 0xFFFFFF;
                        energy_ball_arcs_us[st->first + i].unk_28 = energy_ball_arc_halo_colour_us;
                        energy_ball_arcs_us[st->first + i].unk_2C = energy_ball_arc_halo_colour_us;
                        energy_ball_arcs_us[st->first + i].unk_2C &= 0xFFFFFF;
                    }
                }
            }
        }
    }
    for (j = 0; j < 32; j++) {
        if (self[0x20] == 2 || energy_ball_arcs_us[st->first + j].angle <= 0.0f)
            curve_handles_wobble(&energy_ball_arcs_us[st->first + j], &energy_ball_surface_arc_params_us);
        else
            curve_handles_wobble(&energy_ball_arcs_us[st->first + j], &energy_ball_free_arc_params_us);
    }
}
/* localdecomp:end func_L16_003E5420 */
