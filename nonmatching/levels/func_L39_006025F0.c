/* r2a (2026-11-30): 3 diff under the cut line (25 under the file's line; the previous draft 7 aligned rows / 168): the loop test as `c == one` with `s32 one = 1;` keeps the hoisted 1 in fp and lets the mode switch's case-1 compare reuse it. Left: retail's `andi a0, v1, 0xff` before the bne and `beq v1, a0` for mode == 1 (c zero-extended into a second register). No change: switch (c) / switch (*p), (c = *p) in the for condition with u8/s8/u16/s32 c, s8 c with (u8)c, u8 one, c == nobreak, buf[idx] = *p. */
/* w4a (2026-11-30): 1 instruction from retail when built with -fopt-stack (the file's line lacks it;
 * retail saves s0-fp with sd in a 0x160 frame, so this function needs its own file cut with
 * "-O2 -G8 -fopt-stack -mno-check-zero-division @ps2as", L39_00602930 staying on the old line).
 * check.py --flags "<that line>": 7 aligned rows, all from one missing `andi $a0, $v1, 0xff` after
 * the loop's lbu (u8 c folds it away; an s32 c with (u8)c / (c & 0xFF), or u32/u16/s16 c, keeps the
 * andi but then loop.c stops hoisting the constant 1 into fp, 35 rows). New against wave 13: a
 * Lines_006025F0 sub-struct (base-first addu, unfolded [n-1] in the pre-loop store), a top-level
 * `lines` pointer for the memset and pre-loop store plus a block-scoped `lp` in the loop (retail's
 * `move s6, s3` preheader copy), and a user walk pointer p = self->text (cse folds the loop-entry
 * test back to 0x88(s0); the text pseudo and the walker share s1, so `saved` spills to 0x100 as retail).
 */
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
    u8 c;
    s32 one = 1;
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
        if (c == one) {
            *p = 0;
            buf[idx] = 0;
            nobreak = 0;
            {
                Lines_006025F0 *lp = &self->lines;
                lp->l[self->n] = &self->text[i + 1];
            }
            self->n += 1;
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
