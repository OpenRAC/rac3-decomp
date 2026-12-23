#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

typedef struct { f32 x, y; } V2_003A7690;
typedef struct { s32 a, b, c, d, e, f; } T6_003A7690;
typedef struct {
    f32 *pos;        
    u8 pad4[4];
    u32 *color;      
    u32 *font;       
    u8 bracket[0x3C];
    u8 top_piece[0x13C];
    s32 w;           
    s32 h;           
    s32 line_count;
    u8 pad194[8];
    s32 xoff;        
    u8 pad1A0[4];
    s32 style;
    u8 pad1A8[8];
    f32 f1B0;        
    u8 pad1B4[4];
    s32 text[1];     
} O_003A7690;
extern V2_003A7690 D_001D8440[];
extern V2_003A7690 D_001D8448[];
extern f32 D_001D8450;
extern T6_003A7690 D_001D8458[];
extern T6_003A7690 D_001D8470[];
extern s32 D_001D55E8;
extern void func_0038C310_003ACC38(s32, s32, s32, s32, s32, u32 *);
extern void func_003AAED0(void *, f32, f32, f32, f32);
extern void func_003AAFF8(void *, f32, f32, f32, f32);
extern void func_003AB398(void *);
extern void func_0038E150(s32);
extern void func_0038E7E8_003ACC38(unsigned long, s32, s32, f32, f32, f32, f32, s32, s32, unsigned long, f32, f32);
/* localdecomp:start func_003ACC38 */
/* Draws a message box: the shaded rectangle, the mirrored copies of the two frame pieces around
   its edges, and then its lines of text. */
void func_003ACC38(void *box_ptr) {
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
    func_0038C310_003ACC38(box->pos[0] - box->w, box->pos[1] - box->h, box->pos[0] + box->w + 2.0f, box->pos[1] + box->h, 0xFFFFF0, colors);
    bracket_offset = D_001D8440[0];
    top_offset = D_001D8448[0];
    scale = 1.0f;
    if (box->style == 0) scale = D_001D8450;
    line_height = 16;
    i = 0;
    func_003AAED0(box->bracket, box->pos[0] - box->w - bracket_offset.x, box->pos[1] - box->h - bracket_offset.y, 0.0f, 0.0f);
    func_003AAFF8(box->bracket, -scale, scale, 0.0f, 0.0f);
    func_003AB398(box->bracket);
    func_003AAED0(box->bracket, box->pos[0] + box->w + bracket_offset.x + 1.0f, box->pos[1] - box->h - bracket_offset.y, 0.0f, 0.0f);
    func_003AAFF8(box->bracket, scale, scale, 0.0f, 0.0f);
    func_003AB398(box->bracket);
    func_003AAED0(box->top_piece, box->pos[0] + box->w + top_offset.x, box->pos[1] - box->h - top_offset.y, 0.0f, 0.0f);
    func_003AAFF8(box->top_piece, scale, scale, 0.0f, 0.0f);
    func_003AB398(box->top_piece);
    func_003AAED0(box->top_piece, box->pos[0] - box->w - top_offset.x + 1.0f, box->pos[1] - box->h - top_offset.y, 0.0f, 0.0f);
    func_003AAFF8(box->top_piece, -scale, scale, 0.0f, 0.0f);
    func_003AB398(box->top_piece);
    func_003AAED0(box->top_piece, box->pos[0] + box->w + top_offset.x, box->pos[1] - box->h - top_offset.y + box->f1B0, 0.0f, 0.0f);
    func_003AAFF8(box->top_piece, scale, -scale, 0.0f, 0.0f);
    func_003AB398(box->top_piece);
    func_003AAED0(box->top_piece, box->pos[0] - box->w - top_offset.x + 1.0f, box->pos[1] - box->h - top_offset.y + box->f1B0, 0.0f, 0.0f);
    func_003AAFF8(box->top_piece, -scale, -scale, 0.0f, 0.0f);
    func_003AB398(box->top_piece);
    text_x = box->pos[0] - box->w + box->xoff;
    text_y = box->pos[1] - box->h;
    t1 = D_001D8458[0];
    t2 = D_001D8470[0];
    switch (box->style) {
    case 0:
        if (box->text[0] != 0) {
            for (; i < box->line_count; i++) {
                s32 old = D_001D55E8;
                func_0038E150(1);
                func_0038E7E8_003ACC38(*box->font, box->text[i], -1, text_x + t2.c, text_y + t2.d + i * line_height, 1.0f, 1.0f, 0, 1, 0x80000000, 2.0f, 2.0f);
                func_0038E150(old);
            }
        }
        break;
    case 1:
        if (box->text[0] != 0) {
            for (; i < box->line_count; i++) {
                func_0038E150(1);
                func_0038E7E8_003ACC38(*box->font, box->text[i], -1, text_x + t1.c, text_y + t1.d + i * line_height + 2, 1.0f, 1.0f, 0, 1, 0x80000000, 2.0f, 2.0f);
            }
        }
        break;
    case 2:
        break;
    }
}
/* localdecomp:end func_003ACC38 */
