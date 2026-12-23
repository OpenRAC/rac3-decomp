#include "common.h"
#include "names/levels/data_24.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L24_003A7AA8 */
typedef struct {
    u8 pad0[0x28];
    f32 f28;
    u8 pad2C[4];
} S_3A7AA8;
extern S_3A7AA8 exhibit_fighter_power_levels[];
extern void vec_scale(void *, void *, f32);
extern void math_lerp_vec4(void *, void *, void *, f32);
extern void ball_damage_pushed(void *, void *, s32, s32, s32, s32, f32, f32, f32);

/* Deals the moby's melee damage: damage balls at four points along its forward axis, with a
   radius that grows with the power level. */
void exhibit_fighter_melee_damage(u8 *moby, u8 *pvars) {
    f32 point[4] __attribute__((aligned(16)));
    f32 near_point[4] __attribute__((aligned(16)));
    f32 far_point[4] __attribute__((aligned(16)));
    f32 origin[4] __attribute__((aligned(16)));
    f32 back_offset[4] __attribute__((aligned(16)));
    f32 strength = 8.0f;
    f32 radius;
    f32 f20;
    if (*(s32 *)(pvars + 0x980) > 0) {
        strength = exhibit_fighter_power_levels[*(s32 *)(pvars + 0x980) - 1].f28 * strength;
    }
    *(vu0_q *)origin = *(vu0_q *)(moby + 0x10);
    vec_scale(back_offset, moby + 0xD0, -0.5f);
    vec_add_ba(origin, origin, back_offset);
    radius = 0.419999987f;
    origin[2] = origin[2] + *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 2.20000005f;
    vec_scale(near_point, moby + 0xC0, 2.0f);
    f20 = 1.0f;
    vec_scale(far_point, moby + 0xC0, 4.69999981f);
    vec_add_ba(near_point, near_point, origin);
    vec_add_ab(far_point, far_point, origin);
    ball_damage_pushed(moby, near_point, 0x10000, 0, 1, 0, radius, strength, f20);
    math_lerp_vec4(point, near_point, far_point, 0.25f);
    ball_damage_pushed(moby, point, 0x10000, 0, 1, 0, radius, strength, f20);
    math_lerp_vec4(point, near_point, far_point, 0.550000012f);
    ball_damage_pushed(moby, point, 0x10000, 0, 1, 0, radius, strength, f20);
    math_lerp_vec4(point, near_point, far_point, 0.850000024f);
    ball_damage_pushed(moby, point, 0x10000, 0, 1, 0, radius, strength, f20);
}
/* localdecomp:end func_L24_003A7AA8 */

/* localdecomp:start func_L24_003A7CE8 */
extern void moby_joint_matrix(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 rand_int(s32, s32);
extern void particle_spawn_trailing_spark(void *, void *, s32, s32, s32, s32, f32);
extern f32 rand_range(f32, f32);
extern void math_lerp_vec4(void *, void *, void *, f32);
extern void moby_point_position(void *, s32, void *);
extern s32 rand_below(s32);
extern void particle_spawn_smoke_puff(void *, void *, s32, s32, s32, s32, s32, s32);

/* Per-frame particles of the controllable exhibit: one at joint 0, and at power level 1 or more
   three smoke puffs between points 2 and 1 with that level's colors. */
void exhibit_fighter_emit_particles(void *moby, u8 *pvars) {
    f32 pos[4] __attribute__((aligned(16)));
    f32 point2[4] __attribute__((aligned(16)));
    f32 point1[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));
    f32 matrix[16] __attribute__((aligned(16)));
    s32 level_index;
    s32 i;

    qzero(velocity);
    moby_joint_matrix(moby, 0, matrix);
    *(vu0_q *)pos = *(vu0_q *)matrix;
    vec_set_length(pos, pos, 0.3f);
    vec_add_ab(pos, pos, &matrix[12]);
    particle_spawn_trailing_spark(pos, velocity, 0x70000FF, 0x10000FF, rand_int(8, 0xC), 1, 50000.0f);
    if (*(s32 *)(pvars + 0x980) != 0) {
        level_index = *(s32 *)(pvars + 0x980) - 1;
        moby_point_position(moby, 2, point2);
        moby_point_position(moby, 1, point1);
        for (i = 0; i < 3; i++) {
            math_lerp_vec4(pos, point1, point2, rand_range(0.4f, 1.0f));
            qzero(velocity);
            velocity[0] = rand_range(-0.02f, 0.02f);
            velocity[1] = rand_range(-0.02f, 0.02f);
            if (rand_below(5) == 0) {
                vec_set_length(velocity, velocity, 20.0f);
            }
            velocity[2] = rand_range(0.05f, 0.1f);
            pos[2] = pos[2] - 0.5f;
            particle_spawn_smoke_puff(pos, velocity, *(s32 *)&exhibit_fighter_power_levels[level_index].pad0[0], *(s32 *)&exhibit_fighter_power_levels[level_index].pad0[4], (*(s32 *)&exhibit_fighter_power_levels[level_index].pad0[16] * 5 + 2) / 6, *(s32 *)&exhibit_fighter_power_levels[level_index].pad0[8], *(s32 *)&exhibit_fighter_power_levels[level_index].pad0[12], 1);
        }
    }
}
/* localdecomp:end func_L24_003A7CE8 */

/* localdecomp:start func_L24_003A7F58 */
extern void moby_joint_matrix(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern void fx_billboard(void *, s32, s32, s32, f32, f32, f32);

/* Draw callback: a glow quad just in front of the moby's joint 0. */
void exhibit_fighter_glow_draw(void *moby) {
    f32 pos[4] __attribute__((aligned(16)));
    f32 matrix[16] __attribute__((aligned(16)));
    moby_joint_matrix(moby, 0, matrix);
    *(vu0_q *)pos = *(vu0_q *)matrix;
    vec_set_length(pos, pos, 0.1f);
    vec_add_ab(pos, pos, &matrix[12]);
    fx_billboard(pos, 0xB, 0x20000080, 1, 0.5f, 0.08f, 0.0f);
}
/* localdecomp:end func_L24_003A7F58 */

/* localdecomp:start func_L24_003A7FD8 */

extern void moby_joint_matrix(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_line_damage(void *, void *, void *, s32, s32, s32, s32, f32, f32);
extern f32 rand_range(f32, f32);
extern void math_lerp_vec4(void *, void *, void *, f32);
extern s32 rand_int(s32, s32);
extern void particle_spawn_trailing_spark(void *, void *, s32, s32, s32, s32, f32);

/* Sends a damaging line from just in front of joint 0, stronger with the charge in pvars+0x95C,
   and drops a particle at a random spot between its start and end. */
void exhibit_fighter_beam_damage(void *moby, u8 *pvars) {
    f32 start[4] __attribute__((aligned(16)));
    f32 spark_pos[4] __attribute__((aligned(16)));
    f32 spark_vel[4] __attribute__((aligned(16)));
    f32 matrix[16] __attribute__((aligned(16)));
    f32 end[4] __attribute__((aligned(16)));
    f32 zero = 0.0f;
    moby_joint_matrix(moby, 0, matrix);
    *(vu0_q *)start = *(vu0_q *)matrix;
    vec_set_length(start, start, 0.1f);
    vec_add_ab(start, start, &matrix[12]);
    coll_line_damage(moby, start, pvars + 0x970, 0x10000, 0, 1, 0, (f32)(*(s32 *)(pvars + 0x95C) + 4), zero);
    *(vu0_q *)end = *(vu0_q *)(pvars + 0x970);
    math_lerp_vec4(spark_pos, start, end, rand_range(zero, 1.0f));
    *(vu0_q *)spark_vel = *(vu0_q *)matrix;
    vec_set_length(spark_vel, spark_vel, 0.02f);
    particle_spawn_trailing_spark(spark_pos, spark_vel, 0x40000FFF, 0x10000FF, rand_int(5, 8), 1, 25000.0f);
}
/* localdecomp:end func_L24_003A7FD8 */

/* localdecomp:start func_L24_003A8118 */
extern vu0_q collision_hit_point;
extern void moby_joint_matrix(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void fx_beam(void *, void *, u32, s32, u32, u32, u32, u32, f32, f32, f32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern void fx_billboard(void *, s32, s32, s32, f32, f32, f32);
extern void *particle_spawn_glare(void *, void *, s32, f32);

/* Draw callback for the charged beam: traces 10 units from joint 0 (stopping at collision),
   draws the beam with a glow at both ends and throws glares from the far end; all grow with the
   charge in pvars+0x95C. */
void exhibit_fighter_beam_draw(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 start[4] __attribute__((aligned(16)));
    f32 spark_dir[4] __attribute__((aligned(16)));
    f32 matrix[16] __attribute__((aligned(16)));
    f32 end_copy[4] __attribute__((aligned(16)));
    u8 *end;
    f32 glow_size;
    s32 i;

    moby_joint_matrix(moby, 0, matrix);
    *(vu0_q *)start = *(vu0_q *)matrix;
    vec_set_length(start, start, 0.1f);
    end = pvars + 0x970;
    vec_add_ab(start, start, &matrix[12]);
    vec_set_length(end, matrix, 10.0f);
    vec_add_ab(end, start, end);
    if (coll_line(start, end, 2, moby, 0) != 0) {
        *(vu0_q *)end = collision_hit_point;
    }
    *(vu0_q *)end_copy = *(vu0_q *)end;
    fx_beam(start, end_copy, 0xE, 0, 0x8010104F, 0x8010104F, 0x8010104F, 0x8010104F, (f32)*(s32 *)(pvars + 0x95C) * 0.1f, 1.0f, 0.0f);
    glow_size = (f32)*(s32 *)(pvars + 0x95C) * 0.1f + (rand_range(0.0f, 0.1f) + 0.5f);
    fx_billboard(start, 0x31, 0x8010104F, 0, glow_size, 0.08f, rand_angle());
    glow_size = (f32)*(s32 *)(pvars + 0x95C) * 0.1f + (rand_range(0.0f, 0.2f) + 0.5f);
    fx_billboard(end, 0x31, 0x8010104F, 0, glow_size, 0.08f, rand_angle());
    glow_size = (f32)*(s32 *)(pvars + 0x95C) * 0.1f;
    for (i = 0; i < *(s32 *)(pvars + 0x95C) + 1; i++) {
        qzero(spark_dir);
        spark_dir[0] = rand_range(-3.0f - glow_size, glow_size + 3.0f) * 0.0200000014f;
        spark_dir[1] = rand_range(-3.0f - glow_size, glow_size + 3.0f) * 0.0200000014f;
        spark_dir[2] = (rand_range(0.0f, 1.0f) + 2.0f) * 0.0200000014f;
        particle_spawn_glare(pvars + 0x970, spark_dir, ((*(s32 *)(pvars + 0x95C) * 2 + 15) * 5 + 2) / 6, 6.98131726e-06f);
    }
}
/* localdecomp:end func_L24_003A8118 */

/* localdecomp:start func_L24_003A8400 */
extern f32 fast_sin(f32);
extern void mat4_scale_uniform(void *, f32);
extern f32 fast_cos(f32);
extern void fx_ring_fan(void *, s32, s32, s32, s32, f32);

/* Draws one spinning, pulsing flattened ring at the moby; the angle in degrees sets its spin
   phase, size and alpha. */
void exhibit_fighter_draw_ring(u8 *moby, s32 angle_deg, s32 colour, s32 texture, f32 height) {
    f32 matrix[16] __attribute__((aligned(16)));
    f32 pulse = fast_sin((f32)(angle_deg - 0xB4) * 0.017453292f) * 0.1f;
    f32 alpha_wave;
    height = height * (3.0f - pulse);
    mat4_scale_uniform(matrix, pulse + 2.0f);
    matrix[10] = height;
    *(vu0_q *)&matrix[12] = *(vu0_q *)(moby + 0x10);
    alpha_wave = fast_cos((f32)(angle_deg % 0x168) * 0.017453292f);
    fx_ring_fan(matrix, texture, ((s32)(alpha_wave * 16.0f + 32.0f) << 24) | colour, 5, 1, (f32)angle_deg / 360.0f);
}
/* localdecomp:end func_L24_003A8400 */

/* localdecomp:start func_L24_003A8530 */
extern void exhibit_fighter_draw_ring(u8 *, s32, s32, s32, f32);

/* Draws three colored rings whose phases follow the moby's timer (+0x96), offset by 0, 40 and
   160 degrees. */
void exhibit_fighter_draw_rings(u8 *moby, f32 height) {
    s32 angle;
    exhibit_fighter_draw_ring(moby, *(u16 *)(moby + 0x96), 0x401080, 0x22, height);
    angle = *(u16 *)(moby + 0x96);
    angle += 0x28;
    exhibit_fighter_draw_ring(moby, angle >= 0x168 ? angle - 0x168 : angle, 0x802040, 0x27, height);
    angle = *(u16 *)(moby + 0x96);
    angle += 0xA0;
    exhibit_fighter_draw_ring(moby, angle >= 0x168 ? angle - 0x168 : angle, 0x40FF, 0x28, height);
}
/* localdecomp:end func_L24_003A8530 */
