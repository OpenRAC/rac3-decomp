#include "common.h"

/* localdecomp:start func_L39_006025F0 */
__asm__(".extern D_L39_00241120, 16");
extern s32 *D_L39_00241120;
extern s32 D_L39_00241470;
extern f32 D_L39_00241150[] __attribute__((section(".sdata")));

typedef struct {
    u8 *l[30];
} Lines_006025F0;

typedef struct {
    f32 *pos;
    f32 *scale;
    u8 pad8[0x80];
    u8 text[0x100];
    u8 pad188[0x8];
    s32 n;
    u8 pad194[0x4];
    s32 f198;
    u8 pad19C[0x8];
    s32 mode;
    u8 pad1A8[0xC];
    s32 maxw;
    Lines_006025F0 lines;
} S_006025F0;

void func_L39_006025F0(S_006025F0 *self, s32 mode, f32 x, f32 y, s32 a4) {
    extern void func_0011D534(void *, s32, s32);
    extern void func_0038E150(s32);
    extern s32 func_L01_00412750(u8 *, s32);
    extern s32 func_L01_00412708(u8 *, s32);
    extern s32 func_L01_00480A78(u8 *, s32, f32);
    u8 buf[256];
    s32 saved;
    s32 w = 1;
    s32 idx = 0;
    s32 i;
    s32 nobreak = 1;
    s32 k;
    s32 c;
    u8 *p;
    Lines_006025F0 *lines = &self->lines;

    self->pos[0] = x;
    self->pos[1] = y;
    self->f198 = a4;
    self->mode = mode;
    self->text[0xFF] = 0;
    self->n = 1;
    self->maxw = 0;
    func_0011D534(buf, 0, 0x100);
    func_0011D534(lines, 0, 0x78);
    saved = D_L39_00241470;
    p = self->text;
    lines->l[self->n - 1] = p;
    func_0038E150(1);
    for (i = 0; i < 0xFF && *p != 0; i++, p++) {
        c = *p;
        if ((u8)c == 1) {
            *p = 0;
            buf[idx] = 0;
            nobreak = 0;
            {
                Lines_006025F0 *lp = &self->lines;
                lp->l[self->n] = &self->text[i + 1];
            }
            self->n += 1;
            if (self->mode != 1) {
                if (self->mode < 2) {
                    if (self->mode == 0) {
                        w = func_L01_00412750(buf, -1);
                    }
                }
            } else {
                k = *D_L39_00241120;
                if (k >= 2) {
                    w = func_L01_00480A78(buf, -1, D_L39_00241150[k - 1] / D_L39_00241150[0]);
                } else {
                    w = func_L01_00412708(buf, -1);
                }
            }
            idx = 0;
            self->maxw = self->maxw < w ? w : self->maxw;
        } else {
            buf[idx] = c;
            idx++;
        }
    }
    if (nobreak != 0) {
        switch (self->mode) {
        case 0:
            self->maxw = func_L01_00412750(buf, -1);
            break;
        case 1:
            k = *D_L39_00241120;
            if (k >= 2) {
                self->maxw = func_L01_00480A78(buf, -1, D_L39_00241150[k - 1] / D_L39_00241150[0]);
            } else {
                self->maxw = func_L01_00412708(buf, -1);
            }
            break;
        case 2:
            break;
        }
    } else {
        switch (self->mode) {
        case 0:
            w = func_L01_00412750(buf, -1);
            break;
        case 1:
            k = *D_L39_00241120;
            if (k >= 2) {
                w = func_L01_00480A78(buf, -1, D_L39_00241150[k - 1] / D_L39_00241150[0]);
            } else {
                w = func_L01_00412708(buf, -1);
            }
            break;
        case 2:
            break;
        }
        self->maxw = self->maxw < w ? w : self->maxw;
    }
    func_0038E150(saved);
    self->scale[0] = 1.0f;
}
/* localdecomp:end func_L39_006025F0 */
