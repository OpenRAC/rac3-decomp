#include "common.h"

/* localdecomp:start func_L39_00594DB0 */
extern void func_0038E7E8(f32, f32, f32, f32, s32, s32, s32, s32, s32, unsigned long, f32, f32);

/* Prints length characters of text with its top left corner at (x, y), at a uniform scale. */
void func_L39_00594DB0(s32 color, s32 text, s32 length, f32 x, f32 y, f32 scale) {
    func_0038E7E8(x, y, scale, scale, color, text, length, 0, 0, 0x80000000, 0.0f, 0.0f);
}
/* localdecomp:end func_L39_00594DB0 */
