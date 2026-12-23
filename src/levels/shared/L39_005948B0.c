#include "common.h"

LINKER_REMNANT("asm/levels", func_L39_005948B0);

/* localdecomp:start func_L39_005948D0 */
extern s32 D_001D5D60_sda;
extern void func_0038E150(s32);
extern void func_0038F9E0(s16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void func_L39_00593468(void *, f32, f32, s32, char *, s32, unsigned long);

/* Prints length characters of text in font 1 inside the w by h box at (x, y) with the given
   color and a shadow, restores the previous font and returns the height of the text. */
s32 func_L39_005948D0(s32 x, s32 y, s32 w, s32 h, s32 color, char *text, s32 length) {
    s16 window[12];
    s32 saved_font = D_001D5D60_sda;
    func_0038E150(1);
    func_0038F9E0(window, y, y + h, x, x + w, x, y, 16, 0);
    func_L39_00593468(window, 1.0f, 1.0f, color, text, length, 0x80000000UL);
    func_0038E150(saved_font);
    return window[7];
}
/* localdecomp:end func_L39_005948D0 */
