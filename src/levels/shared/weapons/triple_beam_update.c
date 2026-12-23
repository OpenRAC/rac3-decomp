#include "common.h"
#include "names/levels/data_05.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l05_001e2680.h"
#include "names/variants/levels/shared/weapons/triple_beam_update.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;

/* localdecomp:start func_L05_0035D560 */
extern void triple_beam_joint_glows_draw(s32);
extern void triple_beam_facing_glow_draw(s32);

/* Draws the glow sprites of the moby a0: the two joint glows and the one that shows when it
   faces the camera. */
void triple_beam_glows_draw(s32 moby) {
    u8 buf[448];
    triple_beam_joint_glows_draw(moby);
    triple_beam_facing_glow_draw(moby);
}
/* localdecomp:end func_L05_0035D560 */

/* localdecomp:start func_L05_0035D590 */
extern void moby_joint_matrix(void *, s32, void *);
extern void vec4_transform(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec3_lerp(void *, void *, void *, f32);
extern void math_lerp_vec4(void *, void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 fast_sin(f32);
extern f32 angle_add(f32, f32);
extern f32 rand_angle(void);
extern s32 coll_line(Vec4 *a0, Vec4 *a1, s32 a2, u8 *a3, s32 t0);
extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);
extern void triple_beam_ribbon_draw(vu0_v4 *, s32, u32, u32, f32, f32);
extern u8 triple_beam_aim_offset_from[8];
__asm__(".extern D_L05_001D66B0, 16");
extern s32 coll_hit_moby[];
extern vu0_v4 triple_beam_points[5];
__asm__(".extern D_L05_001DD770, 4");
extern vu0_v4 triple_beam_joint_offsets[] __attribute__((section(".sdata")));
__asm__(".extern D_L05_001DD728, 4");
extern f32 triple_beam_aim_ramp_frames;
__asm__(".extern D_L05_001DD72C, 4");
extern f32 triple_beam_aim_delay_frames;
__asm__(".extern D_L05_001DD764, 4");
extern f32 triple_beam_pulse_angle;
__asm__(".extern D_L05_001DD750, 4");
extern f32 triple_beam_half_width;
__asm__(".extern D_L05_001DD754, 4");
extern u32 triple_beam_inner_color;
__asm__(".extern D_L05_001DD758, 4");
extern u32 triple_beam_outer_color;
__asm__(".extern D_L05_001DD75C, 4");
extern f32 triple_beam_outer_width_scale;

/* While the moby plays animation 5, casts and draws three beams from its joints 1 to 3, aiming
   at the target point when it faces its target within 10 degrees. pvars+0x3DC gets the moby all
   hitting beams agree on, or 0. */
void triple_beam_update(u8 *moby) {
    u8 *pvars;
    s32 i;
    s32 hit_moby;
    f32 blend;
    f32 angle;
    vu0_v4 joint_mtx[4];
    vu0_v4 point_1;
    vu0_v4 point_2;
    vu0_v4 point_3;
    vu0_v4 beam_end;
    vu0_v4 beam_dir;
    vu0_v4 beam_start;
    vu0_v4 muzzle_offset;
    vu0_v4 eased_offset;
    vu0_v4 start_offset;

    pvars = *(u8 **)(moby + 0x68);
    *(u32 *)(pvars + 0x3DC) = 0xFFFFFFFF;
    for (i = 0; i < 3; i++) {
        moby_joint_matrix(moby, i + 1, joint_mtx);
        beam_start = joint_mtx[3];
        vec4_transform(&muzzle_offset, &triple_beam_joint_offsets[i], joint_mtx);
        vec_add_ab(&beam_start, &beam_start, &muzzle_offset);
        /* Both animation bytes (+0x42 and +0x43) must be 5. */
        if ((*(long *)(moby + 0x40) & 0xFFFF0000) != 0x05050000) {
            return;
        }
        {
            u8 *o2 = *(u8 **)(pvars + 0x230);
            angle = angle_between(*(f32 *)(moby + 0xF8),
                              fast_atan2(*(f32 *)(o2 + 0x10) - *(f32 *)(moby + 0x10),
                                            *(f32 *)(o2 + 0x14) - *(f32 *)(moby + 0x14)));
        }
        /* 10 degrees, in radians. */
        if (angle < 0.17453292f) {
            blend = ((f32)*(s32 *)(pvars + 0x2E0) - (triple_beam_aim_delay_frames * 5.0f + 2.0f) / 6.0f)
                / ((triple_beam_aim_ramp_frames * 5.0f + 2.0f) / 6.0f);
            if (blend < 0.0f) {
                blend = 0.0f;
            }
            start_offset = *(vu0_v4 *)(pvars + 0x330);
            math_lerp_vec4(&eased_offset, triple_beam_aim_offset_from, &start_offset, blend);
            vec_sub_ba(&beam_dir, pvars + 0x220, &beam_start);
            vec_set_length(&beam_dir, &beam_dir, 35.0f);
            vec_add_ba(&beam_dir, &beam_dir, &eased_offset);
            vec_add_ab(&beam_end, &beam_dir, &beam_start);
        } else {
            beam_start = joint_mtx[3];
            vec_set_length(&beam_dir, &joint_mtx[1], -35.0f);
            vec_add_ab(&beam_end, &beam_dir, &beam_start);
        }
        if (coll_line((Vec4 *)&beam_start, (Vec4 *)&beam_end, 0x10, moby, 0) != 0) {
            beam_end = *(vu0_v4 *)(coll_hit_moby + 2);
            hit_moby = coll_hit_moby[0];
            if (hit_moby != 0) {
                if (*(u32 *)(pvars + 0x3DC) == 0xFFFFFFFF) {
                    *(s32 *)(pvars + 0x3DC) = hit_moby;
                } else if (hit_moby == *(s32 *)(pvars + 0x3DC)) {
                    *(s32 *)(pvars + 0x3DC) = hit_moby;
                } else {
                    *(s32 *)(pvars + 0x3DC) = 0;
                }
                fx_billboard(coll_hit_moby + 2, 0x39, 0x4F2020FF, 1, 0.5f, 0.24f, rand_angle());
                fx_billboard(coll_hit_moby + 2, 0x31, 0x6F808080, 1, 0.25f, 0.24f, rand_angle());
            } else {
                *(s32 *)(pvars + 0x3DC) = 0;
                fx_billboard(coll_hit_moby + 2, 0x39, 0x3F2020FF, 1, 0.3f, 0.24f, rand_angle());
                fx_billboard(coll_hit_moby + 2, 0x31, 0x4F808080, 1, 0.2f, 0.24f, rand_angle());
            }
        }
        triple_beam_points[0] = beam_start;
        fx_billboard(triple_beam_points, 0x31, 0x153064FF, 1, 0.17f, 0.0f, triple_beam_pulse_angle);
        vec3_lerp(&point_1, &beam_start, &beam_end, 0.05f);
        triple_beam_points[1] = point_1;
        angle = angle_add(triple_beam_pulse_angle, 0.020943953f);
        triple_beam_pulse_angle = angle;
        blend = (fast_sin(angle) * 0.5f + 0.5f) * 0.45000002f + 0.1f;
        vec3_lerp(&point_2, &beam_start, &beam_end, blend);
        triple_beam_points[2] = point_2;
        vec3_lerp(&point_3, &beam_start, &beam_end, 0.66f);
        triple_beam_points[3] = point_3;
        triple_beam_points[4] = beam_end;
        triple_beam_ribbon_draw(triple_beam_points, 4, triple_beam_inner_color, triple_beam_outer_color, triple_beam_half_width, triple_beam_outer_width_scale);
    }
    if (*(u32 *)(pvars + 0x3DC) == 0xFFFFFFFF) {
        *(s32 *)(pvars + 0x3DC) = 0;
    }
}
/* localdecomp:end func_L05_0035D590 */

/* localdecomp:start func_L05_0035DA38 */
/* The two first-segment colours are named locals of the loop body, declared after a's first call
 * there: loop.c then hoists both and reload spills them above &a.v[3] (0x184/0x188/0x18C($sp)). */
typedef struct { vu0_v4 v[4]; s32 c[4]; f32 uv[8]; long t70, t78, t80, t88; } TripleBeamQuad;
extern void fx_quad_setup(void *, s32, s32, long);
extern void fx_quad_draw(void *, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void vec4_transform(void *, void *, void *);
extern vu0_v4 view_position;
extern u8 hero_gravity_down[];
__asm__(".extern D_L05_001DD754, 4");
extern u32 triple_beam_inner_color;

/* Draws a beam as two textured ribbons, turned toward the camera, through the points p[0] to
   p[n]. col_a and col_b color the two layers, s is the half width of the first and t scales it
   for the second. */
void triple_beam_ribbon_draw(vu0_v4 *points, s32 segments, u32 col_a, u32 col_b, f32 half_width, f32 second_scale) {
    TripleBeamQuad quad_a;
    TripleBeamQuad quad_b;
    vu0_v4 basis[4];
    vu0_v4 half_a;
    vu0_v4 half_b;
    s32 i;

    fx_quad_setup(&quad_a, 0x1E, 1, 0x80);
    quad_a.c[0] = quad_a.c[1] = quad_a.c[2] = quad_a.c[3] = col_a;
    quad_a.uv[0] = 0.0f;
    quad_a.uv[1] = 0.0f;
    quad_a.uv[2] = 0.0f;
    quad_a.uv[3] = 1.0f;
    quad_a.uv[4] = 1.0f;
    quad_a.uv[5] = 0.0f;
    quad_a.uv[6] = 1.0f;
    quad_a.uv[7] = 1.0f;
    fx_quad_setup(&quad_b, 0x2B, 1, 0x80);
    quad_b.c[0] = quad_b.c[1] = quad_b.c[2] = quad_b.c[3] = col_b;
    quad_b.uv[0] = 0.0f;
    quad_b.uv[1] = 0.0f;
    quad_b.uv[2] = 0.0f;
    quad_b.uv[3] = 1.0f;
    quad_b.uv[4] = 1.0f;
    quad_b.uv[5] = 0.0f;
    quad_b.uv[6] = 1.0f;
    quad_b.uv[7] = 1.0f;
    basis[3] = points[0];
    vec_sub_ab(&basis[0], &view_position, &basis[3]);
    vec_set_length(&basis[0], &basis[0], 1.0f);
    vec3_cross(&basis[1], &basis[0], hero_gravity_down);
    vec_set_length(&basis[1], &basis[1], 1.0f);
    vec3_cross(&basis[2], &basis[1], &basis[0]);
    *(vu0_q *)&half_a = 0;
    *(vu0_q *)&half_b = 0;
    half_a.w = 1.0f;
    half_a.z = half_width;
    half_b.z = half_width * second_scale;
    half_b.w = 1.0f;
    vec_sub_ab(&basis[0], &points[1], &points[0]);
    vec_set_length(&basis[0], &basis[0], 1.0f);
    vec_sub_ba(&basis[1], &view_position, &points[0]);
    vec3_cross(&basis[2], &basis[1], &basis[0]);
    vec_set_length(&basis[2], &basis[2], 1.0f);
    vec3_cross(&basis[1], &basis[0], &basis[2]);
    basis[3] = points[0];
    quad_a.v[0] = half_a;
    vec_scale(&quad_a.v[1], &quad_a.v[0], -1.0f);
    vec4_transform(&quad_a.v[0], &quad_a.v[0], basis);
    vec4_transform(&quad_a.v[1], &quad_a.v[1], basis);
    quad_b.v[0] = half_b;
    vec_scale(&quad_b.v[1], &quad_b.v[0], -1.0f);
    vec4_transform(&quad_b.v[0], &quad_b.v[0], basis);
    vec4_transform(&quad_b.v[1], &quad_b.v[1], basis);
    for (i = 1; i < segments + 1; i++) {
        quad_a.v[2] = half_a;
        vec_scale(&quad_a.v[3], &quad_a.v[2], -1.0f);
        {
            u32 ca = 0x303064FF;
            u32 cb = 0x0C3064FF;

            vec_sub_ab(&basis[0], &points[i + 1], &points[i]);
            vec_set_length(&basis[0], &basis[0], 1.0f);
            vec_sub_ab(&basis[1], &view_position, &points[i]);
            vec3_cross(&basis[2], &basis[1], &basis[0]);
            vec_set_length(&basis[2], &basis[2], 1.0f);
            vec3_cross(&basis[1], &basis[0], &basis[2]);
            basis[3] = points[i];
            vec4_transform(&quad_a.v[2], &quad_a.v[2], basis);
            vec4_transform(&quad_a.v[3], &quad_a.v[3], basis);
            if (i == 1) {
                quad_a.c[0] = ca;
                quad_a.c[1] = ca;
            } else if (i == 2) {
                quad_a.c[0] = triple_beam_inner_color;
                quad_a.c[1] = triple_beam_inner_color;
                quad_a.c[2] = 0x200000FF;
                quad_a.c[3] = 0x200000FF;
            } else if (i == 3) {
                quad_a.c[0] = 0x200000FF;
                quad_a.c[1] = 0x200000FF;
                quad_a.c[2] = 0x200000FF;
                quad_a.c[3] = 0x200000FF;
            } else if (i == 4) {
                quad_a.c[0] = 0x200000FF;
                quad_a.c[1] = 0x200000FF;
                quad_a.c[2] = triple_beam_inner_color;
                quad_a.c[3] = triple_beam_inner_color;
            }
            fx_quad_draw(&quad_a, 0, 0);
            quad_a.v[0] = quad_a.v[2];
            quad_a.v[1] = quad_a.v[3];
            quad_b.v[2] = half_b;
            vec_scale(&quad_b.v[3], &quad_b.v[2], -1.0f);
            vec4_transform(&quad_b.v[2], &quad_b.v[2], basis);
            vec4_transform(&quad_b.v[3], &quad_b.v[3], basis);
            if (i == 1) {
                quad_b.c[0] = cb;
                quad_b.c[1] = cb;
            } else if (i == 2) {
                quad_b.c[0] = 0x0C0000FF;
                quad_b.c[1] = 0x0C0000FF;
                quad_b.c[2] = 0x040000FF;
                quad_b.c[3] = 0x040000FF;
            } else if (i == 3) {
                quad_b.c[0] = 0x040000FF;
                quad_b.c[1] = 0x040000FF;
                quad_b.c[2] = 0x040000FF;
                quad_b.c[3] = 0x040000FF;
            } else if (i == 4) {
                quad_b.c[0] = 0x040000FF;
                quad_b.c[1] = 0x040000FF;
                quad_b.c[2] = 0x0C0000FF;
                quad_b.c[3] = 0x0C0000FF;
            }
            fx_quad_draw(&quad_b, 0, 0);
            quad_b.v[0] = quad_b.v[2];
            quad_b.v[1] = quad_b.v[3];
        }
    }
}
/* localdecomp:end func_L05_0035DA38 */

/* localdecomp:start func_L05_0035DF68 */
extern void moby_joint_matrix(void *, s32, void *);
extern void vec4_transform(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern s32 func_L01_00447470_0035DF68(s32, s32, f32);
extern void fx_billboard_draw(void *, s32, f32, f32);
extern vu0_v4 view_position;
__asm__(".extern D_L05_001DD7E0, 8");
extern u8 triple_beam_facing_glow_offset[8];
__asm__(".extern D_L05_001DD7F0, 4");
extern f32 triple_beam_facing_glow_min_dot;
__asm__(".extern D_L05_001DD7D0, 4");
extern s32 triple_beam_facing_glow_color;
__asm__(".extern D_L05_001DD7D8, 4");
extern f32 D_L05_001DD7D8;
__asm__(".extern D_L05_001DD7D4, 4");
extern f32 D_L05_001DD7D4;

/* Draws a glow at a fixed offset from joint 0 of the moby a0 when the joint's reversed second
   axis points toward the camera, brighter the more directly it does. */
void triple_beam_facing_glow_draw(s32 moby)
{
    vu0_v4 pos;
    u8 joint_mtx[0x40];
    vu0_v4 to_camera;
    vu0_v4 facing;
    f32 dot;

    moby_joint_matrix((void *)moby, 0, joint_mtx);
    vec4_transform(&pos, triple_beam_facing_glow_offset, joint_mtx);
    vec_add_ba(&pos, &pos, joint_mtx + 0x30);
    vec_sub_ab(&to_camera, &view_position, &pos);
    vec_set_length(&to_camera, &to_camera, 1.0f);
    vec_set_length(&facing, joint_mtx + 0x10, -1.0f);
    dot = vec3_dot(&to_camera, &facing);
    if (triple_beam_facing_glow_min_dot < dot) {
        fx_billboard_draw(&pos, func_L01_00447470_0035DF68(triple_beam_facing_glow_color & 0xFFFFFF, triple_beam_facing_glow_color, dot * dot), D_L05_001DD7D8, D_L05_001DD7D4);
    }
}
/* localdecomp:end func_L05_0035DF68 */

/* localdecomp:start func_L05_0035E050 */
extern void moby_point_position(u8 *a0, s32 a1, u8 *a2);
extern void moby_joint_matrix(void *, s32, void *);
extern void vec4_transform(void *, void *, void *);
extern void fx_billboard_draw(void *, s32, f32, f32);
__asm__(".extern D_L05_001DD838, 8");
extern s32 triple_beam_joint_glow_joints[2];
__asm__(".extern D_L05_001DD810, 8");
extern u8 triple_beam_joint_glow_offsets[8];
__asm__(".extern D_L05_001DD830, 8");
extern s32 triple_beam_joint_glow_colors[2];
__asm__(".extern D_L05_001DD800, 8");
extern f32 D_L05_001DD800[2];
__asm__(".extern D_L05_001DD7F8, 8");
extern f32 D_L05_001DD7F8[2];

/* Draws two glow sprites on the moby a0, each at an offset from one of its joints. */
void triple_beam_joint_glows_draw(s32 moby)
{
    s32 i;
    vu0_v4 pos;
    u8 joint_mtx[0x40];
    vu0_v4 offset;

    for (i = 0; i < 2; i++) {
        moby_point_position((u8 *)moby, triple_beam_joint_glow_joints[i], (u8 *)&pos);
        moby_joint_matrix((void *)moby, triple_beam_joint_glow_joints[i], joint_mtx);
        vec4_transform(&offset, triple_beam_joint_glow_offsets + i * 0x10, joint_mtx);
        vec_add_ab(&pos, &pos, &offset);
        fx_billboard_draw(&pos, triple_beam_joint_glow_colors[i], D_L05_001DD800[i], D_L05_001DD7F8[i]);
    }
}
/* localdecomp:end func_L05_0035E050 */

/* localdecomp:start func_L05_0035E148 */
extern s32 coll_result[];
extern Vec4 collision_hit_point;
extern s32 coll_line(Vec4 *a0, Vec4 *a1, s32 a2, u8 *a3, s32 t0);
extern f32 fast_atan2(f32, f32);
extern f32 vec_length_xy(void *);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 vec_distance_xy(void *, void *);

/* Picks a movement point in pvars+0x2F0: the goal (pvars+0x300) if the line to it is clear,
   otherwise a clear point found by swinging the line left and right in 10 degree steps, at least
   minLen long. Meanwhile remembers in pvars+0x320 a far hit point as a fallback. */
void find_open_move_point(u8 *moby, f32 min_length) {
    Vec4 from;
    Vec4 goal;
    Vec4 probe;
    Vec4 dir;
    Vec4 to_hit;
    u8 *pvars;
    f32 sweep_deg;
    f32 yaw;
    f32 length;
    f32 sweep_rad;
    f32 hit_distance;

    pvars = *(u8 **)(moby + 0x68);
    *(u128_t *)(pvars + 0x2F0) = *(u128_t *)(pvars + 0x300);
    from.q = *(u128_t *)(moby + 0x10);
    goal.q = *(u128_t *)(pvars + 0x300);
    from.f[2] += *(f32 *)(pvars + 0x78);
    goal.f[2] += *(f32 *)(pvars + 0x78);
    if (!coll_line(&from, &goal, 16, moby, 0)) {
        return;
    }
    if (coll_result[6] != 0 && coll_result[6] == *(s32 *)(pvars + 0x230)) {
        return;
    }
    for (sweep_deg = 10.0f; sweep_deg <= 100.0f; sweep_deg += 10.0f) {
        vec_sub_ab(&dir, &goal, &from);
        yaw = fast_atan2(dir.f[0], dir.f[1]);
        length = vec_length_xy(&dir);
        if (length < min_length) {
            length = min_length;
        }
        sweep_rad = sweep_deg * 0.017453292f;
        probe.f[0] = fast_cos(angle_add(sweep_rad, yaw)) * length;
        probe.f[1] = fast_sin(angle_add(sweep_rad, yaw)) * length;
        probe.f[2] = 0.0f;
        vec_add_ab(&probe, &from, &probe);
        if (probe.f[0] < 0.0f) {
            probe.f[0] = 0.5f;
        }
        if (probe.f[1] < 0.0f) {
            probe.f[1] = 0.5f;
        }
        if (probe.f[2] < 0.0f) {
            probe.f[2] = 0.5f;
        }
        if (!coll_line(&from, &probe, 16, moby, 0)) {
            *(u128_t *)(pvars + 0x2F0) = probe.q;
            return;
        }
        if (coll_result[6] != 0 && coll_result[6] == *(s32 *)(pvars + 0x230)) {
            *(u128_t *)(pvars + 0x2F0) = probe.q;
        } else if (coll_result[6] != 0 && *(s16 *)(coll_result[6] + 0xAA) == *(s16 *)(moby + 0xAA)) {
            *(u128_t *)(pvars + 0x2F0) = *(u128_t *)(pvars + 0x220);
            return;
        }
        vec_sub_ab(&to_hit, moby + 0x10, &collision_hit_point);
        hit_distance = vec_length_xy(&to_hit);
        if (*(f32 *)(pvars + 0x2E8) < hit_distance && sweep_deg < 60.0f) {
            if (vec_distance_xy(&collision_hit_point, pvars + 0x300) < vec_distance_xy(pvars + 0x320, pvars + 0x300)) {
                *(f32 *)(pvars + 0x2E8) = hit_distance;
                *(u128_t *)(pvars + 0x320) = collision_hit_point.q;
            }
        }
        sweep_rad = -(sweep_deg * 0.017453292f);
        probe.f[0] = fast_cos(angle_add(sweep_rad, yaw)) * length;
        probe.f[1] = fast_sin(angle_add(sweep_rad, yaw)) * length;
        probe.f[2] = 0.0f;
        vec_add_ab(&probe, &from, &probe);
        if (probe.f[0] < 0.0f) {
            probe.f[0] = 0.5f;
        }
        if (probe.f[1] < 0.0f) {
            probe.f[1] = 0.5f;
        }
        if (probe.f[2] < 0.0f) {
            probe.f[2] = 0.5f;
        }
        if (!coll_line(&from, &probe, 16, moby, 0)) {
            *(u128_t *)(pvars + 0x2F0) = probe.q;
            return;
        }
        if (coll_result[6] != 0 && coll_result[6] == *(s32 *)(pvars + 0x230)) {
            *(u128_t *)(pvars + 0x2F0) = probe.q;
        } else if (coll_result[6] != 0 && *(s16 *)(coll_result[6] + 0xAA) == *(s16 *)(moby + 0xAA)) {
            *(u128_t *)(pvars + 0x2F0) = *(u128_t *)(pvars + 0x220);
            return;
        }
        vec_sub_ab(&to_hit, moby + 0x10, &collision_hit_point);
        hit_distance = vec_length_xy(&to_hit);
        if (*(f32 *)(pvars + 0x2E8) < hit_distance && sweep_deg < 60.0f) {
            *(f32 *)(pvars + 0x2E8) = hit_distance;
            *(u128_t *)(pvars + 0x320) = collision_hit_point.q;
        }
    }
}
/* localdecomp:end func_L05_0035E148 */

/* localdecomp:start func_L05_0035E5A8 */
extern s32 coll_hit_moby[];
extern s32 coll_line(Vec4 *a0, Vec4 *a1, s32 a2, u8 *a3, s32 t0);
/* If the line from the moby to its goal (pvars+0x300) is clear, or only hits the moby at
   pvars+0x230, copies the goal into pvars+0x2F0 and +0x310. */
void triple_beam_accept_clear_goal(u8 *moby) {
    Vec4 from;
    Vec4 goal;
    u8 *pvars;
    from.q = *(u128_t *)(moby + 16);
    pvars = *(u8 **)(moby + 104);
    goal.q = *(u128_t *)(pvars + 768);
    from.f[2] += *(f32 *)(pvars + 120);
    goal.f[2] += *(f32 *)(pvars + 120);
    if (!coll_line(&from, &goal, 16, moby, 0) || (coll_hit_moby[0] != 0 && coll_hit_moby[0] == *(s32 *)(pvars + 560))) {
        *(u128_t *)(pvars + 784) = *(u128_t *)(pvars + 752) = *(u128_t *)(pvars + 768);
    }
}
/* localdecomp:end func_L05_0035E5A8 */

/* localdecomp:start func_L05_0035E640 */
extern s32 coll_line(Vec4 *a0, Vec4 *a1, s32 a2, u8 *a3, s32 t0);
extern s32 coll_hit_moby[];
extern void moby_point_position(u8 *a0, s32 a1, u8 *a2);
/* Returns 1 if the line from joint point 6 to the point at pvars+0x220 is clear or only hits the
   moby at pvars+0x230, else 0. */
s32 triple_beam_target_visible(u8 *moby) {
    u8 joint_pos[16];
    u128_t target_pos;
    u8 *pvars;
    s32 hit_moby;
    pvars = *(u8 **)(moby + 104);
    moby_point_position(moby, 6, joint_pos);
    target_pos = *(u128_t *)(pvars + 544);
    if (((s32 (*)(u8 *moby, u128_t *a1, s32 a2, u8 *a3, s32 t0))coll_line)(joint_pos, &target_pos, 16, moby, 0) == 0) {
        return 1;
    }
    hit_moby = coll_hit_moby[0];
    if (hit_moby != 0) {
        if (hit_moby == *(s32 *)(pvars + 560)) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L05_0035E640 */

/* localdecomp:start func_L05_0035E6C8 */
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);

/* Checks the ground just ahead of the moby. Returns 0 if there is no big drop, 1 if the ground 3
   units ahead is high enough to cross to (its height goes to pvars+0x3AC), and 2 if it is not. */
s32 probe_ledge_ahead(u8 *moby) {
    u8 *pvars;
    vu0_v4 pos;
    vu0_v4 ahead;
    f32 ground_z;

    pos = *(vu0_v4 *)(moby + 0x10);
    pvars = *(u8 **)(moby + 0x68);
    ahead.x = fast_cos(*(f32 *)(moby + 0xF8)) * 0.1f;
    ahead.y = fast_sin(*(f32 *)(moby + 0xF8)) * 0.1f;
    ahead.z = 0.0f;
    vec_add_ab(&pos, &pos, &ahead);
    ground_z = raycast_down_height_front(&pos, 0, 0, 0.5f);
    if (ground_z < *(f32 *)(moby + 0x18)) {
        if (fabs_asm(ground_z - *(f32 *)(moby + 0x18)) > *(f32 *)(pvars + 0x7C)) {
            ahead.x = fast_cos(*(f32 *)(moby + 0xF8)) * 3.0f;
            ahead.y = fast_sin(*(f32 *)(moby + 0xF8)) * 3.0f;
            ahead.z = 0.0f;
            vec_add_ab(&pos, moby + 0x10, &ahead);
            ground_z = raycast_down_height_front(&pos, 0, 0, 1.0f);
            if (*(f32 *)(moby + 0x18) - 5.0f < ground_z) {
                *(f32 *)(pvars + 0x3AC) = ground_z;
                return 1;
            }
            return 2;
        }
    }
    return 0;
}
/* localdecomp:end func_L05_0035E6C8 */

/* localdecomp:start func_L05_0035E820 */
extern u8 *cuboids;
extern f32 vec_distance_xy(void *, void *);

/* Chooses among the four cuboids listed at pvars+0x3C0: any one farther from the point at
   pvars+0x220 than the current one (pvars+0x3D4) becomes current, the last such winning. */
void triple_beam_pick_far_cuboid(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 *cuboid_list = (s32 *)(pvars + 0x3C0);
    s32 *cursor;
    f32 current_distance;
    s32 i;
    s32 *current = cuboid_list + *(s32 *)(pvars + 0x3D4);
    current_distance = vec_distance_xy(cuboids + (*current << 7) + 0x30, pvars + 0x220);
    for (i = 0, cursor = cuboid_list; i < 4; i++) {
        s32 cuboid = *cursor++;
        if (cuboid != -1) {
            if (current_distance < vec_distance_xy(cuboids + (cuboid << 7) + 0x30, pvars + 0x220)) {
                *(s32 *)(pvars + 0x3D4) = i;
            }
        }
    }
}
/* localdecomp:end func_L05_0035E820 */

/* localdecomp:start func_L05_0035E8F0 */
typedef struct { s32 sphere_mask; s32 bits; s32 shield_mask; f32 health; } BreakablePart;
typedef struct { s32 pad[0x90 / 4]; BreakablePart e[8]; } BreakablePartsVars;
extern void moby_set_state(void *, s32, s32);
extern u8 *damage_queue_get(void *, s32, s32);
extern f32 moby_hit_damage(void *, void *);
extern s32 coll_sphere_push(void *, f32, s32, void *);
extern s32 func_L05_003F88B0(void);
extern void moby_hit_flash_start_front(void *, void *);
extern void small_blast_spawn(void *, void *, s32, f32, f32);
extern s32 moby_play_sound(s32, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void explosion_l04_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern void moby_remove(void *);
extern void moby_colour_pulse_update(void *, void *);

/* Update for a moby made of breakable parts. Damage on a part's collision spheres lowers its
   health once the parts shielding it are gone; a broken part sets its bits and throws debris.
   The moby explodes when no parts remain, if pvars+0x83 is set. */
void breakable_parts_update(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    BreakablePartsVars *parts = (BreakablePartsVars *)pvars;
    u8 *damage;
    f32 damage_amount;
    s32 sphere;
    s32 i;
    s32 j;
    s32 bit;
    vu0_v4 debris_vel;

    switch (moby[0x20]) {
    case 0:
        *(s32 *)(moby + 0x9C) = 0;
        *(u16 *)(moby + 0x7C) = 0;
        for (i = 0; i < pvars[0x80]; i++) {
            if (parts->e[i].sphere_mask != 0 && 0.0f < parts->e[i].health)
                *(u16 *)(moby + 0x7C) |= 1 << i;
        }
        if (pvars[0x84] != 0)
            *(u16 *)(moby + 0x34) |= 0x8000;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        damage = damage_queue_get(moby, -1, 0);
        damage_amount = moby_hit_damage(moby, damage);
        if (damage != 0 && damage_amount != 0.0f) {
            sphere = -1;
            if (coll_sphere_push(damage, 0.1f, 1, *(void **)(damage + 0x20)))
                sphere = func_L05_003F88B0();
            for (j = 0; j < pvars[0x80]; j++) {
                if (!((parts->e[j].sphere_mask >> sphere) & 1))
                    continue;
                if (parts->e[j].shield_mask & *(u16 *)(moby + 0x7C))
                    continue;
                moby_hit_flash_start_front(moby, pvars + 0x70);
                parts->e[j].health -= *(f32 *)(damage + 0x2C);
                if (parts->e[j].health <= 0.0f) {
                    parts->e[j].health = 0.0f;
                    *(s32 *)(moby + 0x9C) |= parts->e[j].bits;
                    small_blast_spawn(moby, damage, -1, 0.5f, 13.0f);
                    if ((s8)pvars[0x82] != -1)
                        moby_play_sound((s8)pvars[0x82], 0, moby);
                    vec_set_length(&debris_vel, damage + 0x10, 0.080000006f);
                    bit = 1 << j;
                    func_L01_00451FE0(moby, bit, &debris_vel, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
                    *(u16 *)(moby + 0x7C) &= ~bit;
                    while (pvars[0x80] != 0 && parts->e[pvars[0x80] - 1].health == 0.0f)
                        pvars[0x80]--;
                }
                moby[0xA8] = 0xFF;
                break;
            }
        }
        moby[0xA8] = 0xFF;
        if (pvars[0x80] == 0 && pvars[0x83] != 0) {
            if ((s8)pvars[0x81] != -1)
                moby_play_sound((s8)pvars[0x81], 0, moby);
            explosion_l04_spawn(moby + 0x10, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 1.0f, 20.0f, 1, 1, 0, 0);
            moby_remove(moby);
            return;
        }
        break;
    case 2:
        break;
    }
    moby_colour_pulse_update(moby, pvars + 0x70);
}
/* localdecomp:end func_L05_0035E8F0 */
