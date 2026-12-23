#include "common.h"

/* localdecomp:start func_L39_00594BA0 */
extern void func_L39_00592238(f32, f32, f32, f32, s32, s32, s32, s32, s32, unsigned long, f32, f32);

/* Prints length characters of text, centered horizontally at (x, y), at a uniform scale. */
void func_L39_00594BA0(s32 x, s32 y, s32 color, s32 text, s32 length, f32 scale) {
    func_L39_00592238((f32)x, (f32)y, scale, scale, color, text, length, 1, 0, 0x80000000, 0.0f, 0.0f);
}
/* localdecomp:end func_L39_00594BA0 */

/* localdecomp:start func_L39_00594C00 */
extern s32 D_L39_00241470;
extern void func_0038E150(s32);
extern void func_0038E7E8(s32, s32, s32, s32, s32, unsigned long, f32, f32, f32, f32, f32, f32);
/* Prints length characters of text in font 1, right-aligned at (x, y), then restores the
   previous font. */
void func_L39_00594C00(s32 x, s32 y, s32 color, s32 text, s32 length) {
    s32 saved_font;
    saved_font = D_L39_00241470;
    func_0038E150(1);
    func_0038E7E8(color, text, length, 2, 0, 0x80000000, (f32)x, (f32)y, 1.0f, 1.0f, 0.0f, 0.0f);
    func_0038E150(saved_font);
}
/* localdecomp:end func_L39_00594C00 */
