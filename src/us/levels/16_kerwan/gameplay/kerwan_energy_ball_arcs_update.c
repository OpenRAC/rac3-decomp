#include "common.h"
#include "names/us/levels/level_16.h"
#include "names/us/levels/shared.h"

/* NTSC-U Kerwan uses its regional particle offset and 60 Hz lifetime counts. */
/* localdecomp:start func_L16_003E5420 */
#include "vu0.h"

typedef struct {
    u8 pad0[0xC];
    f32 f0C;
    vu0_v4 pos;
    s32 c20;
    s32 c24;
    s32 c28;
    s32 c2C;
    u8 pad30[0xB0 - 0x30];
} EnergyBallArc;

extern EnergyBallArc energy_ball_arcs_us[];

typedef struct {
    f32 f0;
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
extern f32 func_00389410(f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern f32 func_0037E2A8(void);
extern f32 func_0037E250(f32, f32);
extern void func_0037E4B8(void *, f32, f32, f32);
extern s32 func_0037E1D8(s32);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern f32 dist2_xy(void *, void *);
extern void func_003BEB58(void *, void *, void *, f32);
extern s32 func_003894A0(s32, s32, f32);
extern u8 *particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);

static __inline__ void polar_003E7350(vu0_v4 *v, f32 ang, f32 r) {
    v->x = func_00388960(ang) * r;
    v->y = func_00388978(ang) * r;
    v->z = 0.0f;
}

void kerwan_energy_ball_arcs_update(u8 *self, void *vec, s32 init) {
    EnergyBallArcVars *st = *(EnergyBallArcVars **)(self + 0x68);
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
                energy_ball_arcs_us[st->first + i].f0C = func_00389410((f32)i * 3.1415927f * 2.0f * 0.03125f);
                energy_ball_arcs_us[st->first + i].pos.w = func_00389410((f32)n * 3.1415927f * 2.0f * 0.03125f);
            }
        }
        for (j = 0; j < 32; j++) {
            a = energy_ball_arcs_us[st->first + j].f0C;
            b = energy_ball_arcs_us[st->first + j].pos.w;
            v.x = func_00388960(a) * st->size;
            v.y = func_00388978(a) * st->size;
            v.z = 0.0f;
            vec_add_ab(&energy_ball_arcs_us[st->first + j], self + 0x10, &v);
            v.x = func_00388960(b) * st->size;
            v.y = func_00388978(b) * st->size;
            v.z = 0.0f;
            vec_add_ab(&energy_ball_arcs_us[st->first + j].pos, self + 0x10, &v);
            energy_ball_arcs_us[st->first + j].f0C = a;
            energy_ball_arcs_us[st->first + j].pos.w = b;
        }
    } else {
        lim = energy_ball_arc_reach_scale_us * st->size;
        lim = lim * lim;
        for (i = 0; i < 32; i++) {
            flag = 0;
            if (energy_ball_arcs_us[st->first + i].f0C <= 0.0f) {
                vec_add_ab(&energy_ball_arcs_us[st->first + i], &energy_ball_arcs_us[st->first + i], vec);
                vec_add_ba(&energy_ball_arcs_us[st->first + i].pos, &energy_ball_arcs_us[st->first + i].pos, (u8 *)st + 0x30);
                if (lim < dist2_xy(&energy_ball_arcs_us[st->first + i], &energy_ball_arcs_us[st->first + i].pos))
                    flag = 1;
            } else {
                vec_add_ab(&energy_ball_arcs_us[st->first + i], &energy_ball_arcs_us[st->first + i], vec);
                vec_add_ba(&energy_ball_arcs_us[st->first + i].pos, &energy_ball_arcs_us[st->first + i].pos, vec);
                energy_ball_arcs_us[st->first + i].f0C -= 1.0f;
                if (energy_ball_arcs_us[st->first + i].f0C <= 0.0f)
                    flag = 1;
            }
            if (init || flag) {
                b = func_0037E2A8();
                a = func_0037E2A8();
                func_0037E4B8(&v, st->size * 0.5f * st->f0, b, a);
                vec_add_ab(&v, &v, self + 0x10);
                func_0037E4B8(&w, energy_ball_arc_reach_scale_us * st->size * st->f0, b, a);
                vec_add_ab(&w, &w, &v);
                z = func_0037E1D8(energy_ball_surface_strike_odds_us) == 0;
                if (z && func_003CE740(&v, &w, 0, 0, 0)) {
                    *(vu0_v4 *)&energy_ball_arcs_us[st->first + i] = v;
                    src = &coll_hit_point_us;
                    pp = &energy_ball_arcs_us[st->first + i].pos;
                    *pp = *src;
                    energy_ball_arcs_us[st->first + i].f0C = 0.0f;
                    fx_curve_wobble_init_us(&energy_ball_arcs_us[st->first + i], &energy_ball_surface_arc_params_us);
                    for (k = 0; k < energy_ball_spark_count_us; k++) {

                        a = func_0037E2A8();
                        b = func_0037E250(energy_ball_spark_speed_min_us, energy_ball_spark_speed_max_us);
                        polar_003E7350(&p, a, b);
                        p.z = func_0037E250(energy_ball_spark_rise_min_us, energy_ball_spark_rise_max_us);
                        p.w = D_U_001DF578;
                        dz = 0.072222225f;
                        c = p;
                        c.z -= dz;
                        particle_spawn_three_phase(&energy_ball_arcs_us[st->first + i].pos, &p, &c,
                                          func_003894A0(0x80081620, 0x80102540, func_0037E250(0.0f, 1.0f)),
                                          func_003894A0(0x60081620, 0x60102540, func_0037E250(0.0f, 1.0f)),
                                          10, 0x23, 7, 0x1003c);
                    }
                } else {
                    *(vu0_v4 *)&energy_ball_arcs_us[st->first + i] = v;
                    func_003BEB58(&energy_ball_arcs_us[st->first + i].pos, &v, &w, func_0037E250(energy_ball_arc_length_min_us, energy_ball_arc_length_max_us) + (z ? energy_ball_missed_strike_length_bonus_us : 0.0f));
                    energy_ball_arcs_us[st->first + i].f0C = func_0037E250(energy_ball_arc_life_min_us, energy_ball_arc_life_max_us);
                    fx_curve_wobble_init_us(&energy_ball_arcs_us[st->first + i], &energy_ball_free_arc_params_us);
                }
                for (m = 0; m < 32; m++) {
                    if (st->size < 0.5f) {
                        energy_ball_arcs_us[st->first + i].c20 = energy_ball_small_arc_core_colour_us;
                        energy_ball_arcs_us[st->first + i].c24 = energy_ball_small_arc_core_colour_us;
                        energy_ball_arcs_us[st->first + i].c24 &= 0xFFFFFF;
                        energy_ball_arcs_us[st->first + i].c28 = energy_ball_small_arc_halo_colour_us;
                        energy_ball_arcs_us[st->first + i].c2C = energy_ball_small_arc_halo_colour_us;
                        energy_ball_arcs_us[st->first + i].c2C &= 0xFFFFFF;
                    } else {
                        energy_ball_arcs_us[st->first + i].c20 = energy_ball_arc_core_colour_us;
                        energy_ball_arcs_us[st->first + i].c24 = energy_ball_arc_core_colour_us;
                        energy_ball_arcs_us[st->first + i].c24 &= 0xFFFFFF;
                        energy_ball_arcs_us[st->first + i].c28 = energy_ball_arc_halo_colour_us;
                        energy_ball_arcs_us[st->first + i].c2C = energy_ball_arc_halo_colour_us;
                        energy_ball_arcs_us[st->first + i].c2C &= 0xFFFFFF;
                    }
                }
            }
        }
    }
    for (j = 0; j < 32; j++) {
        if (self[0x20] == 2 || energy_ball_arcs_us[st->first + j].f0C <= 0.0f)
            curve_handles_wobble(&energy_ball_arcs_us[st->first + j], &energy_ball_surface_arc_params_us);
        else
            curve_handles_wobble(&energy_ball_arcs_us[st->first + j], &energy_ball_free_arc_params_us);
    }
}
/* localdecomp:end func_L16_003E5420 */
