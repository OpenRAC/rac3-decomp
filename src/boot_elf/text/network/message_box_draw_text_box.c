#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003ACFF0 */
typedef struct { f32 x, y; } V2_003A7690;
typedef struct { s32 a, b, c, d, e, f; } T6_003A7690;
typedef struct {
    f32 *pos;        /* 0x000 */
    u8 pad4[4];
    u32 *color;          /* 0x008 */
    u32 *font;           /* 0x00C */
    u8 bracket[0x3C];    /* 0x010 */
    u8 top_piece[0x13C]; /* 0x04C */
    s32 w;               /* 0x188 */
    s32 h;               /* 0x18C */
    s32 line_count;      /* 0x190 */
    u8 pad194[8];
    s32 xoff;        /* 0x19C */
    u8 pad1A0[4];
    s32 style;        /* 0x1A4 */
    u8 pad1A8[8];
    f32 f1B0;        /* 0x1B0 */
    u8 pad1B4[4];
    s32 text[1];     /* 0x1B8 */
} O_003A7690;
extern V2_003A7690 D_001D8440[];
extern V2_003A7690 D_001D8448[];
extern f32 D_001D8450;
extern T6_003A7690 D_001D8458[];
extern T6_003A7690 D_001D8470[];
extern s32 D_001D55E8;
extern void func_0038C6F0_003ACFF0(s32, s32, s32, s32, s32, u32 *);
extern void func_003AB288(void *, f32, f32, f32, f32);
extern void func_003AB3B0(void *, f32, f32, f32, f32);
extern void func_003AB750(void *);
extern void func_0038E530(s32);
extern void func_0038EBC8_003ACFF0(unsigned long, s32, s32, f32, f32, f32, f32, s32, s32, unsigned long, f32, f32);

/* Draws a message box: the shaded rectangle, the mirrored copies of the two frame pieces around
   its edges, and then its lines of text. */
void func_003ACFF0(void *box_ptr) {
    O_003A7690 *box = box_ptr;
    u32 colors[4];
    V2_003A7690 bracket_offset, top_offset;
    T6_003A7690 t1, t2;
    f32 scale;
    u32 c, alpha;
    s32 text_x, text_y, i, line_height;

    alpha = *box->color >> 24;
    if ((s32)alpha > 0x60) alpha = 0x60;
    c = *box->color & 0xFFFFFF;
    c |= alpha << 24;
    colors[0] = c;
    colors[1] = c;
    colors[2] = c;
    colors[3] = c;
    func_0038C6F0_003ACFF0(box->pos[0] - box->w, box->pos[1] - box->h, box->pos[0] + box->w + 2.0f, box->pos[1] + box->h, 0xFFFFF0, colors);
    bracket_offset = D_001D8440[0];
    top_offset = D_001D8448[0];
    scale = 1.0f;
    if (box->style == 0) scale = D_001D8450;
    line_height = 16;
    i = 0;
    func_003AB288(box->bracket, box->pos[0] - box->w - bracket_offset.x, box->pos[1] - box->h - bracket_offset.y, 0.0f, 0.0f);
    func_003AB3B0(box->bracket, -scale, scale, 0.0f, 0.0f);
    func_003AB750(box->bracket);
    func_003AB288(box->bracket, box->pos[0] + box->w + bracket_offset.x + 1.0f, box->pos[1] - box->h - bracket_offset.y, 0.0f, 0.0f);
    func_003AB3B0(box->bracket, scale, scale, 0.0f, 0.0f);
    func_003AB750(box->bracket);
    func_003AB288(box->top_piece, box->pos[0] + box->w + top_offset.x, box->pos[1] - box->h - top_offset.y, 0.0f, 0.0f);
    func_003AB3B0(box->top_piece, scale, scale, 0.0f, 0.0f);
    func_003AB750(box->top_piece);
    func_003AB288(box->top_piece, box->pos[0] - box->w - top_offset.x + 1.0f, box->pos[1] - box->h - top_offset.y, 0.0f, 0.0f);
    func_003AB3B0(box->top_piece, -scale, scale, 0.0f, 0.0f);
    func_003AB750(box->top_piece);
    func_003AB288(box->top_piece, box->pos[0] + box->w + top_offset.x, box->pos[1] - box->h - top_offset.y + box->f1B0, 0.0f, 0.0f);
    func_003AB3B0(box->top_piece, scale, -scale, 0.0f, 0.0f);
    func_003AB750(box->top_piece);
    func_003AB288(box->top_piece, box->pos[0] - box->w - top_offset.x + 1.0f, box->pos[1] - box->h - top_offset.y + box->f1B0, 0.0f, 0.0f);
    func_003AB3B0(box->top_piece, -scale, -scale, 0.0f, 0.0f);
    func_003AB750(box->top_piece);
    text_x = box->pos[0] - box->w + box->xoff;
    text_y = box->pos[1] - box->h;
    t1 = D_001D8458[0];
    t2 = D_001D8470[0];
    switch (box->style) {
    case 0:
        if (box->text[0] != 0) {
            for (; i < box->line_count; i++) {
                s32 old = D_001D55E8;
                func_0038E530(1);
                func_0038EBC8_003ACFF0(*box->font, box->text[i], -1, text_x + t2.c, text_y + t2.d + i * line_height, 1.0f, 1.0f, 0, 1, 0x80000000, 2.0f, 2.0f);
                func_0038E530(old);
            }
        }
        break;
    case 1:
        if (box->text[0] != 0) {
            for (; i < box->line_count; i++) {
                func_0038E530(1);
                func_0038EBC8_003ACFF0(*box->font, box->text[i], -1, text_x + t1.c, text_y + t1.d + i * line_height + 2, 1.0f, 1.0f, 0, 1, 0x80000000, 2.0f, 2.0f);
            }
        }
        break;
    case 2:
        break;
    }
}
/* localdecomp:end func_003ACFF0 */

/* localdecomp:start func_003AD628 */
/* Does nothing (the draw routine for message boxes of kind 2). */
void func_003AD628(void *a) {
}
/* localdecomp:end func_003AD628 */

/* localdecomp:start func_003AD630 */
void func_003877A0();
void func_003ACFF0(void *);
void func_003AD628(void *);
typedef struct { u8 pad0[0xB0]; f32 fB0; } S_00225980_003A7CD0_003A7CD0;
extern S_00225980_003A7CD0_003A7CD0 D_00225900[];

/* Draws a visible message box according to its kind, with the view's field of view set to 0.62
   while drawing. */
void func_003AD630(void *box) {
    f32 saved_fov;
    s32 kind;

    if (*(*(f32 **)((u8 *)(box) + 4)) != 0.0f) {
        saved_fov = D_00225900->fB0;
        D_00225900->fB0 = 0.62f;
        func_003877A0();
        kind = (*(s32 *)((u8 *)(box) + 0x1A8));
        switch (kind) {                          /* irregular */
        case 0:
            func_003ACFF0(box);
            break;
        case 2:
            func_003AD628(box);
            break;
        }
        D_00225900->fB0 = saved_fov;
        func_003877A0();
    }
}
/* localdecomp:end func_003AD630 */
