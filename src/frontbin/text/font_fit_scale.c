#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_003910C0(s16 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00390BF8 */
extern void func_0038E548_00390BF8();
/* Returns the scale that fits str into max_width pixels: 1.0 when it already fits (or str is
   null), otherwise max_width over its width, but no less than min_scale. length is passed
   through to the width routine. */
f32 func_00390BF8(s32 str, s32 length, s32 max_width, f32 min_scale) {
    f32 scale = 1.0f;
    s32 width;
    if (str) width = ((s32 (*)(f32))func_0038E548_00390BF8)(1.0f); else width = 0;
    if (max_width < width) {
        scale = (f32)max_width / (f32)width;
        if (scale < min_scale) scale = min_scale;
    }
    return scale;
}
/* localdecomp:end func_00390BF8 */

/* localdecomp:start func_00390C88 */
extern void func_0038E1E8(void);

/* Passes its arguments on to func_0038E1E8, the glyph height query. */
void func_00390C88(void) {
    func_0038E1E8();
}
/* localdecomp:end func_00390C88 */

/* localdecomp:start func_00390CA8 */
extern void func_0038E3C0();

/* Turns color control codes in strings on. */
void func_00390CA8(void) {
    func_0038E3C0(1);
}
/* localdecomp:end func_00390CA8 */

/* localdecomp:start func_00390CC8 */
extern void func_0038E3C0();
 
/* Turns color control codes in strings off. */
void func_00390CC8(void) {
    func_0038E3C0(0);
}
/* localdecomp:end func_00390CC8 */

LINKER_REMNANT("asm/remnants", func_00390CE8);

/* localdecomp:start func_00390D20 */
extern void func_0038E548_00390D20();

/* Passes its arguments on to func_0038E548 and returns the string width. */
void func_00390D20(void) {
    func_0038E548_00390D20();
}
/* localdecomp:end func_00390D20 */

LINKER_REMNANT("asm/remnants", func_00390D40);

/* localdecomp:start func_00390D48 */
extern void func_0038E548_00390D48();
 
/* Passes its arguments on to func_0038E548 and returns the string width. */
void func_00390D48(void) {
    func_0038E548_00390D48();
}
/* localdecomp:end func_00390D48 */

LINKER_REMNANT("asm/remnants", func_00390D68);

/* localdecomp:start func_00390D70 */
extern void func_0038E548_00390D70();
 
/* Passes its arguments on to func_0038E548 and returns the string width. */
void func_00390D70(s32 a, s32 b, s32 c, f32 d) {
    func_0038E548_00390D70();
}
/* localdecomp:end func_00390D70 */

LINKER_REMNANT("asm/remnants", func_00390D90);

/* localdecomp:start func_00390DB8 */
extern void func_0038E7E8(f32, f32, f32, f32, s32, s32, s32, s32, s32, unsigned long, f32, f32);
extern void func_0038E548_00390DB8();
/* Draws the string str of the given length centered horizontally on (x, y) in color and returns
   the x of its left edge. */
s32 func_00390DB8(s32 x, s32 y, s32 color, s32 str, s32 length) {
    ((void (*)(float, float, float, float, float, float, s32, s32, s32, s32, s32, unsigned long))func_0038E7E8)((float)x, (float)y, 1.0f, 1.0f, 0.0f, 0.0f, color, str, length, 1, 0, 0x80000000UL);
    return x - (((s32 (*)(s32, s32, float))func_0038E548_00390DB8)(str, length, 1.0f) >> 1);
}
/* localdecomp:end func_00390DB8 */

/* localdecomp:start func_00390E60 */
extern s32 D_001D55E8;
extern void func_0038E150(s32);
extern void func_0038E7E8_00390E60(s32, s32, s32, s32, s32, unsigned long, f32, f32, f32, f32, f32, f32);
extern s32 func_0038E548_00390E60(s32, s32, f32);
/* Like func_00390DB8 but in font 1: draws str centered on (x, y) in color, restores the previous
   font and returns the left edge. */
s32 func_00390E60(s32 x, s32 y, s32 color, s32 str, s32 length) {
    s32 previous_font;
    previous_font = D_001D55E8;
    func_0038E150(1);
    func_0038E7E8_00390E60(color, str, length, 1, 0, 0x80000000UL, (f32)x, (f32)y, 1.0f, 1.0f, 0.0f, 0.0f);
    x -= func_0038E548_00390E60(str, length, 1.0f) >> 1;
    func_0038E150(previous_font);
    return x;
}
/* localdecomp:end func_00390E60 */

LINKER_REMNANT("asm/remnants", func_00390F40);

/* localdecomp:start func_00390F50 */
extern void func_0038E7E8(f32, f32, f32, f32, s32, s32, s32, s32, s32, unsigned long, f32, f32);
/* Draws a string centered horizontally on (x, y) at the given scale. */
void func_00390F50(s32 x, s32 y, s32 color, s32 str, s32 length, f32 scale) {
    func_0038E7E8((f32)x, (f32)y, scale, scale, color, str, length, 1, 0, 0x80000000, 0.0f, 0.0f);
}
/* localdecomp:end func_00390F50 */

/* localdecomp:start func_00390FB0 */
__asm__(".extern D_001D55E8, 4");
extern s32 D_001D55E8;
extern void func_0038E150(s32);
/* Draws a left-aligned string in font 1 at (x, y), then restores the previous font. */
void func_00390FB0(s32 x, s32 y, s32 color, s32 str, s32 length) {
    s32 previous_font;
    previous_font = D_001D55E8;
    func_0038E150(1);
    ((void (*)(s32, s32, s32, s32, s32, unsigned long, f32, f32, f32, f32, f32, f32))func_0038E7E8)(color, str, length, 0, 0, 0x80000000, (f32)x, (f32)y, 1.0f, 1.0f, 0.0f, 0.0f);
    func_0038E150(previous_font);
}
/* localdecomp:end func_00390FB0 */

LINKER_REMNANT("asm/remnants", func_00391068);

/* localdecomp:start func_00391078 */
extern void func_0038E7E8(f32, f32, f32, f32, s32, s32, s32, s32, s32, unsigned long, f32, f32);
/* Draws a left-aligned string at (x, y) at the given scale. */
void func_00391078(s32 color, s32 str, s32 length, f32 x, f32 y, f32 scale) {
    func_0038E7E8(x, y, scale, scale, color, str, length, 0, 0, 0x80000000, 0.0f, 0.0f);
}
/* localdecomp:end func_00391078 */

LINKER_REMNANT("asm/remnants", func_003910B0);

/* localdecomp:start func_003910C0 */
/* Initializes a text box record by calling func_0038F9E0 with the same arguments. */
void func_003910C0(s16 *box, s32 top, s32 bottom, s32 left, s32 right, s32 anchor_x, s32 anchor_y, s32 line_height, s32 flags) {
    func_0038F9E0(box, top, bottom, left, right, anchor_x, anchor_y, line_height, flags);
}
/* localdecomp:end func_003910C0 */

/* PAL candidate for func_003910E0 (US draft of func_0038C8A8).
   The called helper is PAL's func_0038FA18 (the US func_0038B1E8), which lives in
   this same source file (src/frontbin/38DED0.c). */


/* localdecomp:start func_003910E0 */
extern void func_0038FA18(s32, long, s32, s32, unsigned long, s32, f32, f32);
/* Draws wrapped text str in box at scale 1 with a black, half-opaque shadow color; e is ignored. */
void func_003910E0(s32 box, s32 color, s32 str, s32 length, s32 e, s32 g) {
    func_0038FA18(box, color, str, length, 0x80000000, g, 1.0f, 1.0f);
}
/* localdecomp:end func_003910E0 */

LINKER_REMNANT("asm/remnants", func_00391110);

/* Candidate for func_00391130 (frontbin, PAL).
   US draft of rac3-uya-decomp func_0038C8F8; the US callee func_0038B1E8 is
   func_0038FA18 in PAL (same file, still INCLUDE_ASM there), so the call
   target changes with the symbol. */

/* localdecomp:start func_00391130 */
extern s32 D_001D55E8;
extern void func_0038E150(s32);
extern void func_0038FA18(s32, long, s32, s32, unsigned long, s32, f32, f32);
/* Draws wrapped text in a box at scale 1 using font 1, then restores the previous font. */
void func_00391130(s32 box, s32 color, s32 str, s32 length) {
    s32 previous_font = D_001D55E8;
    func_0038E150(1);
    ((void (*)(s32, s32, s32, s32, f32, f32, unsigned long))func_0038FA18)(box, color, str, length, 1.0f, 1.0f, 0x80000000UL);
    func_0038E150(previous_font);
}
/* localdecomp:end func_00391130 */

/* PAL version of the US draft of func_003911B8 (rac3-uya-decomp func_0038C980).
   The US callee func_0038B1E8 is func_0038FA18 in PAL. */

/* localdecomp:start func_003911B8 */
extern void func_0038FA18(s32, long, s32, s32, unsigned long, s32, f32, f32);
/* Draws wrapped text str in box at scale 1 with a black, half-opaque shadow color; e is ignored. */
void func_003911B8(s32 box, s32 color, s32 str, s32 length, s32 e, s32 g) {
    func_0038FA18(box, color, str, length, 0x80000000, g, 1.0f, 1.0f);
}
/* localdecomp:end func_003911B8 */

LINKER_REMNANT("asm/remnants", func_003911E8);

/* US draft of func_003911F0 (rac3-uya-decomp func_0038C9B8, commit 13cf5c5), names moved to PAL addresses
   where known. The callee is the PAL func_0038FA18 (US func_0038B1E8). */


/* localdecomp:start func_003911F0 */
extern void func_0038FA18(s32, long, s32, s32, unsigned long, s32, f32, f32);
/* Draws wrapped text str in box with scale on both axes and shadow_color for the shadow; e is
   ignored. */
void func_003911F0(s32 box, s32 color, s32 str, s32 length, s32 e, s32 g, s32 shadow_color, f32 scale) {
    func_0038FA18(box, color, str, length, shadow_color, g, scale, scale);
}
/* localdecomp:end func_003911F0 */

/* localdecomp:start func_00391210 */
extern void func_00390388();
/* Calls func_00390388 to draw a list of strings in a box, leaving out its fifth and sixth
   arguments. */
void func_00391210(s32 box, s32 color, s32 strs, s32 string_count, s32 e, s32 f, s16 selected, long selected_color, s32 out_x, s32 out_y) {
    func_00390388(box, color, strs, string_count, selected, selected_color, out_x, out_y);
}
/* localdecomp:end func_00391210 */

/* localdecomp:start func_00391240 */
extern f32 func_00390BF8(s32, s32, s32, f32);
extern void func_0038E7E8_00391240(s32, s32, s32, f32, f32, f32, f32, f32, s32, s32, unsigned long, f32);
/* Draws a string centered horizontally on (x, y), scaled down as needed to fit max_width pixels
   but not below min_scale. */
void func_00391240(s32 x, s32 y, s32 color, s32 str, s32 length, s32 max_width, f32 min_scale) {
    f32 scale = func_00390BF8(str, length, max_width, min_scale);
    func_0038E7E8_00391240(color, str, length, (f32)x, (f32)y, scale, scale, 0.0f, 1, 0, 0x80000000UL, 0.0f);
}
/* localdecomp:end func_00391240 */

/* localdecomp:start func_003912E8 */
extern void func_0038DED0();
 
/* Uploads the font textures if needed (func_0038DED0). */
void func_003912E8(void) {
    func_0038DED0();
}
/* localdecomp:end func_003912E8 */

/* localdecomp:start func_00391308 */
extern f32 func_00390BF8();
 
/* Passes its arguments on to func_00390BF8 and returns the fitting scale. */
void func_00391308(void) {
    func_00390BF8();
}
/* localdecomp:end func_00391308 */
