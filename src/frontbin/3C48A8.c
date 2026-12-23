#include "common.h"
#include "vu0.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void func_003C48A8();
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003C48A8(f32 *, f32 *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003C48A8 */
extern f32 func_0038CED8(f32 *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CED8(f32 *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
/* Extracts three rotation angles from a matrix: the second and third from the direction of its
   first row, then the first from its second row with those two turns undone. */
void func_003C48A8(f32 *matrix, f32 *angles) {
    f32 cos_a, sin_a, x, y, z, first_angle;
    angles[1] = func_0038D160(func_0038CED8(matrix), -matrix[2]);
    angles[2] = func_0038D160(matrix[0], matrix[1]);
    if (__builtin_fabsf(angles[2]) > 1e-5f) {
        cos_a = func_0038D098(-angles[2]);
        sin_a = func_0038D0B0(-angles[2]);
        x = cos_a * matrix[4] - sin_a * matrix[5];
        y = sin_a * matrix[4] + cos_a * matrix[5];
    } else {
        x = matrix[4];
        y = matrix[5];
    }
    if (__builtin_fabsf(angles[1]) > 1e-5f) {
        cos_a = func_0038D098(-angles[1]);
        sin_a = func_0038D0B0(-angles[1]);
        z = -sin_a * x + cos_a * matrix[6];
        x = cos_a * x + sin_a * matrix[6];
    } else {
        z = matrix[6];
    }
    {
        f32 length_xy;
        length_xy = sqrt_asm(x * x + y * y);
        first_angle = func_0038D160(length_xy, z);
    }
    angles[0] = first_angle;
    if (y < 0.0f) {
        if (first_angle < 0.0f) angles[0] = -3.14159274f - first_angle;
        else angles[0] = 3.14159274f - first_angle;
    }
}
/* localdecomp:end func_003C48A8 */

/* localdecomp:start func_003C4A40 */
/* from boot_elf's func_003C4DF8 */
typedef struct State_003C4A40 {
    s16 count, pending;
    u8 r, g, b, pad[5];
    s16 duration, previous;
} State_003C4A40;
extern void func_003C6FB0(s32, s32 *, s32 *, s32 *);
/* Starts or restarts a frame timer on a moby: the duration at +0xC is converted from 60 Hz to 50
   Hz frames. A running timer is left alone unless a restart is pending, and then keeps its
   fraction; a new one saves the moby's color. Probably a hit flash. */
void func_003C4A40(s32 moby, State_003C4A40 *flash) {
    s32 r, g, b;
    s32 old_count = flash->count;
    if (old_count && !flash->pending) return;
    flash->pending = 0;
    flash->count = (flash->duration * 5 + 2) / 6;
    if (old_count) {
        flash->count = (s16)((f32)((flash->duration * 5 + 2) / 6) * ((f32)old_count / (f32)((flash->previous * 5 + 2) / 6)));
        if (flash->count <= 0) flash->count = 1;
    } else {
        func_003C6FB0(moby, &r, &g, &b);
        flash->r = r;
        flash->g = g;
        flash->b = b;
    }
}
/* localdecomp:end func_003C4A40 */
