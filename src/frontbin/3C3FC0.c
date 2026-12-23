#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void func_003C47E8(void *, void *);
extern void func_003C47E8();
extern void func_003C4840(f32 *, void *, f32);
extern f32 func_003C4138(f32 *, f32, f32);
extern f32 func_003C4088(f32, f32, f32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern f32 func_003C41A0(f32 *, f32 *, f32, f32, f32, f32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003C3FC0 */
extern s32 func_0038D688();
extern void func_0038D750(void *, s32, f32);
/* Builds in out_quat the quaternion for three rotation angles: one quaternion per axis (x, y,
   z), multiplied together. */
void func_003C3FC0(s32 *out_quat, void *angles) {
    s32 axis_quats[12];

    func_0038D750(&axis_quats[8], 0, (*(f32 *)((u8 *)angles + 0)));
    func_0038D750(&axis_quats[4], 1, (*(f32 *)((u8 *)angles + 4)));
    func_0038D750(axis_quats, 2, (*(f32 *)((u8 *)angles + 8)));
    ((s32 (*)())func_0038D688)(out_quat, &axis_quats[8], &axis_quats[4]);
    ((s32 (*)())func_0038D688)(out_quat, out_quat, axis_quats);
}
/* localdecomp:end func_003C3FC0 */

LINKER_REMNANT("asm/remnants", func_003C4058);

/* localdecomp:start func_003C4088 */
/* Linear interpolation: a + (b - a) * t. */
f32 func_003C4088(f32 from, f32 to, f32 t) {
    return from + (to - from) * t;
}
/* localdecomp:end func_003C4088 */

/* localdecomp:start func_003C4098 */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vector_003BEB58;
extern f32 func_003C4088(f32, f32, f32);
/* Linearly interpolates all four components from first to second by fraction. */
void func_003C4098(Vector_003BEB58 *output, Vector_003BEB58 first, Vector_003BEB58 second, f32 fraction) {
    output->x = func_003C4088(first.x, second.x, fraction);
    output->y = func_003C4088(first.y, second.y, fraction);
    output->z = func_003C4088(first.z, second.z, fraction);
    output->w = func_003C4088(first.w, second.w, fraction);
}
/* localdecomp:end func_003C4098 */

LINKER_REMNANT("asm/remnants", func_003C4130);

/* localdecomp:start func_003C4138 */
#include "vu0.h"
/* Moves *value towards target by at most max_step and returns the distance still left. */
f32 func_003C4138(f32 *value, f32 target, f32 max_step) {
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
f32 func_003C41A0(f32 *value, f32 *speed, f32 target, f32 accel, f32 decel, f32 max_speed) {
    f32 error = target - *value;
    f32 v;
    if (*speed == 0.0f && error == 0.0f) return 0.0f;
    v = *speed;
    if (0.0f <= v * error) {
        f32 stop_distance = v * v / decel * 0.5f;
        if (__builtin_fabsf(error) < stop_distance) {
            if (stop_distance < __builtin_fabsf(error) + __builtin_fabsf(v)) {
                v = decel;
                func_003C4138(speed, 0.0f, v);
            } else {
                v = decel * 1.1f;
                func_003C4138(speed, 0.0f, v);
            }
        } else {
            /* error may be negative here; the PS2's square root takes the magnitude, and the
               sign is put back below. */
            f32 wanted_speed = sqrt_asm((decel + decel) * error);
            if (max_speed < wanted_speed) wanted_speed = max_speed;
            v = accel;
            if (error < 0.0f) {
                func_003C4138(speed, -wanted_speed, v);
            } else {
                func_003C4138(speed, wanted_speed, v);
            }
        }
        if (__builtin_fabsf(*speed) < __builtin_fabsf(error)) {
            *value = *value + *speed;
            return *speed;
        }
        *value = target;
        return error;
    } else {
        if (v < 0.0f) v = v + decel;
        else v = v - decel;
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
   limit, without moving anything: the same rule as func_003C41A0. The speed is clamped so that
   one step does not pass the target. */
void func_003C4360(f32 *speed, f32 error, f32 accel, f32 decel, f32 max_speed) {
    f32 v;
    if (error == 0.0f && *speed == 0.0f) return;
    if (0.0f <= *speed * error && error != 0.0f) {
        f32 stop_distance;
        stop_distance = *speed * *speed / decel * 0.5f;
        v = *speed;
        if (__builtin_fabsf(error) < stop_distance) {
            if (stop_distance < __builtin_fabsf(error) + __builtin_fabsf(v)) {
                v = decel;
                func_003C4138(speed, 0.0f, v);
            } else {
                v = decel * 1.1f;
                func_003C4138(speed, 0.0f, v);
            }
        } else {
            f32 wanted_speed;
            wanted_speed = sqrt_asm((decel + decel) * error);
            if (max_speed < wanted_speed) wanted_speed = max_speed;
            v = accel;
            if (error < 0.0f) {
                func_003C4138(speed, -wanted_speed, v);
            } else {
                func_003C4138(speed, wanted_speed, v);
            }
        }
        if (__builtin_fabsf(*speed) < __builtin_fabsf(error)) return;
        *speed = error;
    } else {
        v = *speed;
        if (v < 0.0f) v = v + decel;
        else v = v - decel;
        *speed = v;
        if (error < 0.0f && v < error) *speed = error;
        else if (0.0f < error && error < *speed) *speed = error;
    }
}
/* localdecomp:end func_003C4360 */
TEXT_PADDING(2);

LINKER_REMNANT("asm/remnants", func_003C4538);

LINKER_REMNANT("asm/remnants", func_003C4598);

typedef struct { s32 v[3]; } N3_3BF058;
extern N3_3BF058 D_001D9118;
/* localdecomp:start func_003C45A0 */
/* func_003C45A0: the boot_elf twin func_003C4958 renamed. Only the nops before its two sqrt.s and two
   div.s differ (row 2 2 2 0, as the twin's boot_elf row: the compiler already gives the last div.s its 2 nops): DIVS. */
#include "vu0.h"
/* Converts the rotation part of a matrix (rows 4 floats apart) to a quaternion, choosing the
   largest diagonal term when the trace is not positive. From boot_elf's func_003C4958. */
void func_003C45A0(void *quat_out, void *matrix_in) {
    N3_3BF058 next = D_001D9118;
    f32 rotation[3][3];
    f32 *quat = quat_out;
    f32 *matrix = matrix_in;
    f32 trace = matrix[0] + matrix[5] + matrix[10];
    f32 root;
    s32 i,j,k;
    if (trace > 0.0f) {
        root = sqrt_asm(trace+1.0f);
        quat[3] = root*0.5f;
        root = 0.5f/root;
        quat[0] = (matrix[9]-matrix[6])*root;
        quat[1] = (matrix[2]-matrix[8])*root;
        quat[2] = (matrix[4]-matrix[1])*root;
    } else {
        rotation[0][0]=matrix[0]; rotation[0][1]=matrix[1]; rotation[0][2]=matrix[2];
        rotation[1][0]=matrix[4]; rotation[1][1]=matrix[5]; rotation[1][2]=matrix[6];
        rotation[2][0]=matrix[8]; rotation[2][1]=matrix[9]; rotation[2][2]=matrix[10];
        i=0;
        if (matrix[0]<matrix[5]) i=1;
        if (rotation[i][i]<matrix[10]) i=2;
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
extern void func_0038D570(void *, void *);
extern void func_003C45A0(void *, void *);
extern void func_0038D590(void *, void *);
/* Stores the rotation of a matrix as a quaternion: converts a copy of the rotation, then passes
   the matrix and the copy to func_0038D590. */
void func_003C47E8(void *quat, void *matrix) {
    u8 rotation[0x40];
    func_0038D570(rotation, matrix);
    func_003C45A0(quat, rotation);
    func_0038D590(matrix, rotation);
}
/* localdecomp:end func_003C47E8 */

LINKER_REMNANT("asm/remnants", func_003C4838);

/* localdecomp:start func_003C4840 */
extern f32 func_0038D0B0(f32);
extern f32 func_0038D098(f32);
extern void func_0038CE20(f32 *, void *, f32);
/* Builds the quaternion for a turn of angle radians about a unit axis. */
void func_003C4840(f32 *quat, void *axis, f32 angle) {
    f32 half_angle = angle * 0.5f;
    func_0038CE20(quat, axis, func_0038D0B0(half_angle));
    quat[3] = func_0038D098(half_angle);
}
/* localdecomp:end func_003C4840 */
