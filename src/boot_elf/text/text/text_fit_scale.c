#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_003914A0(s16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 38E518.c's earlier functions */
extern s32 D_001D55E8;
extern void func_0038E7A0(s32 a);
extern s32 func_0038E928(u8 *str, s32 len, f32 scale);
extern void func_0038FDC0(s16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);

/* localdecomp:start func_00390FD8 */
/* Returns the scale (at most 1) at which a string fits in max_width pixels, but not below
   min_scale; 1 if there is no string. */
f32 func_00390FD8(s32 str, s32 len, s32 max_width, f32 min_scale) {
    f32 scale = 1.0f;
    s32 text_width;
    if (str) text_width = ((s32 (*)(f32))func_0038E928)(1.0f); else text_width = 0;
    if (max_width < text_width) {
        scale = (f32)max_width / (f32)text_width;
        if (scale < min_scale) scale = min_scale;
    }
    return scale;
}
/* localdecomp:end func_00390FD8 */

/* localdecomp:start func_00391068 */
extern void func_0038E5C8(void);

/* Forwards its arguments to func_0038E5C8 (glyph height and offset of the current font). */
void func_00391068(void) {
    func_0038E5C8();
}
/* localdecomp:end func_00391068 */

/* localdecomp:start func_00391088 */
extern void func_0038E7A0();

/* Turns on the in-string color codes. */
void func_00391088(void) {
    func_0038E7A0(1);
}
/* localdecomp:end func_00391088 */

/* localdecomp:start func_003910A8 */
extern void func_0038E7A0();
 
/* Turns off the in-string color codes. */
void func_003910A8(void) {
    func_0038E7A0(0);
}
/* localdecomp:end func_003910A8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003910C8);

/* localdecomp:start func_00391100 */

/* Forwards its arguments to func_0038E928 (string width). */
void func_00391100(void) {
    ((void (*)())func_0038E928)();
}
/* localdecomp:end func_00391100 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00391120);

/* localdecomp:start func_00391128 */
 
/* Forwards its arguments to func_0038E928 (string width); same as func_00391100. */
void func_00391128(void) {
    ((void (*)())func_0038E928)();
}
/* localdecomp:end func_00391128 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00391148);

/* localdecomp:start func_00391150 */
 
/* Forwards its arguments to func_0038E928 (string width). */
void func_00391150(s32 str, s32 len, s32 c, f32 scale) {
    ((void (*)())func_0038E928)();
}
/* localdecomp:end func_00391150 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00391170);

/* localdecomp:start func_00391198 */
extern void func_0038EBC8(f32, f32, f32, f32, s32, s32, s32, s32, s32, unsigned long, f32, f32);
/* Draws a string centered horizontally on x at normal size and returns the x of its left edge. */
s32 func_00391198(s32 x, s32 y, s32 color, s32 str, s32 len) {
    ((void (*)(float, float, float, float, float, float, s32, s32, s32, s32, s32, unsigned long))func_0038EBC8)((float)x, (float)y, 1.0f, 1.0f, 0.0f, 0.0f, color, str, len, 1, 0, 0x80000000UL);
    return x - (((s32 (*)(s32, s32, float))func_0038E928)(str, len, 1.0f) >> 1);
}
/* localdecomp:end func_00391198 */

/* localdecomp:start func_00391240 */
extern s32 D_001D55E8;
extern void func_0038E530(s32);
extern void func_0038EBC8_00391240(s32, s32, s32, s32, s32, unsigned long, f32, f32, f32, f32, f32, f32);
extern s32 func_0038E928_00391240(s32, s32, f32);
/* Draws a string in font 1 centered horizontally on x, restores the previous font and returns
   the x of the left edge. */
s32 func_00391240(s32 x, s32 y, s32 color, s32 str, s32 len) {
    s32 saved_font;
    saved_font = D_001D55E8;
    func_0038E530(1);
    func_0038EBC8_00391240(color, str, len, 1, 0, 0x80000000UL, (f32)x, (f32)y, 1.0f, 1.0f, 0.0f, 0.0f);
    x -= func_0038E928_00391240(str, len, 1.0f) >> 1;
    func_0038E530(saved_font);
    return x;
}
/* localdecomp:end func_00391240 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00391320);

/* localdecomp:start func_00391330 */
extern void func_0038EBC8(f32, f32, f32, f32, s32, s32, s32, s32, s32, unsigned long, f32, f32);
/* Draws a string centered horizontally on (x, y) at the given scale. */
void func_00391330(s32 x, s32 y, s32 color, s32 str, s32 len, f32 scale) {
    func_0038EBC8((f32)x, (f32)y, scale, scale, color, str, len, 1, 0, 0x80000000, 0.0f, 0.0f);
}
/* localdecomp:end func_00391330 */

/* localdecomp:start func_00391390 */
__asm__(".extern D_001D55E8, 4");
extern s32 D_001D55E8;
extern void func_0038E530(s32);
/* Draws a string in font 1 with its top left at (x, y), then restores the previous font. */
void func_00391390(s32 x, s32 y, s32 color, s32 str, s32 len) {
    s32 saved_font;
    saved_font = D_001D55E8;
    func_0038E530(1);
    ((void (*)(s32, s32, s32, s32, s32, unsigned long, f32, f32, f32, f32, f32, f32))func_0038EBC8)(color, str, len, 0, 0, 0x80000000, (f32)x, (f32)y, 1.0f, 1.0f, 0.0f, 0.0f);
    func_0038E530(saved_font);
}
/* localdecomp:end func_00391390 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00391448);

/* localdecomp:start func_00391458 */
extern void func_0038EBC8(f32, f32, f32, f32, s32, s32, s32, s32, s32, unsigned long, f32, f32);
/* Draws a string with its top left at (x, y) at the given scale. */
void func_00391458(s32 color, s32 str, s32 len, f32 x, f32 y, f32 scale) {
    func_0038EBC8(x, y, scale, scale, color, str, len, 0, 0, 0x80000000, 0.0f, 0.0f);
}
/* localdecomp:end func_00391458 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00391490);

/* localdecomp:start func_003914A0 */
/* Initializes a text box; forwards everything to func_0038FDC0. */
void func_003914A0(s16 *text_box, s32 top, s32 bottom, s32 left, s32 right, s32 anchor_x, s32 anchor_y, s32 line_height, s32 flags) {
    func_0038FDC0(text_box, top, bottom, left, right, anchor_x, anchor_y, line_height, flags);
}
/* localdecomp:end func_003914A0 */

/* PAL candidate for func_003914C0.
   The US draft called func_0038FD40; in PAL that callee lives at func_0038FDF8.
   The argument list and the expression order are unchanged from the draft, so the
   only difference from the US draft's output is the jal target. */

/* localdecomp:start func_003914C0 */
extern void func_0038FDF8(s32, s32, s32, s32, unsigned long, s32, f32, f32);
/* Draws a wrapped string in a text box at normal size with the default shadow color
   (0x80000000). */
void func_003914C0(s32 box, s32 color, s32 str, s32 len, s32 e, s32 g) {
    func_0038FDF8(box, color, str, len, 0x80000000, g, 1.0f, 1.0f);
}
/* localdecomp:end func_003914C0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003914F0);

/* PAL draft of func_00391510 (US rac3-uya-decomp func_00391450, commit 13cf5c5).
   The US callee func_0038FD40 is func_0038FDF8 in the PAL retail. */


/* localdecomp:start func_00391510 */
extern s32 D_001D55E8;
extern void func_0038E530(s32);
extern void func_0038FDF8(s32, s32, s32, s32, unsigned long, s32, f32, f32);
/* Draws a wrapped string in a text box using font 1, then restores the previous font. */
void func_00391510(s32 box, s32 color, s32 str, s32 len) {
    s32 saved_font = D_001D55E8;
    func_0038E530(1);
    ((void (*)(s32, s32, s32, s32, f32, f32, unsigned long))func_0038FDF8)(box, color, str, len, 1.0f, 1.0f, 0x80000000UL);
    func_0038E530(saved_font);
}
/* localdecomp:end func_00391510 */

/* func_00391598: the PAL retail calls func_0038FDF8; the US draft's callee
   func_0038FD40 was never mapped to a PAL address, so it kept the US name
   (and the wrong jal target). Same call, PAL name. */

/* localdecomp:start func_00391598 */
extern void func_0038FDF8(s32, s32, s32, s32, unsigned long, s32, f32, f32);
/* Draws a wrapped string in a text box at normal size with the default shadow color; same as
   func_003914C0. */
void func_00391598(s32 box, s32 color, s32 str, s32 len, s32 e, s32 g) {
    func_0038FDF8(box, color, str, len, 0x80000000, g, 1.0f, 1.0f);
}
/* localdecomp:end func_00391598 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003915C8);

/* PAL adaptation of the US draft of func_003915D0 (rac3-uya-decomp func_00391510,
   commit 13cf5c5): the callee the US version calls (func_0038FD40) is func_0038FDF8
   in the PAL retail program, which is what the retail jal here targets. */


/* localdecomp:start func_003915D0 */
extern void func_0038FDF8(s32, s32, s32, s32, unsigned long, s32, f32, f32);
/* Draws a wrapped string in a text box with a chosen shadow color and uniform scale. */
void func_003915D0(s32 box, s32 color, s32 str, s32 len, s32 e, s32 g, s32 shadow_color, f32 scale) {
    func_0038FDF8(box, color, str, len, shadow_color, g, scale, scale);
}
/* localdecomp:end func_003915D0 */

/* localdecomp:start func_003915F0 */
extern void func_00390768();
/* Draws a wrapped list of strings with one highlighted: forwards to func_00390768, dropping the
   fifth and sixth arguments. */
void func_003915F0(s32 box, s32 color, s32 strings, s32 count, s32 e, s32 f, s16 selected, long selected_color, s32 selected_x, s32 selected_y) {
    func_00390768(box, color, strings, count, selected, selected_color, selected_x, selected_y);
}
/* localdecomp:end func_003915F0 */

/* localdecomp:start func_00391620 */
extern f32 func_00390FD8(s32, s32, s32, f32);
extern void func_0038EBC8_00391620(s32, s32, s32, f32, f32, f32, f32, f32, s32, s32, unsigned long, f32);
/* Draws a string centered horizontally on (x, y), shrunk if needed to fit max_width but not
   below min_scale. */
void func_00391620(s32 x, s32 y, s32 color, s32 str, s32 len, s32 max_width, f32 min_scale) {
    f32 scale = func_00390FD8(str, len, max_width, min_scale);
    func_0038EBC8_00391620(color, str, len, (f32)x, (f32)y, scale, scale, 0.0f, 1, 0, 0x80000000UL, 0.0f);
}
/* localdecomp:end func_00391620 */

/* localdecomp:start func_003916C8 */
extern void func_0038E2B0();
 
/* Forwards to func_0038E2B0, which uploads the fonts if needed. */
void func_003916C8(void) {
    func_0038E2B0();
}
/* localdecomp:end func_003916C8 */

/* localdecomp:start func_003916E8 */
extern f32 func_00390FD8();
 
/* Forwards its arguments to func_00390FD8 (scale to fit a width). */
void func_003916E8(void) {
    func_00390FD8();
}
/* localdecomp:end func_003916E8 */
