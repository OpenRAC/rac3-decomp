#include "common.h"

/* localdecomp:start func_L39_00634F80 */
extern s32 *D_L39_00241120;
extern s32 D_L39_00240300;
extern s32 D_L39_00240304;
extern s32 D_L39_00241470;
extern char *func_00381FF0(s32);
extern void func_0038E150(s32);
extern void func_0038C3B0(s32, s32, s32, s32, s32, s32);
extern void func_L01_00436020(s32, s32, f32, f32, f32, f32);
extern void func_003910C0(void *, s32, s32, s32, s32, s32, s32, s32, s32);
/* func_L39_00593468 with its floats after the integers (rac2's text call is (layout, style, text,
 * length)): the order of this function's argument moves shows it */
extern void func_L39_00593468_00634F80(void *, long, char *, s32, unsigned long, f32, f32);

/* Draws a framed box holding text 0x1280 with a drop shadow, sized and placed differently when
   there are two or more views. */
void func_L39_00634F80(void) {
    s32 box[8];
    s32 font_size, shadow;
    f32 scale, half_width, half_height;
    s32 cx, cy, half_w, half_h, top, bottom, left, right;
    char *text;
    s32 old;

    if (*D_L39_00241120 >= 2) {
        font_size = 14;
        cx = (s32)(D_L39_00240300 * 0.47f);
        cy = (s32)(D_L39_00240304 * 0.81f);
        scale = 0.85f;
        half_width = 0.255f;
        half_height = 0.14f;
        shadow = 1;
    } else {
        font_size = 16;
        cx = (s32)(D_L39_00240300 * 0.465f);
        cy = (s32)(D_L39_00240304 * 0.825f);
        scale = 1.0f;
        half_width = 0.25f;
        half_height = 0.09f;
        shadow = 2;
    }
    half_h = (s32)(half_height * D_L39_00240304);
    half_w = (s32)(half_width * D_L39_00240300);
    top = cy - half_h;
    left = cx - half_w;
    bottom = cy + half_h;
    right = cx + half_w;
    text = func_00381FF0(0x1280);
    old = D_L39_00241470;
    func_0038E150(1);
    func_0038C3B0(top, bottom, left, right, 0x50, 0x500E5092);
    func_L01_00436020(0x33, 0x332299DE, top, bottom, left, right);
    func_003910C0(box, top + shadow, bottom + shadow, left + shadow, right + shadow, cx + shadow, cy + shadow, font_size, 3);
    func_L39_00593468_00634F80(box, (s32)0x80000000, text, -1, 0x80000000UL, scale, scale);
    func_003910C0(box, top, bottom, left, right, cx, cy, font_size, 3);
    func_L39_00593468_00634F80(box, (s32)0x8066CCFF, text, -1, 0x80000000UL, scale, scale);
    func_0038E150(old);
}
/* localdecomp:end func_L39_00634F80 */
