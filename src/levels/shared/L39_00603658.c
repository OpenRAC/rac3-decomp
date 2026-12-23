#include "common.h"

/* localdecomp:start func_L39_00603658 */
typedef struct { u8 b[8]; } V8_00603658;
typedef struct { u8 b[24]; } V24_00603658;
typedef struct { f32 x, y; } F2_00603658;
typedef struct { s32 v[6]; } I6_00603658;
typedef struct {
    f32 *pos;            /* 0x0 */
    u8 p4[4];
    u32 *col;            /* 0x8 */
    u32 *c;              /* 0xC */
    u8 r1[0x3C];         /* 0x10 */
    u8 r2[0x13C];        /* 0x4C */
    s32 half_width;
    s32 half_height;
    s32 line_count;
    u8 p194[8];
    s32 text_x_offset;
    u8 p1A0[4];
    s32 style;
    u8 p1A8[8];
    f32 f1B0;
    u8 p1B4[4];
    s32 lines[1];
} O_00603658;
__asm__(".extern D_L39_002454B4, 4");
extern V8_00603658 D_L39_002454A0 __attribute__((section(".data")));
extern V8_00603658 D_L39_002454A8 __attribute__((section(".data")));
extern V24_00603658 D_L39_002454B8;
extern V24_00603658 D_L39_002454D0;
extern s32 *D_L39_00241120;
extern s32 D_L39_00241470;
extern f32 D_L39_002454B0;
extern f32 D_L39_002454B4;
extern f32 D_L39_00241150[] __attribute__((section(".sdata")));
extern void func_0038C310(s32, s32, s32, s32, s32, void *);
extern void func_0038E150(s32);
extern void func_0038E7E8(unsigned long, s32, s32, f32, f32, f32, f32, s32, s32, unsigned long, f32, f32);
extern void func_003AAED0(void *, f32, f32, f32, f32);
extern void func_003AAFF8(void *, f32, f32, f32, f32);
extern void func_L39_006015C0(void *);

static __inline__ u32 setAlpha_00603658(u32 c, s32 a) {
    return (c & 0xFFFFFF) | (a << 24);
}

/* Draws a message box: its background, the corner and edge models around it and its lines of
   text. Style 1 scales the text for split screen. */
void func_L39_00603658(O_00603658 *box) {
    u32 colors[4];
    F2_00603658 corner_offset;
    F2_00603658 edge_offset;
    I6_00603658 C1;
    I6_00603658 C2;
    f32 model_scale;
    f32 text_scale;
    s32 ix, iy;
    s32 i, save, step;
    u32 c;
    s32 alpha;
    c = *box->col;
    alpha = c >> 24;
    if (alpha > 0x60) alpha = 0x60;
    c = setAlpha_00603658(c, alpha);
    colors[0] = c; colors[1] = c; colors[2] = c; colors[3] = c;
    func_0038C310((s32)(box->pos[0] - box->half_width), (s32)(box->pos[1] - box->half_height),
                  (s32)(box->pos[0] + box->half_width + 2.0f), (s32)(box->pos[1] + box->half_height),
                  0xFFFFF0, colors);
    *(V8_00603658 *)&corner_offset = D_L39_002454A0;
    *(V8_00603658 *)&edge_offset = D_L39_002454A8;
    model_scale = 1.0f;
    if (box->style == 0) {
        model_scale = (*D_L39_00241120 >= 3) ? D_L39_002454B4 : D_L39_002454B0;
    }
    text_scale = 1.0f;
    if (*D_L39_00241120 >= 2) {
        text_scale = D_L39_00241150[*D_L39_00241120 - 1] / D_L39_00241150[0];
    }
    step = 16;
    i = 0;
    func_003AAED0(box->r1, box->pos[0] - box->half_width - corner_offset.x, box->pos[1] - box->half_height - corner_offset.y, 0.0f, 0.0f);
    func_003AAFF8(box->r1, -model_scale, model_scale, 0.0f, 0.0f);
    func_L39_006015C0(box->r1);
    func_003AAED0(box->r1, box->pos[0] + box->half_width + corner_offset.x + 1.0f, box->pos[1] - box->half_height - corner_offset.y, 0.0f, 0.0f);
    func_003AAFF8(box->r1, model_scale, model_scale, 0.0f, 0.0f);
    func_L39_006015C0(box->r1);
    func_003AAED0(box->r2, box->pos[0] + box->half_width + edge_offset.x, box->pos[1] - box->half_height - edge_offset.y, 0.0f, 0.0f);
    func_003AAFF8(box->r2, model_scale, model_scale, 0.0f, 0.0f);
    func_L39_006015C0(box->r2);
    func_003AAED0(box->r2, box->pos[0] - box->half_width - edge_offset.x + 1.0f, box->pos[1] - box->half_height - edge_offset.y, 0.0f, 0.0f);
    func_003AAFF8(box->r2, -model_scale, model_scale, 0.0f, 0.0f);
    func_L39_006015C0(box->r2);
    func_003AAED0(box->r2, box->pos[0] + box->half_width + edge_offset.x, box->pos[1] - box->half_height - edge_offset.y + box->f1B0, 0.0f, 0.0f);
    func_003AAFF8(box->r2, model_scale, -model_scale, 0.0f, 0.0f);
    func_L39_006015C0(box->r2);
    func_003AAED0(box->r2, box->pos[0] - box->half_width - edge_offset.x + 1.0f, box->pos[1] - box->half_height - edge_offset.y + box->f1B0, 0.0f, 0.0f);
    func_003AAFF8(box->r2, -model_scale, -model_scale, 0.0f, 0.0f);
    func_L39_006015C0(box->r2);
    ix = (s32)(box->pos[0] - box->half_width + box->text_x_offset);
    iy = (s32)(box->pos[1] - box->half_height);
    *(V24_00603658 *)&C1 = D_L39_002454B8;
    *(V24_00603658 *)&C2 = D_L39_002454D0;
    switch (box->style) {
    case 0:
        if (box->lines[0] != 0 && box->line_count > 0) {
            for (; i < box->line_count; i++) {
                save = D_L39_00241470;
                func_0038E150(1);
                func_0038E7E8(*box->c, box->lines[i], -1, (f32)(ix + C2.v[2]), (f32)(iy + C2.v[3] + i * step), 1.0f, 1.0f,
                              0, 1, 0x80000000, 2.0f, 2.0f);
                func_0038E150(save);
            }
        }
        break;
    case 1:
        if (box->lines[0] != 0 && box->line_count > 0) {
            for (; i < box->line_count; i++) {
                func_0038E150(1);
                if (*D_L39_00241120 >= 2) {
                    func_0038E7E8(*box->c, box->lines[i], -1, (f32)ix + C1.v[2], (f32)iy + C1.v[3] + (f32)(i * step), text_scale, text_scale,
                                  0, 1, 0x80000000, 1.0f, 1.0f);
                } else {
                    func_0038E7E8(*box->c, box->lines[i], -1, (f32)(ix + C1.v[2]), (f32)(iy + C1.v[3] + i * step + 2), 1.0f, 1.0f,
                                  0, 1, 0x80000000, 2.0f, 2.0f);
                }
            }
        }
        break;
    case 2:
        break;
    }
}
/* localdecomp:end func_L39_00603658 */
