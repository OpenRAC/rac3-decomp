#include "common.h"
#include "names/boot_elf.h"
#include "vu0.h"
#include "structs/moby_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3C4D90.c's earlier functions (tools/port_from_us.py) */
extern void vec_set_length(s32 a, s32 b, f32 x);
extern void matrix_transpose_rotation();
void matrix_transpose_rotation(MobySpaceMatrix *, void *);
void vec_rotate_by_matrix(void *, void *, MobySpaceMatrix *);

/* localdecomp:start func_003C54C8 */
extern f32 gravity_axis_point;
extern void vec_scale(f32 *, void *, f32);
/* Writes the unit horizontal direction from pos towards the point in `gravity_axis_point`, or the opposite
   direction when up is 0. This is the up direction for cylindrical gravity. */
void gravity_dir_around_axis(void *pos, f32 *out, s32 up) {
    vu0_q p, q, r;
    __asm__("lqc2 %0, %1" : "=j"(p) : "m"(gravity_axis_point));
    __asm__("lqc2 %0, %1" : "=j"(q) : "m"(*(vu0_v4 *)pos));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(r) : "j"(p), "j"(q));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)out) : "j"(r));
    out[2] = 0;
    ((void (*)(void *, f32))vec_set_length)(out, 1.0f);
    if (up == 0) {
        vec_scale(out, out, -1.0f);
    }
}
/* localdecomp:end func_003C54C8 */
