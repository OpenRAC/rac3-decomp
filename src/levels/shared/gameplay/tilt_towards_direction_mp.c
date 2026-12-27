#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/boot_elf_records.h"

/* localdecomp:start func_L39_005BC798 */
extern void vec3_cross(void *, void *, void *);
extern void vec4_transform(void *, void *, void *);
extern f32 vec3_dot(void *, void *);
extern f32 angle_spring(s32, f32, s32, f32, f32, f32, s32);
extern void mat4_from_mat3(void *dst, void *src);
extern f32 fast_atan2(f32 y, f32 x);
extern void mat4_from_euler_ee(void *dst, void *src);
extern void mat4_multiply(void *a, void *b, void *c);
extern void matrix_to_angles(void *, void *);
#include "vu0.h"

/* Tilts an orientation by a damped spring: measures the angle between the matrix's up axis and
   the given direction, springs towards it around the matching axis and writes the result to
   angles, keeping its z value. */
void tilt_towards_direction_mp(void *matrix, struct MatrixToAnglesRecord *angles, void *spring_rate, void *up, f32 gain, f32 damping, f32 max_rate) {
    f32 buf0[16];
    f32 buf1[16];
    f32 mat[16];
    f32 vec[4];
    f32 res[4];
    f32 tilt;
    f32 saved_z;
    f32 elevation;
    f32 t;
    f32 heading;
    f32 target_tilt;
    saved_z = angles->saved_z;
    tilt = 0.0f;
    mat4_from_mat3(mat, matrix);
    t = vec3_dot(up, mat + 8);
    target_tilt = fast_atan2(t, sqrt_asm(1.0f - t * t));
    vec3_cross(res, up, mat + 8);
    if (res[2] < 0.99f) {
        heading = fast_atan2(res[0], res[1]);
        vec[0] = 0.0f;
        vec[1] = 0.0f;
        vec[2] = -heading;
        mat4_from_euler_ee(buf1, vec);
        mat4_multiply(mat, buf1, mat);
        vec4_transform(res, res, buf1);
        elevation = fast_atan2(res[2], res[0]);
        vec[0] = 0.0f;
        vec[1] = -elevation;
        vec[2] = 0.0f;
        mat4_from_euler_ee(buf0, vec);
        mat4_multiply(mat, buf0, mat);
        vec4_transform(res, res, buf0);
    } else {
        heading = 0.0f;
        elevation = 0.0f;
    }
    angle_spring((s32)&tilt, target_tilt, (s32)spring_rate, gain, damping, max_rate, 0);
    vec[0] = 0.0f;
    vec[1] = 0.0f;
    vec[2] = tilt;
    mat4_from_euler_ee(buf1, vec);
    mat4_multiply(mat, buf1, mat);
    vec[1] = elevation;
    vec[2] = 0.0f;
    mat4_from_euler_ee(buf0, vec);
    mat4_multiply(mat, buf0, mat);
    vec[1] = 0.0f;
    vec[2] = heading;
    mat4_from_euler_ee(buf1, vec);
    mat4_multiply(mat, buf1, mat);
    matrix_to_angles(mat, angles);
    angles->saved_z = saved_z;
}
/* localdecomp:end func_L39_005BC798 */
