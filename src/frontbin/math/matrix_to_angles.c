#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/math/matrix_to_angles.h"
#include "vu0.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void matrix_to_angles();
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void matrix_to_angles(f32 *, f32 *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003C48A8 */
extern f32 vec_length_xy(f32 *);
extern f32 fast_atan2(f32, f32);
extern f32 vec_length_xy(f32 *);
extern f32 fast_atan2(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
/* Extracts three rotation angles from a matrix: the second and third from the direction of its
   first row, then the first from its second row with those two turns undone. */
void matrix_to_angles(f32 *matrix, f32 *angles) {
    f32 cos_a, sin_a, x, y, z, first_angle;
    angles[1] = fast_atan2(vec_length_xy(matrix), -matrix[2]);
    angles[2] = fast_atan2(matrix[0], matrix[1]);
    if (__builtin_fabsf(angles[2]) > 1e-5f) {
        cos_a = fast_cos(-angles[2]);
        sin_a = fast_sin(-angles[2]);
        x = cos_a * matrix[4] - sin_a * matrix[5];
        y = sin_a * matrix[4] + cos_a * matrix[5];
    } else {
        x = matrix[4];
        y = matrix[5];
    }
    if (__builtin_fabsf(angles[1]) > 1e-5f) {
        cos_a = fast_cos(-angles[1]);
        sin_a = fast_sin(-angles[1]);
        z = -sin_a * x + cos_a * matrix[6];
        x = cos_a * x + sin_a * matrix[6];
    } else {
        z = matrix[6];
    }
    {
        f32 length_xy;
        length_xy = sqrt_asm(x * x + y * y);
        first_angle = fast_atan2(length_xy, z);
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
typedef struct MobyHitFlash {
    s16 count, pending;
    u8 r, g, b, pad[5];
    s16 duration, previous;
} MobyHitFlash;
extern void get_moby_color(s32, s32 *, s32 *, s32 *);
/* Starts or restarts a frame timer on a moby: the duration at +0xC is converted from 60 Hz to 50
   Hz frames. A running timer is left alone unless a restart is pending, and then keeps its
   fraction; a new one saves the moby's color. Probably a hit flash. */
void moby_hit_flash_start_front(s32 moby, MobyHitFlash *flash) {
    s32 r, g, b;
    s32 old_count = flash->count;
    if (old_count && !flash->pending) return;
    flash->pending = 0;
    flash->count = (flash->duration * 5 + 2) / 6;
    if (old_count) {
        flash->count = (s16)((f32)((flash->duration * 5 + 2) / 6) * ((f32)old_count / (f32)((flash->previous * 5 + 2) / 6)));
        if (flash->count <= 0) flash->count = 1;
    } else {
        get_moby_color(moby, &r, &g, &b);
        flash->r = r;
        flash->g = g;
        flash->b = b;
    }
}
/* localdecomp:end func_003C4A40 */
