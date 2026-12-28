#include "common.h"
#include "names/levels/data_16.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L16_003E7350 */
#include "vu0.h"
#include "structs/moby.h"

typedef struct {
    u8 pad0[0xC];
    f32 angle_a;
    vu0_v4 pos;
    s32 unk_20;
    s32 unk_24;
    s32 unk_28;
    s32 unk_2C;
    u8 pad30[0xB0 - 0x30];
} EnergyBallArc;

extern EnergyBallArc energy_ball_arcs[];

typedef struct {
    f32 unk_00;
    u8 pad4[0x14];
    f32 size;
    s32 first;
    u8 pad20[0x10];
    vu0_v4 drift;
} EnergyBallArcVars;

extern s32 energy_ball_surface_arc_params;
__asm__(".extern D_L16_001DF560, 4");
extern s32 energy_ball_free_arc_params;
__asm__(".extern D_L16_001DF5A0, 4");
extern f32 energy_ball_arc_reach_scale; __asm__(".extern D_L16_001DF4F4, 4");
extern s32 energy_ball_arc_core_colour; __asm__(".extern D_L16_001DF4F8, 4");
extern s32 energy_ball_arc_halo_colour; __asm__(".extern D_L16_001DF4FC, 4");
extern s32 energy_ball_small_arc_core_colour; __asm__(".extern D_L16_001DF500, 4");
extern s32 energy_ball_small_arc_halo_colour; __asm__(".extern D_L16_001DF504, 4");
extern s32 energy_ball_surface_strike_odds; __asm__(".extern D_L16_001DF508, 4");
extern f32 energy_ball_arc_length_min; __asm__(".extern D_L16_001DF510, 4");
extern f32 energy_ball_arc_length_max; __asm__(".extern D_L16_001DF514, 4");
extern f32 energy_ball_missed_strike_length_bonus; __asm__(".extern D_L16_001DF518, 4");
extern f32 energy_ball_arc_life_min; __asm__(".extern D_L16_001DF51C, 4");
extern f32 energy_ball_arc_life_max; __asm__(".extern D_L16_001DF520, 4");
extern s32 energy_ball_spark_count; __asm__(".extern D_L16_001DF524, 4");
extern f32 energy_ball_spark_speed_min; __asm__(".extern D_L16_001DF528, 4");
extern f32 energy_ball_spark_speed_max; __asm__(".extern D_L16_001DF52C, 4");
extern f32 energy_ball_spark_rise_min; __asm__(".extern D_L16_001DF530, 4");
extern f32 energy_ball_spark_rise_max; __asm__(".extern D_L16_001DF534, 4");
extern f32 D_L16_001DF538; __asm__(".extern D_L16_001DF538, 4");
extern vu0_v4 coll_hit_point;

extern void fx_curve_wobble_init(void *, void *);
extern void curve_handles_wobble(void *, void *);
extern f32 angle_wrap_front(f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern s32 rand_below(s32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 dist2_xy(void *, void *);
extern void math_lerp_vec4(void *, void *, void *, f32);
extern s32 colour_lerp(s32, s32, f32);
extern u8 *particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);

/* Sets a horizontal vector from a yaw and a radius, with z cleared. */
static __inline__ void polar_003E7350(vu0_v4 *out, f32 yaw, f32 radius) {
    out->x = fast_cos(yaw) * radius;
    out->y = fast_sin(yaw) * radius;
    out->z = 0.0f;
}

/* Updates the energy ball's 32 lightning arcs. In the shockwave state they form a ring of the
   ball's radius; otherwise they move with the ball and, when they expire or stretch too far,
   restrike from its surface, sometimes hitting nearby geometry with sparks. */
void kerwan_energy_ball_arcs_update(u8 *ball, void *delta, s32 init) {
    EnergyBallArcVars *pvars = (EnergyBallArcVars *)((struct Moby *)ball)->pvar;
    vu0_v4 from;
    vu0_v4 to;
    vu0_v4 spark_velocity;
    vu0_v4 spark_end;
    s32 i, n, j, k, m, try_surface, respawn, fl;
    vu0_v4 *pp;
    vu0_v4 *src;
    f32 angle_a, angle_b, max_len_sq, dz;

    if (ball[0x20] == 2) {
        if (init) {
            for (i = 0; i < 32; i = n) {
                n = i + 1;
                fx_curve_wobble_init(&energy_ball_arcs[pvars->first + i], &energy_ball_surface_arc_params);
                energy_ball_arcs[pvars->first + i].angle_a = angle_wrap_front((f32)i * 3.1415927f * 2.0f * 0.03125f);
                energy_ball_arcs[pvars->first + i].pos.w = angle_wrap_front((f32)n * 3.1415927f * 2.0f * 0.03125f);
            }
        }
        for (j = 0; j < 32; j++) {
            angle_a = energy_ball_arcs[pvars->first + j].angle_a;
            angle_b = energy_ball_arcs[pvars->first + j].pos.w;
            from.x = fast_cos(angle_a) * pvars->size;
            from.y = fast_sin(angle_a) * pvars->size;
            from.z = 0.0f;
            vec_add_ab(&energy_ball_arcs[pvars->first + j], &((struct Moby *)ball)->position, &from);
            from.x = fast_cos(angle_b) * pvars->size;
            from.y = fast_sin(angle_b) * pvars->size;
            from.z = 0.0f;
            vec_add_ab(&energy_ball_arcs[pvars->first + j].pos, &((struct Moby *)ball)->position, &from);
            energy_ball_arcs[pvars->first + j].angle_a = angle_a;
            energy_ball_arcs[pvars->first + j].pos.w = angle_b;
        }
    } else {
        max_len_sq = energy_ball_arc_reach_scale * pvars->size;
        max_len_sq = max_len_sq * max_len_sq;
        for (i = 0; i < 32; i++) {
            respawn = 0;
            if (energy_ball_arcs[pvars->first + i].angle_a <= 0.0f) {
                vec_add_ab(&energy_ball_arcs[pvars->first + i], &energy_ball_arcs[pvars->first + i], delta);
                vec_add_ba(&energy_ball_arcs[pvars->first + i].pos, &energy_ball_arcs[pvars->first + i].pos, &pvars->drift);
                if (max_len_sq < dist2_xy(&energy_ball_arcs[pvars->first + i], &energy_ball_arcs[pvars->first + i].pos))
                    respawn = 1;
            } else {
                vec_add_ab(&energy_ball_arcs[pvars->first + i], &energy_ball_arcs[pvars->first + i], delta);
                vec_add_ba(&energy_ball_arcs[pvars->first + i].pos, &energy_ball_arcs[pvars->first + i].pos, delta);
                energy_ball_arcs[pvars->first + i].angle_a -= 1.0f;
                if (energy_ball_arcs[pvars->first + i].angle_a <= 0.0f)
                    respawn = 1;
            }
            if (init || respawn) {
                angle_b = rand_angle();
                angle_a = rand_angle();
                dir_from_angles(&from, pvars->size * 0.5f * pvars->unk_00, angle_b, angle_a);
                vec_add_ab(&from, &from, &((struct Moby *)ball)->position);
                dir_from_angles(&to, energy_ball_arc_reach_scale * pvars->size * pvars->unk_00, angle_b, angle_a);
                vec_add_ab(&to, &to, &from);
                try_surface = rand_below(energy_ball_surface_strike_odds) == 0;
                if (try_surface && coll_line(&from, &to, 0, 0, 0)) {
                    *(vu0_v4 *)&energy_ball_arcs[pvars->first + i] = from;
                    src = &coll_hit_point;
                    pp = &energy_ball_arcs[pvars->first + i].pos;
                    *pp = *src;
                    energy_ball_arcs[pvars->first + i].angle_a = 0.0f;
                    fx_curve_wobble_init(&energy_ball_arcs[pvars->first + i], &energy_ball_surface_arc_params);
                    for (k = 0; k < energy_ball_spark_count; k++) {

                        angle_a = rand_angle();
                        angle_b = rand_range(energy_ball_spark_speed_min, energy_ball_spark_speed_max);
                        polar_003E7350(&spark_velocity, angle_a, angle_b);
                        spark_velocity.z = rand_range(energy_ball_spark_rise_min, energy_ball_spark_rise_max);
                        spark_velocity.w = D_L16_001DF538;
                        dz = 0.086f;
                        spark_end = spark_velocity;
                        spark_end.z -= dz;
                        particle_spawn_three_phase(&energy_ball_arcs[pvars->first + i].pos, &spark_velocity, &spark_end,
                                          colour_lerp(0x80081620, 0x80102540, rand_range(0.0f, 1.0f)),
                                          colour_lerp(0x60081620, 0x60102540, rand_range(0.0f, 1.0f)),
                                          8, 0x1d, 6, 0x1003c);
                    }
                } else {
                    *(vu0_v4 *)&energy_ball_arcs[pvars->first + i] = from;
                    math_lerp_vec4(&energy_ball_arcs[pvars->first + i].pos, &from, &to, rand_range(energy_ball_arc_length_min, energy_ball_arc_length_max) + (try_surface ? energy_ball_missed_strike_length_bonus : 0.0f));
                    energy_ball_arcs[pvars->first + i].angle_a = rand_range(energy_ball_arc_life_min, energy_ball_arc_life_max);
                    fx_curve_wobble_init(&energy_ball_arcs[pvars->first + i], &energy_ball_free_arc_params);
                }
                for (m = 0; m < 32; m++) {
                    if (pvars->size < 0.5f) {
                        energy_ball_arcs[pvars->first + i].unk_20 = energy_ball_small_arc_core_colour;
                        energy_ball_arcs[pvars->first + i].unk_24 = energy_ball_small_arc_core_colour;
                        energy_ball_arcs[pvars->first + i].unk_24 &= 0xFFFFFF;
                        energy_ball_arcs[pvars->first + i].unk_28 = energy_ball_small_arc_halo_colour;
                        energy_ball_arcs[pvars->first + i].unk_2C = energy_ball_small_arc_halo_colour;
                        energy_ball_arcs[pvars->first + i].unk_2C &= 0xFFFFFF;
                    } else {
                        energy_ball_arcs[pvars->first + i].unk_20 = energy_ball_arc_core_colour;
                        energy_ball_arcs[pvars->first + i].unk_24 = energy_ball_arc_core_colour;
                        energy_ball_arcs[pvars->first + i].unk_24 &= 0xFFFFFF;
                        energy_ball_arcs[pvars->first + i].unk_28 = energy_ball_arc_halo_colour;
                        energy_ball_arcs[pvars->first + i].unk_2C = energy_ball_arc_halo_colour;
                        energy_ball_arcs[pvars->first + i].unk_2C &= 0xFFFFFF;
                    }
                }
            }
        }
    }
    for (j = 0; j < 32; j++) {
        if (ball[0x20] == 2 || energy_ball_arcs[pvars->first + j].angle_a <= 0.0f)
            curve_handles_wobble(&energy_ball_arcs[pvars->first + j], &energy_ball_surface_arc_params);
        else
            curve_handles_wobble(&energy_ball_arcs[pvars->first + j], &energy_ball_free_arc_params);
    }
}
/* localdecomp:end func_L16_003E7350 */

/* localdecomp:start func_L16_003E7C00 */
#include "vu0.h"

extern s32 frame_counter;
__asm__(".extern D_L16_001DFC40, 16");
__asm__(".extern D_L16_001DF560, 4");
__asm__(".extern D_L16_001DF5A0, 4");
extern s32 energy_ball_shockwave_texture;
__asm__(".extern D_L16_001DF5F8, 4");
extern s32 energy_ball_shockwave_colour;
__asm__(".extern D_L16_001DF5F4, 4");
extern f32 energy_ball_tip_glow_size;
__asm__(".extern D_L16_001DF550, 4");
extern s32 energy_ball_tip_glow_texture;
__asm__(".extern D_L16_001DF54C, 4");
extern f32 D_L16_001DF554;
__asm__(".extern D_L16_001DF554, 4");
extern f32 energy_ball_core_glow_jitter_min;
__asm__(".extern D_L16_001DF544, 4");
extern f32 energy_ball_core_glow_jitter_max;
__asm__(".extern D_L16_001DF548, 4");
extern s32 energy_ball_core_glow_texture;
__asm__(".extern D_L16_001DF53C, 4");
extern s32 energy_ball_core_glow_colour;
__asm__(".extern D_L16_001DF540, 4");
extern void jagged_curve_draw(void *, void *);
extern long fx_tex0(s32);
extern void matrix_from_angles(void *, void *);
extern void fx_quad_draw(void *, void *, s32);
extern void mat4_identity(void *);
extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);

typedef struct {
    vu0_v4 m[4];
    s32 unk_40, unk_44, unk_48, unk_4C;
    f32 unk_50, unk_54, unk_58, unk_5C, unk_60, unk_64, unk_68, unk_6C;
    long unk_70, tex0, unk_80, unk_88;
} EnergyBallQuad;


/* Draw callback of the energy ball: the arcs and, in the shockwave state, three rotating quads;
   otherwise glows at the arc ends and a central glow. */
void kerwan_energy_ball_draw(struct Moby *ball)
{
    EnergyBallArcVars *pvars;
    EnergyBallQuad quad;
    vu0_v4 matrix[4];
    vu0_v4 angles;
    EnergyBallArc *arc;
    s32 i;
    s32 j;
    s32 c;
    f32 f;

    pvars = (EnergyBallArcVars *)((struct Moby *)ball)->pvar;
    if (pvars == 0)
        return;
    if (ball->state == 2) {
        for (i = 0; i < 32; i++)
            jagged_curve_draw(&energy_ball_arcs[pvars->first + i], &energy_ball_surface_arc_params);
        quad.tex0 = fx_tex0(energy_ball_shockwave_texture);
        c = energy_ball_shockwave_colour;
        c = (c & 0xFFFFFF) | (ball->opacity << 24);
        quad.unk_80 = 0xFF9000000260L;
        quad.unk_70 = 4;
        quad.unk_88 = ((long)0x80 << 32) | 0x48;
        quad.unk_50 = 0.0f;
        quad.unk_54 = 0.0f;
        quad.unk_58 = 0.0f;
        quad.unk_5C = 1.0f;
        quad.unk_60 = 1.0f;
        quad.unk_64 = 0.0f;
        quad.unk_68 = 1.0f;
        quad.unk_6C = 1.0f;
        quad.unk_4C = c;
        quad.unk_48 = c;
        quad.unk_44 = c;
        quad.unk_40 = c;
        qzero(&quad.m[0]);
        quad.m[0].x = -pvars->size;
        quad.m[0].y = -pvars->size;
        quad.m[0].w = 1.0f;
        qzero(&quad.m[1]);
        quad.m[1].x = pvars->size;
        quad.m[1].y = -pvars->size;
        quad.m[1].w = 1.0f;
        qzero(&quad.m[2]);
        quad.m[2].x = -pvars->size;
        quad.m[2].y = pvars->size;
        quad.m[2].w = 1.0f;
        qzero(&quad.m[3]);
        quad.m[3].x = pvars->size;
        quad.m[3].y = pvars->size;
        quad.m[3].w = 1.0f;

        qzero(&angles);
        angles.z = (f32)(frame_counter % 240) / 120.0f * 3.1415927f - 3.1415927f;
        matrix_from_angles(matrix, &angles);
        *(vu0_q *)&matrix[3] = *(vu0_q *)&((struct Moby *)ball)->position;
        fx_quad_draw(&quad, matrix, 1);

        qzero(&angles);
        angles.z = -((f32)(frame_counter % 240) / 120.0f * 3.1415927f - 3.1415927f);
        matrix_from_angles(matrix, &angles);
        *(vu0_q *)&matrix[3] = *(vu0_q *)&((struct Moby *)ball)->position;
        fx_quad_draw(&quad, matrix, 1);

        mat4_identity(matrix);
        *(vu0_q *)&matrix[3] = *(vu0_q *)&((struct Moby *)ball)->position;
        fx_quad_draw(&quad, matrix, 1);
    } else {
        for (j = 0; j < 32; j++) {
            arc = &energy_ball_arcs[pvars->first + j];
            if (0.0f < arc->angle_a) {
                jagged_curve_draw(arc, &energy_ball_free_arc_params);
            } else {
                jagged_curve_draw(arc, &energy_ball_surface_arc_params);
                fx_billboard(&energy_ball_arcs[pvars->first + j].pos, energy_ball_tip_glow_texture, colour_lerp(energy_ball_arcs[pvars->first + j].unk_20, energy_ball_arcs[pvars->first + j].unk_28, rand_range(0.0f, 1.0f)) | 0x60000000, 1, energy_ball_tip_glow_size * rand_range(0.75f, 1.25f), D_L16_001DF554, rand_range(-DEG_TO_RAD(180.0f), DEG_TO_RAD(180.0f)));
            }
            fx_billboard(&energy_ball_arcs[pvars->first + j], energy_ball_tip_glow_texture, colour_lerp(energy_ball_arcs[pvars->first + j].unk_20, energy_ball_arcs[pvars->first + j].unk_28, rand_range(0.0f, 1.0f)) | 0x60000000, 1, energy_ball_tip_glow_size * rand_range(0.75f, 1.25f), D_L16_001DF554, rand_range(-DEG_TO_RAD(180.0f), DEG_TO_RAD(180.0f)));
        }
        f = rand_range(energy_ball_core_glow_jitter_min, energy_ball_core_glow_jitter_max);
        fx_billboard(&((struct Moby *)ball)->position, energy_ball_core_glow_texture, energy_ball_core_glow_colour, 1, pvars->size * pvars->unk_00 + f, 0.0f, 0.0f);
    }
}
/* localdecomp:end func_L16_003E7C00 */
