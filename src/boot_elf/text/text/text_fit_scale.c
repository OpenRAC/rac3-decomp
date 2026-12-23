#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/text/text_fit_scale.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void font_set_window_forward(s16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 38E518.c's earlier functions */
extern s32 font_current_index;
extern void font_set_color_codes(s32 a);
extern s32 font_string_width(u8 *str, s32 len, f32 scale);
extern void text_box_init(s16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);

/* localdecomp:start func_00390FD8 */
/* Returns the scale (at most 1) at which a string fits in max_width pixels, but not below
   min_scale; 1 if there is no string. */
f32 font_fit_scale(s32 str, s32 len, s32 max_width, f32 min_scale) {
    f32 scale = 1.0f;
    s32 text_width;
    if (str) text_width = ((s32 (*)(f32))font_string_width)(1.0f); else text_width = 0;
    if (max_width < text_width) {
        scale = (f32)max_width / (f32)text_width;
        if (scale < min_scale) scale = min_scale;
    }
    return scale;
}
/* localdecomp:end func_00390FD8 */

/* localdecomp:start func_00391068 */
extern void font_get_line_metrics(void);

/* Forwards its arguments to `font_get_line_metrics` (glyph height and offset of the current font). */
void font_get_line_metrics_forward(void) {
    font_get_line_metrics();
}
/* localdecomp:end func_00391068 */

/* localdecomp:start func_00391088 */
extern void font_set_color_codes();

/* Turns on the in-string color codes. */
void font_color_codes_on(void) {
    font_set_color_codes(1);
}
/* localdecomp:end func_00391088 */

/* localdecomp:start func_003910A8 */
extern void font_set_color_codes();
 
/* Turns off the in-string color codes. */
void font_color_codes_off(void) {
    font_set_color_codes(0);
}
/* localdecomp:end func_003910A8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003910C8);

/* localdecomp:start func_00391100 */

/* Forwards its arguments to `font_string_width` (string width). */
void text_width_forward(void) {
    ((void (*)())font_string_width)();
}
/* localdecomp:end func_00391100 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00391120);

/* localdecomp:start func_00391128 */
 
/* Forwards its arguments to `font_string_width` (string width); same as `text_width_forward`. */
void text_width_forward_2(void) {
    ((void (*)())font_string_width)();
}
/* localdecomp:end func_00391128 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00391148);

/* localdecomp:start func_00391150 */
 
/* Forwards its arguments to `font_string_width` (string width). */
void text_width_forward_3(s32 str, s32 len, s32 c, f32 scale) {
    ((void (*)())font_string_width)();
}
/* localdecomp:end func_00391150 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00391170);

/* localdecomp:start func_00391198 */
extern void font_draw_string(f32, f32, f32, f32, s32, s32, s32, s32, s32, unsigned long, f32, f32);
/* Draws a string centered horizontally on x at normal size and returns the x of its left edge. */
s32 font_draw_centered(s32 x, s32 y, s32 color, s32 str, s32 len) {
    ((void (*)(float, float, float, float, float, float, s32, s32, s32, s32, s32, unsigned long))font_draw_string)((float)x, (float)y, 1.0f, 1.0f, 0.0f, 0.0f, color, str, len, 1, 0, 0x80000000UL);
    return x - (((s32 (*)(s32, s32, float))font_string_width)(str, len, 1.0f) >> 1);
}
/* localdecomp:end func_00391198 */

/* localdecomp:start func_00391240 */
extern s32 font_current_index;
extern void font_select(s32);
extern void font_draw_string_00391240(s32, s32, s32, s32, s32, unsigned long, f32, f32, f32, f32, f32, f32);
extern s32 font_string_width_00391240(s32, s32, f32);
/* Draws a string in font 1 centered horizontally on x, restores the previous font and returns
   the x of the left edge. */
s32 font1_draw_centered(s32 x, s32 y, s32 color, s32 str, s32 len) {
    s32 saved_font;
    saved_font = font_current_index;
    font_select(1);
    font_draw_string_00391240(color, str, len, 1, 0, 0x80000000UL, (f32)x, (f32)y, 1.0f, 1.0f, 0.0f, 0.0f);
    x -= font_string_width_00391240(str, len, 1.0f) >> 1;
    font_select(saved_font);
    return x;
}
/* localdecomp:end func_00391240 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00391320);

/* localdecomp:start func_00391330 */
extern void font_draw_string(f32, f32, f32, f32, s32, s32, s32, s32, s32, unsigned long, f32, f32);
/* Draws a string centered horizontally on (x, y) at the given scale. */
void font_draw_centered_scaled(s32 x, s32 y, s32 color, s32 str, s32 len, f32 scale) {
    font_draw_string((f32)x, (f32)y, scale, scale, color, str, len, 1, 0, 0x80000000, 0.0f, 0.0f);
}
/* localdecomp:end func_00391330 */

/* localdecomp:start func_00391390 */
__asm__(".extern D_001D55E8, 4");
extern s32 font_current_index;
extern void font_select(s32);
/* Draws a string in font 1 with its top left at (x, y), then restores the previous font. */
void font1_draw_string(s32 x, s32 y, s32 color, s32 str, s32 len) {
    s32 saved_font;
    saved_font = font_current_index;
    font_select(1);
    ((void (*)(s32, s32, s32, s32, s32, unsigned long, f32, f32, f32, f32, f32, f32))font_draw_string)(color, str, len, 0, 0, 0x80000000, (f32)x, (f32)y, 1.0f, 1.0f, 0.0f, 0.0f);
    font_select(saved_font);
}
/* localdecomp:end func_00391390 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00391448);

/* localdecomp:start func_00391458 */
extern void font_draw_string(f32, f32, f32, f32, s32, s32, s32, s32, s32, unsigned long, f32, f32);
/* Draws a string with its top left at (x, y) at the given scale. */
void font_draw_scaled(s32 color, s32 str, s32 len, f32 x, f32 y, f32 scale) {
    font_draw_string(x, y, scale, scale, color, str, len, 0, 0, 0x80000000, 0.0f, 0.0f);
}
/* localdecomp:end func_00391458 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00391490);

/* localdecomp:start func_003914A0 */
/* Initializes a text box; forwards everything to `text_box_init`. */
void font_set_window_forward(s16 *text_box, s32 top, s32 bottom, s32 left, s32 right, s32 anchor_x, s32 anchor_y, s32 line_height, s32 flags) {
    text_box_init(text_box, top, bottom, left, right, anchor_x, anchor_y, line_height, flags);
}
/* localdecomp:end func_003914A0 */

/* PAL candidate for `text_box_draw_shadowed`.
   The US draft called func_0038FD40; in PAL that callee lives at `text_box_draw`.
   The argument list and the expression order are unchanged from the draft, so the
   only difference from the US draft's output is the jal target. */

/* localdecomp:start func_003914C0 */
extern void text_box_draw(s32, s32, s32, s32, unsigned long, s32, f32, f32);
/* Draws a wrapped string in a text box at normal size with the default shadow color
   (0x80000000). */
void text_box_draw_shadowed(s32 box, s32 color, s32 str, s32 len, s32 e, s32 g) {
    text_box_draw(box, color, str, len, 0x80000000, g, 1.0f, 1.0f);
}
/* localdecomp:end func_003914C0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003914F0);

/* PAL draft of `font1_text_box_draw` (US rac3-uya-decomp func_00391450, commit 13cf5c5).
   The US callee func_0038FD40 is `text_box_draw` in the PAL retail. */


/* localdecomp:start func_00391510 */
extern s32 font_current_index;
extern void font_select(s32);
extern void text_box_draw(s32, s32, s32, s32, unsigned long, s32, f32, f32);
/* Draws a wrapped string in a text box using font 1, then restores the previous font. */
void font1_text_box_draw(s32 box, s32 color, s32 str, s32 len) {
    s32 saved_font = font_current_index;
    font_select(1);
    ((void (*)(s32, s32, s32, s32, f32, f32, unsigned long))text_box_draw)(box, color, str, len, 1.0f, 1.0f, 0x80000000UL);
    font_select(saved_font);
}
/* localdecomp:end func_00391510 */

/* `text_box_draw_shadowed_2`: the PAL retail calls `text_box_draw`; the US draft's callee
   func_0038FD40 was never mapped to a PAL address, so it kept the US name
   (and the wrong jal target). Same call, PAL name. */

/* localdecomp:start func_00391598 */
extern void text_box_draw(s32, s32, s32, s32, unsigned long, s32, f32, f32);
/* Draws a wrapped string in a text box at normal size with the default shadow color; same as
   `text_box_draw_shadowed`. */
void text_box_draw_shadowed_2(s32 box, s32 color, s32 str, s32 len, s32 e, s32 g) {
    text_box_draw(box, color, str, len, 0x80000000, g, 1.0f, 1.0f);
}
/* localdecomp:end func_00391598 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003915C8);

/* PAL adaptation of the US draft of `text_box_draw_scaled` (rac3-uya-decomp `font1_text_box_draw`,
   commit 13cf5c5): the callee the US version calls (func_0038FD40) is `text_box_draw`
   in the PAL retail program, which is what the retail jal here targets. */


/* localdecomp:start func_003915D0 */
extern void text_box_draw(s32, s32, s32, s32, unsigned long, s32, f32, f32);
/* Draws a wrapped string in a text box with a chosen shadow color and uniform scale. */
void text_box_draw_scaled(s32 box, s32 color, s32 str, s32 len, s32 e, s32 g, s32 shadow_color, f32 scale) {
    text_box_draw(box, color, str, len, shadow_color, g, scale, scale);
}
/* localdecomp:end func_003915D0 */

/* localdecomp:start func_003915F0 */
extern void text_box_draw_list();
/* Draws a wrapped list of strings with one highlighted: forwards to `text_box_draw_list`, dropping the
   fifth and sixth arguments. */
void text_box_draw_list_forward(s32 box, s32 color, s32 strings, s32 count, s32 e, s32 f, s16 selected, long selected_color, s32 selected_x, s32 selected_y) {
    text_box_draw_list(box, color, strings, count, selected, selected_color, selected_x, selected_y);
}
/* localdecomp:end func_003915F0 */

/* localdecomp:start func_00391620 */
extern f32 font_fit_scale(s32, s32, s32, f32);
extern void font_draw_string_00391620(s32, s32, s32, f32, f32, f32, f32, f32, s32, s32, unsigned long, f32);
/* Draws a string centered horizontally on (x, y), shrunk if needed to fit max_width but not
   below min_scale. */
void font_draw_centered_fitted(s32 x, s32 y, s32 color, s32 str, s32 len, s32 max_width, f32 min_scale) {
    f32 scale = font_fit_scale(str, len, max_width, min_scale);
    font_draw_string_00391620(color, str, len, (f32)x, (f32)y, scale, scale, 0.0f, 1, 0, 0x80000000UL, 0.0f);
}
/* localdecomp:end func_00391620 */

/* localdecomp:start func_003916C8 */
extern void font_textures_upload();
 
/* Forwards to `font_textures_upload`, which uploads the fonts if needed. */
void fonts_upload_forward(void) {
    font_textures_upload();
}
/* localdecomp:end func_003916C8 */

/* localdecomp:start func_003916E8 */
extern f32 font_fit_scale();
 
/* Forwards its arguments to `font_fit_scale` (scale to fit a width). */
void text_fit_scale_forward(void) {
    font_fit_scale();
}
/* localdecomp:end func_003916E8 */
