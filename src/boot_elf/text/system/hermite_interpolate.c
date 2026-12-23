#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern f32 func_003AF658(f32, f32, f32, f32, f32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003AF658 */
extern u8 D_001D8798[];
extern u8 D_001D87B0[];
extern void func_00116F98(void *, s32, void *);
/* Cubic Hermite interpolation at t between p0 and p1 with tangents m0 and m1. A t outside 0..1
   is reported through func_00116F98 (probably an assert) but still evaluated. */
f32 func_003AF658(f32 t, f32 p0, f32 m0, f32 m1, f32 p1) {
    f32 t_squared, t_cubed;
    if (!(t >= 0.0f && t <= 1.0f)) {
        func_00116F98(D_001D8798, 0x24, D_001D87B0);
    }
    t_squared = t * t;
    t_cubed = t_squared * t;
    p0 *= 1.0f + (2.0f * t_cubed - 3.0f * t_squared);
    m0 *= t_cubed - 2.0f * t_squared + t;
    m1 *= t_cubed - t_squared;
    p1 *= -(2.0f * t_cubed) + 3.0f * t_squared;
    return p0 + m0 + m1 + p1;
}
/* localdecomp:end func_003AF658 */
