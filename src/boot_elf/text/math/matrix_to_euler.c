#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/math/matrix_to_euler.h"
#include "structs/boot_elf_records.h"
#include "structs/globals_moby.h"
#include "structs/globals_system.h"
#include "structs/moby_types.h"
#include "structs/mp_moby_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void matrix_to_angles();

extern void matrix_to_angles(struct MatrixToAnglesRecord3 *, struct MatrixToAnglesRecord *);

s32 moby_draw_submit(s32, s32, s32, s32);
extern f32 fast_cos(f32);
s32 coll_line(vu0_v4 *, vu0_v4 *, s32, s32, s32);
extern f32 fast_sin(f32);

/* localdecomp:start func_003C4C60 */
#include "vu0.h"
extern f32 vec_length_xy(struct MatrixToAnglesRecord3 *);
extern f32 fast_atan2(f32, f32);
/* Extracts the three Euler angles of the matrix p into out: yaw and pitch from the first row,
   then roll from the second row with the other two removed. */
void matrix_to_angles(struct MatrixToAnglesRecord3 *matrix, struct MatrixToAnglesRecord *angles) {
    f32 a, b, c, s, x, y, z, r;
    angles->angle = fast_atan2(vec_length_xy(matrix), -matrix->unk_00.z);
    angles->saved_z = fast_atan2(matrix->unk_00.x, matrix->unk_00.y);
    if (__builtin_fabsf(angles->saved_z) > 1e-5f) {
        c = fast_cos(-angles->saved_z);
        s = fast_sin(-angles->saved_z);
        x = c * matrix->unk_10 - s * matrix->unk_14;
        y = s * matrix->unk_10 + c * matrix->unk_14;
    } else {
        x = matrix->unk_10;
        y = matrix->unk_14;
    }
    if (__builtin_fabsf(angles->angle) > 1e-5f) {
        c = fast_cos(-angles->angle);
        s = fast_sin(-angles->angle);
        z = -s * x + c * matrix->unk_18;
        x = c * x + s * matrix->unk_18;
    } else {
        z = matrix->unk_18;
    }
    {
        f32 q;
        q = sqrt_asm(x * x + y * y);
        r = fast_atan2(q, z);
    }
    angles->angles = r;
    if (y < 0.0f) {
        if (r < 0.0f) angles->angles = -3.14159274f - r;
        else angles->angles = 3.14159274f - r;
    }
}
/* localdecomp:end func_003C4C60 */

/* localdecomp:start func_003C4DF8 */
/* Starts or retimes the flash recorded at st, converting its duration from 60 to 50 ticks a
   second. A new flash first saves the object's color; a running one keeps the same fraction of
   its time left. */
void moby_hit_flash_start_front(void *moby, MobyHitFlash *flash) {
    extern void get_moby_color(void *, s32 *, s32 *, s32 *);
    s32 r,g,b;
    s32 old_count=flash->count;
    if (old_count && !flash->pending) return;
    flash->pending=0;
    flash->count=(flash->duration*5+2)/6;
    if (old_count) {
        flash->count=(s16)((f32)((flash->duration*5+2)/6)*((f32)old_count/(f32)((flash->previous*5+2)/6)));
        if (flash->count<=0) flash->count=1;
    } else {
        get_moby_color(moby,&r,&g,&b);
        flash->r=r;
        flash->g=g;
        flash->b=b;
    }
}
/* localdecomp:end func_003C4DF8 */
