#include "common.h"

/* localdecomp:start func_L01_004129E0 */
extern void func_0038E548();

extern void func_0038E7E8(f32, f32, f32, f32, s32, s32, s32, s32, s32, unsigned long, f32, f32);
/* Draws len characters of str in the given color, centered horizontally on x with its top at y
   and no drop shadow. Returns the x of the text's left edge. */
s32 func_L01_004129E0(s32 x, s32 y, s32 color, s32 str, s32 len) {
    ((void (*)(float, float, float, float, float, float, s32, s32, s32, s32, s32, unsigned long))func_0038E7E8)((float)x, (float)y, 1.0f, 1.0f, 0.0f, 0.0f, color, str, len, 1, 0, 0x80000000UL);
    return x - (((s32 (*)(s32, s32, float))func_0038E548)(str, len, 1.0f) >> 1);
}
/* localdecomp:end func_L01_004129E0 */

LINKER_REMNANT("asm/levels", func_L01_00412A88);

/* localdecomp:start func_L01_00412A98 */
extern void func_0038E7E8(f32, f32, f32, f32, s32, s32, s32, s32, s32, unsigned long, f32, f32);

/* Draws len characters of str in the given color at the given scale, centered horizontally on x
   with its top at y and no drop shadow. */
void func_L01_00412A98(s32 x, s32 y, s32 color, s32 str, s32 len, f32 scale) {
    func_0038E7E8((f32)x, (f32)y, scale, scale, color, str, len, 1, 0, 0x80000000, 0.0f, 0.0f);
}
/* localdecomp:end func_L01_00412A98 */
