#include "common.h"
#include "names/frontbin.h"
#include "structs/frontbin_records.h"
#include "structs/boot_elf_records.h"
#include "structs/math_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void matrix_rotation_to_quaternion(void *, void *);
extern void matrix_rotation_to_quaternion();
extern void quaternion_from_axis_angle(f32 *, void *, f32);
extern f32 approach_float(f32 *, f32, f32);
extern f32 lerp(f32, f32, f32);
extern f32 approach_eased(f32 *, f32 *, f32, f32, f32, f32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003C3FC0 */
extern s32 quat_multiply();
extern void quat_from_axis_rotation(void *, s32, f32);
/* Builds in out_quat the quaternion for three rotation angles: one quaternion per axis (x, y,
   z), multiplied together. */
void matrix_from_angles_xyz(s32 *out_quat, struct MatrixFromAnglesXyzAngles *angles) {
    s32 axis_quats[12];

    quat_from_axis_rotation(&axis_quats[8], 0, (angles->unk_00));
    quat_from_axis_rotation(&axis_quats[4], 1, (angles->unk_04));
    quat_from_axis_rotation(axis_quats, 2, (angles->unk_08));
    ((s32 (*)())quat_multiply)(out_quat, &axis_quats[8], &axis_quats[4]);
    ((s32 (*)())quat_multiply)(out_quat, out_quat, axis_quats);
}
/* localdecomp:end func_003C3FC0 */

LINKER_REMNANT("asm/remnants", func_003C4058);

/* localdecomp:start func_003C4088 */
/* Linear interpolation: a + (b - a) * t. */
f32 lerp(f32 from, f32 to, f32 t) {
    return from + (to - from) * t;
}
/* localdecomp:end func_003C4088 */

/* localdecomp:start func_003C4098 */
/* Linearly interpolates all four components from first to second by fraction. */
void math_lerp_vec4(vu0_v4 *output, vu0_v4 first, vu0_v4 second, f32 fraction) {
    output->x = lerp(first.x, second.x, fraction);
    output->y = lerp(first.y, second.y, fraction);
    output->z = lerp(first.z, second.z, fraction);
    output->w = lerp(first.w, second.w, fraction);
}
/* localdecomp:end func_003C4098 */

LINKER_REMNANT("asm/remnants", func_003C4130);

/* localdecomp:start func_003C4138 */
#include "vu0.h"
/* Moves *value towards target by at most max_step and returns the distance still left. */
f32 approach_float(f32 *value, f32 target, f32 max_step) {
    f32 moved;
    f32 step;
    f32 limit;

    limit = max_step;
    step = target - *value;
    if ((limit < step) || (limit = -limit, (step < limit))) {
        step = limit;
    }
    moved = *value + step;
    *value = moved;
    { f32 r; r = fabs_asm(target - moved); return r; }
}
/* localdecomp:end func_003C4138 */

LINKER_REMNANT("asm/remnants", func_003C4188);

/* localdecomp:start func_003C41A0 */
#include "vu0.h"
/* Moves *value towards target with acceleration and braking: speeds up towards sqrt(2 * decel *
   distance), at most max_speed, and slows so as not to overshoot. Returns the distance moved
   this call. */
f32 approach_eased(f32 *value, f32 *speed, f32 target, f32 accel, f32 decel, f32 max_speed) {
    f32 error = target - *value;
    f32 v;
    if (*speed == 0.0f && error == 0.0f) return 0.0f;
    v = *speed;
    if (0.0f <= v * error) {
        f32 stop_distance = v * v / decel * 0.5f;
        if (__builtin_fabsf(error) < stop_distance) {
            if (stop_distance < __builtin_fabsf(error) + __builtin_fabsf(v)) {
                v = decel;
                approach_float(speed, 0.0f, v);
            } else {
                v = decel * 1.1f;
                approach_float(speed, 0.0f, v);
            }
        } else {
            /* error may be negative here; the PS2's square root takes the magnitude, and the
               sign is put back below. */
            f32 wanted_speed = sqrt_asm((decel + decel) * error);
            if (max_speed < wanted_speed) wanted_speed = max_speed;
            v = accel;
            if (error < 0.0f) {
                approach_float(speed, -wanted_speed, v);
            } else {
                approach_float(speed, wanted_speed, v);
            }
        }
        if (__builtin_fabsf(*speed) < __builtin_fabsf(error)) {
            *value = *value + *speed;
            return *speed;
        }
        *value = target;
        return error;
    } else {
#ifdef VERSION_KR
        if (0.0f <= v) v = v - decel;
        else v = v + decel;
#else
        if (v < 0.0f) v = v + decel;
        else v = v - decel;
#endif
        *speed = v;
        *value = *value + v;
        return *speed;
    }
}
/* localdecomp:end func_003C41A0 */

LINKER_REMNANT("asm/remnants", func_003C4348);

/* localdecomp:start func_003C4360 */
#include "vu0.h"
/* Updates *speed for closing the signed distance error, with acceleration, braking and a speed
   limit, without moving anything: the same rule as `approach_eased`. The speed is clamped so that
   one step does not pass the target. */
void approach_eased_speed(f32 *speed, f32 error, f32 accel, f32 decel, f32 max_speed) {
    f32 v;
    if (error == 0.0f && *speed == 0.0f) return;
    if (0.0f <= *speed * error && error != 0.0f) {
        f32 stop_distance;
        stop_distance = *speed * *speed / decel * 0.5f;
        v = *speed;
        if (__builtin_fabsf(error) < stop_distance) {
            if (stop_distance < __builtin_fabsf(error) + __builtin_fabsf(v)) {
                v = decel;
                approach_float(speed, 0.0f, v);
            } else {
                v = decel * 1.1f;
                approach_float(speed, 0.0f, v);
            }
        } else {
            f32 wanted_speed;
            wanted_speed = sqrt_asm((decel + decel) * error);
            if (max_speed < wanted_speed) wanted_speed = max_speed;
            v = accel;
            if (error < 0.0f) {
                approach_float(speed, -wanted_speed, v);
            } else {
                approach_float(speed, wanted_speed, v);
            }
        }
        if (__builtin_fabsf(*speed) < __builtin_fabsf(error)) return;
        *speed = error;
    } else {
        v = *speed;
#ifdef VERSION_KR
        if (0.0f <= v) v = v - decel;
        else v = v + decel;
#else
        if (v < 0.0f) v = v + decel;
        else v = v - decel;
#endif
        *speed = v;
        if (error < 0.0f && v < error) *speed = error;
        else if (0.0f < error && error < *speed) *speed = error;
    }
}
/* localdecomp:end func_003C4360 */
TEXT_PADDING(2);

LINKER_REMNANT("asm/remnants", func_003C4538);

LINKER_REMNANT("asm/remnants", func_003C4598);

extern QuatFromEulerQuatNextAxisTable quat_next_axis;
/* localdecomp:start func_003C45A0 */
/*
 * Only the nops before its two sqrt.s and two div.s differ (row 2 2 2 0, as the twin's boot_elf
 * row: the compiler already gives the last div.s its 2 nops): DIVS.
 */
#include "vu0.h"
/* Converts the rotation part of a matrix (rows 4 floats apart) to a quaternion, choosing the
   largest diagonal term when the trace is not positive. From boot_elf's `matrix_to_quaternion`. */
void matrix_to_quaternion(void *quat_out, void *matrix_in) {
    QuatFromEulerQuatNextAxisTable next = quat_next_axis;
    f32 rotation[3][3];
    f32 *quat = quat_out;
    struct MatrixToQuaternionRecord2 *matrix = matrix_in;
    f32 trace = matrix->unk_00 + matrix->unk_14 + matrix->unk_28;
    f32 root;
    s32 i,j,k;
    if (trace > 0.0f) {
        root = sqrt_asm(trace+1.0f);
        quat[3] = root*0.5f;
        root = 0.5f/root;
        quat[0] = (matrix->unk_24-matrix->unk_18)*root;
        quat[1] = (matrix->unk_08-matrix->unk_20)*root;
        quat[2] = (matrix->unk_10-matrix->unk_04)*root;
    } else {
        rotation[0][0]=matrix->unk_00; rotation[0][1]=matrix->unk_04; rotation[0][2]=matrix->unk_08;
        rotation[1][0]=matrix->unk_10; rotation[1][1]=matrix->unk_14; rotation[1][2]=matrix->unk_18;
        rotation[2][0]=matrix->unk_20; rotation[2][1]=matrix->unk_24; rotation[2][2]=matrix->unk_28;
        i=0;
        if (matrix->unk_00<matrix->unk_14) i=1;
        if (rotation[i][i]<matrix->unk_28) i=2;
        j=next.v[i]; k=next.v[j];
        root=sqrt_asm(rotation[i][i]-(rotation[j][j]+rotation[k][k])+1.0f);
        quat[i]=root*0.5f;
        if (root!=0.0f) root=0.5f/root;
        quat[3]=(rotation[k][j]-rotation[j][k])*root;
        quat[j]=(rotation[j][i]+rotation[i][j])*root;
        quat[k]=(rotation[k][i]+rotation[i][k])*root;
    }
}
/* localdecomp:end func_003C45A0 */

/* localdecomp:start func_003C47E8 */
extern void mat4_from_mat3(void *, void *);
extern void matrix_to_quaternion(void *, void *);
extern void copy_matrix_rows3(void *, void *);
/* Stores the rotation of a matrix as a quaternion: converts a copy of the rotation, then passes
   the matrix and the copy to `copy_matrix_rows3`. */
void matrix_rotation_to_quaternion(void *quat, void *matrix) {
    u8 rotation[0x40];
    mat4_from_mat3(rotation, matrix);
    matrix_to_quaternion(quat, rotation);
    copy_matrix_rows3(matrix, rotation);
}
/* localdecomp:end func_003C47E8 */

LINKER_REMNANT("asm/remnants", func_003C4838);

/* localdecomp:start func_003C4840 */
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);
extern void vec_scale(f32 *, void *, f32);
/* Builds the quaternion for a turn of angle radians about a unit axis. */
void quaternion_from_axis_angle(f32 *quat, void *axis, f32 angle) {
    f32 half_angle = angle * 0.5f;
    vec_scale(quat, axis, fast_sin(half_angle));
    quat[3] = fast_cos(half_angle);
}
/* localdecomp:end func_003C4840 */
