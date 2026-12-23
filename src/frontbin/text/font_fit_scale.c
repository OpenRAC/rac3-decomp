#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/text/font_fit_scale.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void font_set_window_forward(s16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00390BF8 */
extern void font_string_width_00390BF8();
/* Returns the scale that fits str into max_width pixels: 1.0 when it already fits (or str is
   null), otherwise max_width over its width, but no less than min_scale. length is passed
   through to the width routine. */
f32 font_fit_scale(s32 str, s32 length, s32 max_width, f32 min_scale) {
    f32 scale = 1.0f;
    s32 width;
    if (str) width = ((s32 (*)(f32))font_string_width_00390BF8)(1.0f); else width = 0;
    if (max_width < width) {
        scale = (f32)max_width / (f32)width;
        if (scale < min_scale) scale = min_scale;
    }
    return scale;
}
/* localdecomp:end func_00390BF8 */

/* localdecomp:start func_00390C88 */
extern void font_get_line_metrics(void);

/* Passes its arguments on to `font_get_line_metrics`, the glyph height query. */
void font_get_line_metrics_forward(void) {
    font_get_line_metrics();
}
/* localdecomp:end func_00390C88 */

/* localdecomp:start func_00390CA8 */
extern void font_set_color_codes();

/* Turns color control codes in strings on. */
void font_color_codes_on(void) {
    font_set_color_codes(1);
}
/* localdecomp:end func_00390CA8 */

/* localdecomp:start func_00390CC8 */
extern void font_set_color_codes();
 
/* Turns color control codes in strings off. */
void font_color_codes_off(void) {
    font_set_color_codes(0);
}
/* localdecomp:end func_00390CC8 */

LINKER_REMNANT("asm/remnants", func_00390CE8);

/* localdecomp:start func_00390D20 */
extern void font_string_width_00390D20();

/* Passes its arguments on to `font_string_width` and returns the string width. */
void text_width_forward(void) {
    font_string_width_00390D20();
}
/* localdecomp:end func_00390D20 */

LINKER_REMNANT("asm/remnants", func_00390D40);

/* localdecomp:start func_00390D48 */
extern void font_string_width_00390D48();
 
/* Passes its arguments on to `font_string_width` and returns the string width. */
void text_width_forward_2(void) {
    font_string_width_00390D48();
}
/* localdecomp:end func_00390D48 */

LINKER_REMNANT("asm/remnants", func_00390D68);

/* localdecomp:start func_00390D70 */
extern void font_string_width_00390D70();
 
/* Passes its arguments on to `font_string_width` and returns the string width. */
void text_width_forward_3(s32 a, s32 b, s32 c, f32 d) {
    font_string_width_00390D70();
}
/* localdecomp:end func_00390D70 */

LINKER_REMNANT("asm/remnants", func_00390D90);

/* localdecomp:start func_00390DB8 */
extern void font_draw_string(f32, f32, f32, f32, s32, s32, s32, s32, s32, unsigned long, f32, f32);
extern void font_string_width_00390DB8();
/* Draws the string str of the given length centered horizontally on (x, y) in color and returns
   the x of its left edge. */
s32 font_draw_centered(s32 x, s32 y, s32 color, s32 str, s32 length) {
    ((void (*)(float, float, float, float, float, float, s32, s32, s32, s32, s32, unsigned long))font_draw_string)((float)x, (float)y, 1.0f, 1.0f, 0.0f, 0.0f, color, str, length, 1, 0, 0x80000000UL);
    return x - (((s32 (*)(s32, s32, float))font_string_width_00390DB8)(str, length, 1.0f) >> 1);
}
/* localdecomp:end func_00390DB8 */

/* localdecomp:start func_00390E60 */
extern s32 font_current_index;
extern void font_select(s32);
extern void font_draw_string_00390E60(s32, s32, s32, s32, s32, unsigned long, f32, f32, f32, f32, f32, f32);
extern s32 font_string_width_00390E60(s32, s32, f32);
/* Like `font_draw_centered` but in font 1: draws str centered on (x, y) in color, restores the previous
   font and returns the left edge. */
s32 font1_draw_centered(s32 x, s32 y, s32 color, s32 str, s32 length) {
    s32 previous_font;
    previous_font = font_current_index;
    font_select(1);
    font_draw_string_00390E60(color, str, length, 1, 0, 0x80000000UL, (f32)x, (f32)y, 1.0f, 1.0f, 0.0f, 0.0f);
    x -= font_string_width_00390E60(str, length, 1.0f) >> 1;
    font_select(previous_font);
    return x;
}
/* localdecomp:end func_00390E60 */

LINKER_REMNANT("asm/remnants", func_00390F40);

/* localdecomp:start func_00390F50 */
extern void font_draw_string(f32, f32, f32, f32, s32, s32, s32, s32, s32, unsigned long, f32, f32);
/* Draws a string centered horizontally on (x, y) at the given scale. */
void font_draw_centered_scaled(s32 x, s32 y, s32 color, s32 str, s32 length, f32 scale) {
    font_draw_string((f32)x, (f32)y, scale, scale, color, str, length, 1, 0, 0x80000000, 0.0f, 0.0f);
}
/* localdecomp:end func_00390F50 */

/* localdecomp:start func_00390FB0 */
__asm__(".extern D_001D55E8, 4");
extern s32 font_current_index;
extern void font_select(s32);
/* Draws a left-aligned string in font 1 at (x, y), then restores the previous font. */
void font1_draw_string(s32 x, s32 y, s32 color, s32 str, s32 length) {
    s32 previous_font;
    previous_font = font_current_index;
    font_select(1);
    ((void (*)(s32, s32, s32, s32, s32, unsigned long, f32, f32, f32, f32, f32, f32))font_draw_string)(color, str, length, 0, 0, 0x80000000, (f32)x, (f32)y, 1.0f, 1.0f, 0.0f, 0.0f);
    font_select(previous_font);
}
/* localdecomp:end func_00390FB0 */

LINKER_REMNANT("asm/remnants", func_00391068);

/* localdecomp:start func_00391078 */
extern void font_draw_string(f32, f32, f32, f32, s32, s32, s32, s32, s32, unsigned long, f32, f32);
/* Draws a left-aligned string at (x, y) at the given scale. */
void font_draw_scaled(s32 color, s32 str, s32 length, f32 x, f32 y, f32 scale) {
    font_draw_string(x, y, scale, scale, color, str, length, 0, 0, 0x80000000, 0.0f, 0.0f);
}
/* localdecomp:end func_00391078 */

LINKER_REMNANT("asm/remnants", func_003910B0);

/* localdecomp:start func_003910C0 */
/* Initializes a text box record by calling `text_box_init` with the same arguments. */
void font_set_window_forward(s16 *box, s32 top, s32 bottom, s32 left, s32 right, s32 anchor_x, s32 anchor_y, s32 line_height, s32 flags) {
    text_box_init(box, top, bottom, left, right, anchor_x, anchor_y, line_height, flags);
}
/* localdecomp:end func_003910C0 */

/* PAL candidate for `text_box_draw_shadowed` (US draft of func_0038C8A8).
   The called helper is PAL's `text_box_draw` (the US func_0038B1E8), which lives in
   this same source file (src/frontbin/38DED0.c). */


/* localdecomp:start func_003910E0 */
extern void text_box_draw(s32, long, s32, s32, unsigned long, s32, f32, f32);
/* Draws wrapped text str in box at scale 1 with a black, half-opaque shadow color; e is ignored. */
void text_box_draw_shadowed(s32 box, s32 color, s32 str, s32 length, s32 e, s32 g) {
    text_box_draw(box, color, str, length, 0x80000000, g, 1.0f, 1.0f);
}
/* localdecomp:end func_003910E0 */

LINKER_REMNANT("asm/remnants", func_00391110);

/* Candidate for `font1_text_box_draw` (frontbin, PAL).
   US draft of rac3-uya-decomp func_0038C8F8; the US callee func_0038B1E8 is
   `text_box_draw` in PAL (same file, still INCLUDE_ASM there), so the call
   target changes with the symbol. */

/* localdecomp:start func_00391130 */
extern s32 font_current_index;
extern void font_select(s32);
extern void text_box_draw(s32, long, s32, s32, unsigned long, s32, f32, f32);
/* Draws wrapped text in a box at scale 1 using font 1, then restores the previous font. */
void font1_text_box_draw(s32 box, s32 color, s32 str, s32 length) {
    s32 previous_font = font_current_index;
    font_select(1);
    ((void (*)(s32, s32, s32, s32, f32, f32, unsigned long))text_box_draw)(box, color, str, length, 1.0f, 1.0f, 0x80000000UL);
    font_select(previous_font);
}
/* localdecomp:end func_00391130 */

/* PAL version of the US draft of `text_box_draw_shadowed_2` (rac3-uya-decomp func_0038C980).
   The US callee func_0038B1E8 is `text_box_draw` in PAL. */

/* localdecomp:start func_003911B8 */
extern void text_box_draw(s32, long, s32, s32, unsigned long, s32, f32, f32);
/* Draws wrapped text str in box at scale 1 with a black, half-opaque shadow color; e is ignored. */
void text_box_draw_shadowed_2(s32 box, s32 color, s32 str, s32 length, s32 e, s32 g) {
    text_box_draw(box, color, str, length, 0x80000000, g, 1.0f, 1.0f);
}
/* localdecomp:end func_003911B8 */

LINKER_REMNANT("asm/remnants", func_003911E8);

/* US draft of `text_box_draw_scaled` (rac3-uya-decomp func_0038C9B8, commit 13cf5c5), names moved to PAL addresses
   where known. The callee is the PAL `text_box_draw` (US func_0038B1E8). */


/* localdecomp:start func_003911F0 */
extern void text_box_draw(s32, long, s32, s32, unsigned long, s32, f32, f32);
/* Draws wrapped text str in box with scale on both axes and shadow_color for the shadow; e is
   ignored. */
void text_box_draw_scaled(s32 box, s32 color, s32 str, s32 length, s32 e, s32 g, s32 shadow_color, f32 scale) {
    text_box_draw(box, color, str, length, shadow_color, g, scale, scale);
}
/* localdecomp:end func_003911F0 */

/* localdecomp:start func_00391210 */
extern void text_box_draw_list();
/* Calls `text_box_draw_list` to draw a list of strings in a box, leaving out its fifth and sixth
   arguments. */
void text_box_draw_list_forward(s32 box, s32 color, s32 strs, s32 string_count, s32 e, s32 f, s16 selected, long selected_color, s32 out_x, s32 out_y) {
    text_box_draw_list(box, color, strs, string_count, selected, selected_color, out_x, out_y);
}
/* localdecomp:end func_00391210 */

/* localdecomp:start func_00391240 */
extern f32 font_fit_scale(s32, s32, s32, f32);
extern void font_draw_string_00391240(s32, s32, s32, f32, f32, f32, f32, f32, s32, s32, unsigned long, f32);
/* Draws a string centered horizontally on (x, y), scaled down as needed to fit max_width pixels
   but not below min_scale. */
void font_draw_centered_fitted(s32 x, s32 y, s32 color, s32 str, s32 length, s32 max_width, f32 min_scale) {
    f32 scale = font_fit_scale(str, length, max_width, min_scale);
    font_draw_string_00391240(color, str, length, (f32)x, (f32)y, scale, scale, 0.0f, 1, 0, 0x80000000UL, 0.0f);
}
/* localdecomp:end func_00391240 */

/* localdecomp:start func_003912E8 */
extern void font_textures_upload();
 
/* Uploads the font textures if needed (`font_textures_upload`). */
void fonts_upload_forward(void) {
    font_textures_upload();
}
/* localdecomp:end func_003912E8 */

/* localdecomp:start func_00391308 */
extern f32 font_fit_scale();
 
/* Passes its arguments on to `font_fit_scale` and returns the fitting scale. */
void text_fit_scale_forward(void) {
    font_fit_scale();
}
/* localdecomp:end func_00391308 */
