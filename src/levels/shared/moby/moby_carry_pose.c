#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/moby/moby_carry_pose.h"

/* localdecomp:start func_L01_0044C638 */
#include "vu0.h"

typedef int s128 __attribute__((mode(TI)));

extern u8 *moby_moving_collision(u8 *);
extern void matrix_from_angles(void *, void *);
extern void matrix_transpose_rotation(void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void mat4_multiply(void *, void *, void *);
extern void matrix_to_angles(void *, void *);

/* Carries a position and facing through a platform moby's motion this frame, writing the results
   to a4 and a5. Without a moving-collision record they are copied unchanged and it returns 0,
   else 1. */
s32 moby_carry_pose(s32 unused, u8 *platform, s128 *position, s128 *angles, s128 *position_out, s128 *angles_out) {
    s128 m0[4];
    s128 m1[4];
    s128 m2[4];
    u8 *collision = moby_moving_collision(platform);
    if (collision == 0) {
        *position_out = *position;
        *angles_out = *angles;
        return 0;
    }
    matrix_from_angles(m0, collision);
    vec_add_ba(position_out, position, collision + 16);
    vec_sub_ab(position_out, position_out, platform + 16);
    if (*(s32 *)(collision + 60) & 2) {
        matrix_from_angles(m2, collision + 32);
        matrix_transpose_rotation(m1, m2);
        vec_rotate_by_matrix(position_out, position_out, m1);
        vec_rotate_by_matrix(position_out, position_out, platform + 192);
    } else {
        vec_rotate_by_matrix(position_out, position_out, m0);
    }
    vec_add_ba(position_out, position_out, platform + 16);
    matrix_from_angles(m1, angles);
    mat4_multiply(m1, m0, m1);
    matrix_to_angles(m1, angles_out);
    return 1;
}
/* localdecomp:end func_L01_0044C638 */

/* localdecomp:start func_L01_0044C790 */

extern u8 *moby_moving_collision(u8 *);
extern void matrix_from_angles(void *, void *);
extern void matrix_transpose_rotation(void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);

/* Turns a vector by a platform moby's motion this frame, without moving it. Without a
   moving-collision record it is copied and 0 returned, else 1. */
s32 moby_carry_vector(s32 unused, u8 *platform, s128 *vector, s128 *vector_out) {
    s128 m0[4];
    s128 m1[4];
    s128 m2[4];
    u8 *collision = moby_moving_collision(platform);
    if (collision == 0) {
        *vector_out = *vector;
        return 0;
    }
    matrix_from_angles(m0, collision);
    if (*(s32 *)(collision + 60) & 2) {
        matrix_from_angles(m2, collision + 32);
        matrix_transpose_rotation(m1, m2);
        vec_rotate_by_matrix(vector_out, vector, m1);
        vec_rotate_by_matrix(vector_out, vector_out, platform + 192);
    } else {
        vec_rotate_by_matrix(vector_out, vector, m0);
    }
    return 1;
}
/* localdecomp:end func_L01_0044C790 */

/* localdecomp:start func_L01_0044C870 */
#include "vu0.h"


extern u8 *moby_moving_collision(u8 *);
extern void matrix_from_angles(void *, void *);
extern void matrix_transpose_rotation(void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);

/* Stores how far a platform moby's motion this frame moves the point. Returns 1, or 0 with a
   zero vector when the platform has no moving-collision record. */
s32 moby_carry_delta(s32 unused, u8 *platform, s128 *point, s128 *delta_out) {
    s128 m0[4];
    vu0_v4 carried;
    s128 m1[4];
    s128 m2[4];
    vu0_v4 t;
    vu0_q qa, qb;
    u8 *collision = moby_moving_collision(platform);
    if (collision == 0) {
        qzero(delta_out);
        return 0;
    }
    matrix_from_angles(m0, collision);
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(collision + 16)));
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)point));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(platform + 16)));
    __asm__("sqc2 %1, %0" : "=m"(t) : "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(carried) : "j"(qa));
    vec_sub_ab(&carried, &carried, &t);
    if (*(s32 *)(collision + 60) & 2) {
        matrix_from_angles(m2, collision + 32);
        matrix_transpose_rotation(m1, m2);
        vec_rotate_by_matrix(&carried, &carried, m1);
        vec_rotate_by_matrix(&carried, &carried, platform + 192);
    } else {
        vec_rotate_by_matrix(&carried, &carried, m0);
    }
    vec_add_ba(&carried, &carried, platform + 16);
    vec_sub_ba(delta_out, &carried, point);
    return 1;
}
/* localdecomp:end func_L01_0044C870 */

/* localdecomp:start func_L01_0044C998 */
#include "vu0.h"


extern u8 *moby_moving_collision(u8 *);
extern void matrix_from_angles(void *, void *);
extern void mat4_from_mat3(void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void mat4_multiply(void *, void *, void *);
extern void matrix_to_angles(void *, void *);
extern void vec_clamp_length(void *, f32);
extern s32 moby_pin_set_0044C998(s32 a0, u8 *a1, s128 *a2, s128 *a3, s128 *a4, s128 *a5);
extern u8 *hero_moby[];

/* Turns a pin (position and facing in a platform moby's frame) back into world space, so a rider
   stays put on it. Returns 0 without a moving-collision record, else 1. */
s32 moby_pin_apply(u8 *rider, u8 *platform, s128 *pin_position, s128 *pin_angles, s128 *position_out, s128 *angles_out) {
    s128 m0[4];
    s128 m1[4];
    s128 v;
    u8 *collision = moby_moving_collision(platform);
    if (collision == 0) {
        return 0;
    }
    if (*(s32 *)(collision + 60) & 0x40) {
        matrix_from_angles(m0, platform + 240);
    } else {
        mat4_from_mat3(m0, platform + 192);
    }
    vec_rotate_by_matrix(position_out, pin_position, m0);
    vec_add_ba(position_out, position_out, platform + 16);
    matrix_from_angles(m1, pin_angles);
    mat4_multiply(m1, m0, m1);
    matrix_to_angles(m1, angles_out);
    if (*(s32 *)(collision + 60) & 4) {
        vec_add_ba(position_out, position_out, collision + 16);
        moby_pin_set_0044C998((s32)rider, platform, position_out, angles_out, pin_position, pin_angles);
        return 1;
    }
    if (rider == hero_moby[0]) {
        return 1;
    }
    if (rider[0x22] < platform[0x22]) {
        v = *(s128 *)(collision + 16);
        vec_clamp_length(&v, 1.0f);
        vec_add_ab(position_out, position_out, &v);
    }
    return 1;
}
/* localdecomp:end func_L01_0044C998 */

/* localdecomp:start func_L01_0044CB18 */
#include "vu0.h"


extern u8 *moby_moving_collision(u8 *);
extern void matrix_from_angles(void *, void *);
extern void matrix_transpose_rotation(void *, void *);
extern void vec4_transform(void *, void *, void *);
extern void mat4_multiply(void *, void *, void *);
extern void matrix_to_angles(void *, void *);

/* Takes a pin: converts a world position and facing into a platform moby's own frame. Returns 0
   without a moving-collision record, else 1. */
s32 moby_pin_set(s32 unused, u8 *platform, s128 *position, s128 *angles, s128 *pin_position, s128 *pin_angles) {
    s128 m0[4];
    vu0_v4 offset;
    s128 m1[4];
    u8 *collision = moby_moving_collision(platform);
    if (collision == 0) {
        return 0;
    }
    if (*(s32 *)(collision + 60) & 0x40) {
        matrix_from_angles(m0, platform + 240);
        matrix_transpose_rotation(m0, m0);
    } else {
        matrix_transpose_rotation(m0, platform + 192);
    }
    vec_sub_ab(&offset, position, platform + 16);
    vec4_transform(pin_position, &offset, m0);
    matrix_from_angles(m1, angles);
    mat4_multiply(m1, m0, m1);
    matrix_to_angles(m1, pin_angles);
    return 1;
}
/* localdecomp:end func_L01_0044CB18 */
