#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/text/draw_text_in_box_mp.h"

LINKER_REMNANT("asm/levels", func_L39_005948B0);

/* localdecomp:start func_L39_005948D0 */
extern s32 font_index_mp;
extern void font_select(s32);
extern void text_box_init(s16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void font_print_window_mp(void *, f32, f32, s32, char *, s32, unsigned long);

/* Prints length characters of text in font 1 inside the w by h box at (x, y) with the given
   color and a shadow, restores the previous font and returns the height of the text. */
s32 draw_text_in_box_mp(s32 x, s32 y, s32 w, s32 h, s32 color, char *text, s32 length) {
    s16 window[12];
    s32 saved_font = font_index_mp;
    font_select(1);
    text_box_init(window, y, y + h, x, x + w, x, y, 16, 0);
    font_print_window_mp(window, 1.0f, 1.0f, color, text, length, 0x80000000UL);
    font_select(saved_font);
    return window[7];
}
/* localdecomp:end func_L39_005948D0 */
