#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/moby/moby_carry_pose.h"
#include "structs/moby.h"
#include "structs/shared_moby_records.h"

/* localdecomp:start func_L01_0044C638 */
#include "vu0.h"


extern u8 *moby_moving_collision(u8 *);
extern void matrix_from_angles(void *, void *);
extern void matrix_transpose_rotation(void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void mat4_multiply(void *, void *, void *);
extern void matrix_to_angles(void *, void *);

/* Carries a position and facing through a platform moby's motion this frame, writing the results
   to a4 and a5. Without a moving-collision record they are copied unchanged and it returns 0,
   else 1. */
s32 moby_carry_pose(s32 unused, u8 *platform, vu0_q *position, vu0_q *angles, vu0_q *position_out, vu0_q *angles_out) {
    vu0_q m0[4];
    vu0_q m1[4];
    vu0_q m2[4];
    struct MobyCarryPoseCollision *collision = moby_moving_collision(platform);
    if (collision == 0) {
        *position_out = *position;
        *angles_out = *angles;
        return 0;
    }
    matrix_from_angles(m0, collision);
    vec_add_ba(position_out, position, &collision->unk_10);
    vec_sub_ab(position_out, position_out, platform + 16);
    if (collision->unk_3C & 2) {
        matrix_from_angles(m2, collision->unk_20);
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


/* Turns a vector by a platform moby's motion this frame, without moving it. Without a
   moving-collision record it is copied and 0 returned, else 1. */
s32 moby_carry_vector(s32 unused, u8 *platform, vu0_q *vector, vu0_q *vector_out) {
    vu0_q m0[4];
    vu0_q m1[4];
    vu0_q m2[4];
    struct MobyCarryPoseCollision *collision = moby_moving_collision(platform);
    if (collision == 0) {
        *vector_out = *vector;
        return 0;
    }
    matrix_from_angles(m0, collision);
    if (collision->unk_3C & 2) {
        matrix_from_angles(m2, collision->unk_20);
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


/* Stores how far a platform moby's motion this frame moves the point. Returns 1, or 0 with a
   zero vector when the platform has no moving-collision record. */
s32 moby_carry_delta(s32 unused, struct Moby *platform, vu0_q *point, vu0_q *delta_out) {
    vu0_q m0[4];
    vu0_v4 carried;
    vu0_q m1[4];
    vu0_q m2[4];
    vu0_v4 t;
    vu0_q qa, qb;
    struct MobyCarryPoseCollision *collision = moby_moving_collision(platform);
    if (collision == 0) {
        qzero(delta_out);
        return 0;
    }
    matrix_from_angles(m0, collision);
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(collision->unk_10));
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)point));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(platform->position));
    __asm__("sqc2 %1, %0" : "=m"(t) : "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(carried) : "j"(qa));
    vec_sub_ab(&carried, &carried, &t);
    if (collision->unk_3C & 2) {
        matrix_from_angles(m2, collision->unk_20);
        matrix_transpose_rotation(m1, m2);
        vec_rotate_by_matrix(&carried, &carried, m1);
        vec_rotate_by_matrix(&carried, &carried, platform->matrix);
    } else {
        vec_rotate_by_matrix(&carried, &carried, m0);
    }
    vec_add_ba(&carried, &carried, &platform->position);
    vec_sub_ba(delta_out, &carried, point);
    return 1;
}
/* localdecomp:end func_L01_0044C870 */

/* localdecomp:start func_L01_0044C998 */
#include "vu0.h"


extern void mat4_from_mat3(void *, void *);
extern void vec_clamp_length(void *, f32);
extern s32 moby_pin_set_0044C998(s32 a0, u8 *a1, vu0_q *a2, vu0_q *a3, vu0_q *a4, vu0_q *a5);
extern u8 *hero_moby[];

/* Turns a pin (position and facing in a platform moby's frame) back into world space, so a rider
   stays put on it. Returns 0 without a moving-collision record, else 1. */
s32 moby_pin_apply(u8 *rider, u8 *platform, vu0_q *pin_position, vu0_q *pin_angles, vu0_q *position_out, vu0_q *angles_out) {
    vu0_q m0[4];
    vu0_q m1[4];
    vu0_q v;
    struct MobyPinApplyCollision *collision = moby_moving_collision(platform);
    if (collision == 0) {
        return 0;
    }
    if (collision->unk_3C & 0x40) {
        matrix_from_angles(m0, platform + 240);
    } else {
        mat4_from_mat3(m0, platform + 192);
    }
    vec_rotate_by_matrix(position_out, pin_position, m0);
    vec_add_ba(position_out, position_out, platform + 16);
    matrix_from_angles(m1, pin_angles);
    mat4_multiply(m1, m0, m1);
    matrix_to_angles(m1, angles_out);
    if (collision->unk_3C & 4) {
        vec_add_ba(position_out, position_out, &collision->unk_10);
        moby_pin_set_0044C998((s32)rider, platform, position_out, angles_out, pin_position, pin_angles);
        return 1;
    }
    if (rider == hero_moby[0]) {
        return 1;
    }
    if (rider[0x22] < platform[0x22]) {
        v = *(vu0_q *)&collision->unk_10;
        vec_clamp_length(&v, 1.0f);
        vec_add_ab(position_out, position_out, &v);
    }
    return 1;
}
/* localdecomp:end func_L01_0044C998 */

/* localdecomp:start func_L01_0044CB18 */
#include "vu0.h"


extern void vec4_transform(void *, void *, void *);

/* Takes a pin: converts a world position and facing into a platform moby's own frame. Returns 0
   without a moving-collision record, else 1. */
s32 moby_pin_set(s32 unused, u8 *platform, vu0_q *position, vu0_q *angles, vu0_q *pin_position, vu0_q *pin_angles) {
    vu0_q m0[4];
    vu0_v4 offset;
    vu0_q m1[4];
    struct MobyCarryPoseCollision *collision = (struct MobyCarryPoseCollision *)moby_moving_collision(platform);
    if (collision == 0) {
        return 0;
    }
    if (collision->unk_3C & 0x40) {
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
