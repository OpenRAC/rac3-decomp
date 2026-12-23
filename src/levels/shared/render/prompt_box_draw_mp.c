#include "common.h"

/* localdecomp:start func_L39_00602930 */
typedef struct {
    s16 top;
    s16 bottom;
    s16 f4;
    s16 f6;
    s16 center_x;
    s16 center_y;
    s16 width;
    s16 height;
    s16 f10;
    s16 flags;
    s16 f14;
    s16 f16;
    s16 shadow_x;
    s16 shadow_y;
} S_00602930;

extern s32 D_L39_00240300[2];
extern char D_L39_002453E8[];
extern char D_L39_002453F8[];
extern char D_L39_00245408[];
extern char D_L39_00245440[];
extern char D_L39_00245478[];
extern char D_L39_00245480[];
extern char D_L39_00245490[];
extern s32 func_00120048(u8 *, u8 *, ...);
extern void func_00391130();
extern void func_L01_00412C28(s32 a, s32 b, s32 c, s32 d, s32 e, s32 g);
extern void func_L39_00593468(void *, f32, f32, s32, char *, s32, unsigned long);
extern void func_0038C3B0(s32, s32, s32, s32, s32, s32);
extern void func_L39_00602D90(u8 *, s32, u32, f32, f32, f32, f32);

/* Draws a centered prompt box: builds the string from a3 and up to two inserted strings,
   measures it, draws the background and frame around it, then the text with a shadow. mode picks
   one of three text routines. */
void func_L39_00602930(void *models, S_00602930 *box, s32 color, char *format, s32 mode, s32 center, s32 length,
                       s32 arg_order, char *arg1, char *arg2, u8 alt_format) {
    char buf[0x200];
    s32 saved_flags = box->flags;
    s32 l, r, t, b;
    s32 w, h;
    s32 x, y;

    box->flags |= 3;
    if (arg1 != 0) {
        if (arg2 != 0) {
            if (alt_format != 0) {
                if (arg_order != 0) {
                    func_00120048(buf, D_L39_002453E8, format, 1, arg1, 1, arg2);
                } else {
                    func_00120048(buf, D_L39_002453F8, format, 1, 1, arg1, 1, arg2);
                }
            } else {
                if (arg_order != 0) {
                    func_00120048(buf, D_L39_00245408, format, 1, arg1, arg2);
                } else {
                    func_00120048(buf, D_L39_00245440, format, 1, 1, arg1, arg2);
                }
            }
        } else {
            if (arg_order != 0) {
                func_00120048(buf, D_L39_00245478, format, 1, arg1);
            } else {
                func_00120048(buf, D_L39_00245480, format, 1, 1, arg1);
            }
        }
    } else {
        func_00120048(buf, D_L39_00245490, format);
    }
    box->flags |= 4;
    switch (mode) {
    case 0:
        func_00391130(box, color, buf, length);
        break;
    case 1:
        func_L39_00593468(box, 1.0f, 1.0f, color, buf, length, 0x80000000UL);
        break;
    case 2:
        ((void (*)(void *, s32, char *, s32))func_L01_00412C28)(box, color, buf, length);
        break;
    }
    if (center) {
        box->top = (D_L39_00240300[1] - box->height) >> 1;
        box->bottom = box->top + box->height;
        box->center_y = box->top + (box->height >> 1);
    }
    switch (mode) {
    case 0:
        func_00391130(box, color, buf, length);
        break;
    case 1:
        func_L39_00593468(box, 1.0f, 1.0f, color, buf, length, 0x80000000UL);
        break;
    case 2:
        ((void (*)(void *, s32, char *, s32))func_L01_00412C28)(box, color, buf, length);
        break;
    }
    h = (box->width >> 1) + 10;
    w = (box->height >> 1) + 5;
    box->flags &= ~4;
    y = box->center_x;
    x = box->center_y;
    l = x - w;
    r = x + w;
    t = y - h;
    b = y + h;
    func_0038C3B0(l, r, t, b, 0x60, 0x600E5092);
    func_L39_00602D90(models, 0x60, 0x332299DE, l, r, t, b);
    box->flags |= 0x20;
    box->shadow_x = 2;
    box->shadow_y = 2;
    switch (mode) {
    case 0:
        func_00391130(box, color, buf, length);
        break;
    case 1:
        func_L39_00593468(box, 1.0f, 1.0f, color, buf, length, 0x80000000UL);
        break;
    case 2:
        ((void (*)(void *, s32, char *, s32))func_L01_00412C28)(box, color, buf, length);
        break;
    }
    box->flags = saved_flags;
}
/* localdecomp:end func_L39_00602930 */
