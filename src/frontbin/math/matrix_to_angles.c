#include "common.h"
#include "names/frontbin.h"
#include "structs/frontbin_records.h"
#include "vu0.h"
#include "structs/math_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void matrix_to_angles();

extern void matrix_to_angles(struct MatrixToAnglesRecord4 *, struct MatrixToAnglesRecord2 *);

/* localdecomp:start func_003C48A8 */
extern f32 vec_length_xy(struct MatrixToAnglesRecord4 *);
extern f32 fast_atan2(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
/* Extracts three rotation angles from a matrix: the second and third from the direction of its
   first row, then the first from its second row with those two turns undone. */
void matrix_to_angles(struct MatrixToAnglesRecord4 *matrix, struct MatrixToAnglesRecord2 *angles) {
    f32 cos_a, sin_a, x, y, z, first_angle;
    angles->angle = fast_atan2(vec_length_xy(matrix), -matrix->unk_00.z);
    angles->angle2 = fast_atan2(matrix->unk_00.x, matrix->unk_00.y);
    if (__builtin_fabsf(angles->angle2) > 1e-5f) {
        cos_a = fast_cos(-angles->angle2);
        sin_a = fast_sin(-angles->angle2);
        x = cos_a * matrix->unk_10 - sin_a * matrix->unk_14;
        y = sin_a * matrix->unk_10 + cos_a * matrix->unk_14;
    } else {
        x = matrix->unk_10;
        y = matrix->unk_14;
    }
    if (__builtin_fabsf(angles->angle) > 1e-5f) {
        cos_a = fast_cos(-angles->angle);
        sin_a = fast_sin(-angles->angle);
        z = -sin_a * x + cos_a * matrix->unk_18;
        x = cos_a * x + sin_a * matrix->unk_18;
    } else {
        z = matrix->unk_18;
    }
    {
        f32 length_xy;
        length_xy = sqrt_asm(x * x + y * y);
        first_angle = fast_atan2(length_xy, z);
    }
    angles->first_angle = first_angle;
    if (y < 0.0f) {
        if (first_angle < 0.0f) angles->first_angle = -3.14159274f - first_angle;
        else angles->first_angle = 3.14159274f - first_angle;
    }
}
/* localdecomp:end func_003C48A8 */

/* localdecomp:start func_003C4A40 */
extern void get_moby_color(s32, s32 *, s32 *, s32 *);
/*
 * Starts or restarts a frame timer on a moby: the duration is converted from 60 Hz to 50 Hz
 * frames. A running timer is left alone unless a restart is pending, and then keeps its fraction;
 * a new one saves the moby's color. Probably a hit flash.
 */
void moby_hit_flash_start_front(s32 moby, MatrixToAnglesMobyHitFlash *flash) {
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
