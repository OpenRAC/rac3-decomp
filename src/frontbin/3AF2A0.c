#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern f32 func_003AF2A0(f32, f32, f32, f32, f32);
/* --- end of declarations from other files --- */

extern u8 D_001D8798[];
extern u8 D_001D87B0[];
extern void func_00116F98(void *, s32, void *);
/* localdecomp:start func_003AF2A0 */
/* from boot_elf's func_003AF658 */
/* Cubic Hermite interpolation at `t`: blends the start value, end value and their two tangents.
   Asserts when `t` is outside 0 to 1. */
f32 func_003AF2A0(f32 t, f32 start_value, f32 start_tangent, f32 end_tangent, f32 end_value) {
    f32 t2, t3;
    if (!(t >= 0.0f && t <= 1.0f)) {
        func_00116F98(D_001D8798, 0x24, D_001D87B0);
    }
    t2 = t * t;
    t3 = t2 * t;
    start_value *= 1.0f + (2.0f * t3 - 3.0f * t2);
    start_tangent *= t3 - 2.0f * t2 + t;
    end_tangent *= t3 - t2;
    end_value *= -(2.0f * t3) + 3.0f * t2;
    return start_value + start_tangent + end_tangent + end_value;
}
/* localdecomp:end func_003AF2A0 */

LINKER_REMNANT("asm/remnants", func_003AF388);

extern void func_003AF068(void *, s32);
/* localdecomp:start func_003AF3A8 */
extern s32 D_001D5C78;
/* Updates message box 0 of the GUI, if the GUI exists. */
void func_003AF3A8(void) {
    s32 i;
    if (D_001D5C78 != 0) {
        for (i = 0; i < 1; i++) {
            func_003AF068((void *)(D_001D5C78 + 0x1FCA8), i);
        }
    }
}
/* localdecomp:end func_003AF3A8 */
