#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/math/quat_from_euler.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void matrix_rotation_to_quaternion(void *, void *);
extern void matrix_rotation_to_quaternion();
extern void quaternion_from_axis_angle(f32 *, void *, f32);
extern f32 approach_float(f32 *, f32, f32);
extern f32 lerp(f32, f32, f32);
extern f32 approach_eased(f32 *, f32 *, f32, f32, f32, f32);
/* --- end of declarations from other files --- */

/* declarations of 3C3CD8.c's earlier functions */
extern void vec_scale(f32 *, void *, f32);
extern void mat4_from_mat3();
extern f32 fast_cos(f32);
extern f32 fast_cos (f32);

/* localdecomp:start func_003C4378 */
extern s32 quat_multiply();
extern void quat_from_axis_rotation(void *, s32, f32);
/* Builds a quaternion from the three rotation angles (x, y, z) at arg1 by composing one rotation
   per axis. */
void matrix_from_angles_xyz(s32 *quat, void *angles) {
    s32 axis_quats[12];

    quat_from_axis_rotation(&axis_quats[8], 0, (*(f32 *)((u8 *)angles + 0)));
    quat_from_axis_rotation(&axis_quats[4], 1, (*(f32 *)((u8 *)angles + 4)));
    quat_from_axis_rotation(axis_quats, 2, (*(f32 *)((u8 *)angles + 8)));
    ((s32 (*)())quat_multiply)(quat, &axis_quats[8], &axis_quats[4]);
    ((s32 (*)())quat_multiply)(quat, quat, axis_quats);
}
/* localdecomp:end func_003C4378 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C4410);

/* localdecomp:start func_003C4440 */
/* Linear interpolation from a to b by t. */
f32 lerp(f32 a, f32 b, f32 t) {
    return a + (b - a) * t;
}
/* localdecomp:end func_003C4440 */

/* localdecomp:start func_003C4450 */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vector_003BEB58;
extern f32 lerp(f32, f32, f32);
/* Interpolates all four components from first to second by fraction and writes the result to
   output. */
void math_lerp_vec4(Vector_003BEB58 *output, Vector_003BEB58 first, Vector_003BEB58 second, f32 fraction) {
    output->x = lerp(first.x, second.x, fraction);
    output->y = lerp(first.y, second.y, fraction);
    output->z = lerp(first.z, second.z, fraction);
    output->w = lerp(first.w, second.w, fraction);
}
/* localdecomp:end func_003C4450 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C44E8);

/* localdecomp:start func_003C44F0 */
#include "vu0.h"
/* Moves *value toward target by at most max_step and returns the distance still remaining. */
f32 approach_float(f32 *value, f32 target, f32 max_step) {
    f32 new_value;
    f32 step;
    f32 limit;

    limit = max_step;
    step = target - *value;
    if ((limit < step) || (limit = -limit, (step < limit))) {
        step = limit;
    }
    new_value = *value + step;
    *value = new_value;
    { f32 r; r = fabs_asm(target - new_value); return r; }
}
/* localdecomp:end func_003C44F0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C4540);

/* localdecomp:start func_003C4558 */
/* from rac3-uya-decomp's func_003C4420 */
#include "vu0.h"
/* Moves *pos toward target with a velocity that accelerates by accel, is capped at max_speed and
   brakes at decel so as to stop there. Returns the distance moved this tick, or 0 when already
   at rest on the target. */
f32 approach_eased(f32 *pos, f32 *vel, f32 target, f32 accel, f32 decel, f32 max_speed) {
    f32 distance = target - *pos;
    f32 step;
    if (*vel == 0.0f && distance == 0.0f) return 0.0f;
    step = *vel;
    if (0.0f <= step * distance) {
        f32 stop_distance = step * step / decel * 0.5f;
        if (__builtin_fabsf(distance) < stop_distance) {
            if (stop_distance < __builtin_fabsf(distance) + __builtin_fabsf(step)) {
                step = decel;
                approach_float(vel, 0.0f, step);
            } else {
                step = decel * 1.1f;
                approach_float(vel, 0.0f, step);
            }
        } else {
            f32 speed = sqrt_asm((decel + decel) * distance);
            if (max_speed < speed) speed = max_speed;
            step = accel;
            if (distance < 0.0f) {
                approach_float(vel, -speed, step);
            } else {
                approach_float(vel, speed, step);
            }
        }
        if (__builtin_fabsf(*vel) < __builtin_fabsf(distance)) {
            *pos = *pos + *vel;
            return *vel;
        }
        *pos = target;
        return distance;
    } else {
        if (step < 0.0f) step = step + decel;
        else step = step - decel;
        *vel = step;
        *pos = *pos + step;
        return *vel;
    }
}
/* localdecomp:end func_003C4558 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C4700);

/* localdecomp:start func_003C4718 */
#include "vu0.h"
/* Updates the velocity needed to cover the remaining distance d: accelerates by accel up to
   max_speed and brakes at decel. The velocity is trimmed so it does not overshoot. */
void approach_eased_speed(f32 *vel, f32 distance, f32 accel, f32 decel, f32 max_speed) {
    f32 step;
    if (distance == 0.0f && *vel == 0.0f) return;
    if (0.0f <= *vel * distance && distance != 0.0f) {
        f32 stop_distance;
        stop_distance = *vel * *vel / decel * 0.5f;
        step = *vel;
        if (__builtin_fabsf(distance) < stop_distance) {
            if (stop_distance < __builtin_fabsf(distance) + __builtin_fabsf(step)) {
                step = decel;
                approach_float(vel, 0.0f, step);
            } else {
                step = decel * 1.1f;
                approach_float(vel, 0.0f, step);
            }
        } else {
            f32 speed;
            speed = sqrt_asm((decel + decel) * distance);
            if (max_speed < speed) speed = max_speed;
            step = accel;
            if (distance < 0.0f) {
                approach_float(vel, -speed, step);
            } else {
                approach_float(vel, speed, step);
            }
        }
        if (__builtin_fabsf(*vel) < __builtin_fabsf(distance)) return;
        *vel = distance;
    } else {
        step = *vel;
        if (step < 0.0f) step = step + decel;
        else step = step - decel;
        *vel = step;
        if (distance < 0.0f && step < distance) *vel = distance;
        else if (0.0f < distance && distance < *vel) *vel = distance;
    }
}
/* localdecomp:end func_003C4718 */
TEXT_PADDING(2);

LINKER_REMNANT("asm/boot_elf/remnants", func_003C48F0);

LINKER_REMNANT("asm/boot_elf/remnants", func_003C4950);

typedef struct { s32 v[3]; } QuatNextAxisTable;
extern QuatNextAxisTable quat_next_axis_table;
/* localdecomp:start func_003C4958 */
#include "vu0.h"
/* Converts the rotation part of a 4-float-wide row matrix to a quaternion (x, y, z, w), taking
   the largest diagonal element when the trace is not positive. */
void matrix_to_quaternion(void *quat_out, void *matrix_in) {
    QuatNextAxisTable next_axis = quat_next_axis_table;
    f32 m[3][3];
    f32 *quat = quat_out;
    f32 *matrix = matrix_in;
    f32 trace = matrix[0] + matrix[5] + matrix[10];
    f32 s;
    s32 i,j,k;
    if (trace > 0.0f) {
        s = sqrt_asm(trace+1.0f);
        quat[3] = s*0.5f;
        s = 0.5f/s;
        quat[0] = (matrix[9]-matrix[6])*s;
        quat[1] = (matrix[2]-matrix[8])*s;
        quat[2] = (matrix[4]-matrix[1])*s;
    } else {
        m[0][0]=matrix[0]; m[0][1]=matrix[1]; m[0][2]=matrix[2];
        m[1][0]=matrix[4]; m[1][1]=matrix[5]; m[1][2]=matrix[6];
        m[2][0]=matrix[8]; m[2][1]=matrix[9]; m[2][2]=matrix[10];
        i=0;
        if (matrix[0]<matrix[5]) i=1;
        if (m[i][i]<matrix[10]) i=2;
        j=next_axis.v[i]; k=next_axis.v[j];
        s=sqrt_asm(m[i][i]-(m[j][j]+m[k][k])+1.0f);
        quat[i]=s*0.5f;
        if (s!=0.0f) s=0.5f/s;
        quat[3]=(m[k][j]-m[j][k])*s;
        quat[j]=(m[j][i]+m[i][j])*s;
        quat[k]=(m[k][i]+m[i][k])*s;
    }
}
/* localdecomp:end func_003C4958 */

/* localdecomp:start func_003C4BA0 */
extern void mat4_from_mat3(void *, void *);
extern void matrix_to_quaternion(void *, void *);
extern void copy_matrix_rows3(void *, void *);
/* Writes to a the quaternion of the matrix at b, working on a copy of the matrix that is then
   copied back. */
void matrix_rotation_to_quaternion(void *quat, void *matrix) {
    u8 copy[0x40];
    mat4_from_mat3(copy, matrix);
    matrix_to_quaternion(quat, copy);
    copy_matrix_rows3(matrix, copy);
}
/* localdecomp:end func_003C4BA0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C4BF0);

/* localdecomp:start func_003C4BF8 */
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);
extern void vec_scale(f32 *, void *, f32);
/* Builds the quaternion for a rotation of angle radians about axis. */
void quaternion_from_axis_angle(f32 *quat, void *axis, f32 angle) {
    f32 half_angle = angle * 0.5f;
    vec_scale(quat, axis, fast_sin(half_angle));
    quat[3] = fast_cos(half_angle);
}
/* localdecomp:end func_003C4BF8 */
