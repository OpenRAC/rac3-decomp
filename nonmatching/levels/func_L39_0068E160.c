/* PAL near miss (wave 13c c41, 2026-11-28), func_L39_0068E160: under the line it needs, the file's line + @ps2as
 * ("-O2 -G8 -fopt-stack -mno-check-zero-division @ps2as", the next file L39_0068EA18.c's line; the four other
 * C functions of L39_0068DDC8.c each MATCH under it, so the whole file can take it once this matches):
 * 436 positional / 365 aligned differences (tools/check.py --flags @ps2as; r29's draft: 537 / 411).
 * Changed against r29 (build/codex/wc41/func_L39_0068E160/gen.py writes this file with option ptr): each widget's
 * address is kept in its own pointer until the list is filled (retail keeps them in s1-s7/fp and the spill slots
 * 0x1164-0x118C), and the fields retail stores through that register (text f110, bar f58/f4C/f54/f5C, list
 * f48/w/h) are written through it while the others (type, the zeroed bytes, bar f48/f50, list x/y/count) are
 * written on the array element, as retail stores them sp-relative; with that the constants 8, 0x20 and 0xC are
 * rematerialized at each use as in retail. Still differs: retail rematerializes the labels' 0.687f and 1.0f at
 * each call (here they are CSE'd into f23/f21 for the whole function), so retail's float registers (f20 y/one,
 * f21 step/zero, f22-f25 0.41/0.475/0.04/0.37) and frame (0x1210 vs 0x1220) differ, and retail keeps 1, 0xB, -1
 * in s2/s3/s6. Literal 1.0f/0.0f, or 0.475/0.41/0.37/0.04 as variables set at the top, change nothing.
 * w7a (2026-11-30): the four labels through a static inline helper lab_0068E160(h, s, x, y, w, h) that sets
 * type 0, calls func_L39_0068CD28 and sets type 1: the inlined 0.687f is then loaded straight into $f12 at each
 * call as in retail (514 positional but difflib-aligned 237 vs 251 before). The labels' 1.0f still shares
 * the hoisted $f21 with `one` (retail loads it into $f14 per call and `one` into $f20 only before label 2);
 * the helper with 1.0f inside its body, or no `one` variable at all, compiles the same. */
#include "common.h"

/* localdecomp:start func_L39_0068E160 */
typedef struct { s32 type; char name[0x34]; f32 x; f32 y; f32 w; f32 h; } H_0068E160;
typedef struct { H_0068E160 b; s32 f48; s32 f4C; s32 f50; s32 f54; s32 f58; s32 f5C; s32 f60; s32 f64; } Panel_0068E160;
typedef struct { H_0068E160 b; u8 f48; u8 pad49[0xC7]; s32 f110; u8 f114; u8 f115; u8 f116; u8 pad117[9]; } Text_0068E160;
typedef struct { H_0068E160 b; f32 f48; f32 f4C; f32 f50; f32 f54; s32 f58; s32 f5C; } Bar_0068E160;
typedef struct { H_0068E160 b; s32 f48; s32 count; void *items[96]; } List_0068E160;

extern u8 D_L39_0047C720[];
__asm__(".extern D_001DC590_sda, 4");
extern u8 D_001DC590_sda[] __attribute__((section(".sdata")));
__asm__(".extern D_001DC58C_sda, 4");
extern f32 D_001DC58C_sda;

static __inline__ void lab_0068E160(H_0068E160 *h, u8 *s, f32 x, f32 y, f32 w, f32 hh) {
    extern void func_L39_0068CD28(void *, u8 *, f32, f32, f32, f32);
    h->type = 0;
    func_L39_0068CD28(h, s, x, y, w, hh);
    h->type = 1;
}

void *func_L39_0068E160(u8 *self) {
    extern void func_L39_00688388(void *);
    extern void func_L39_0068CD28(void *, u8 *, f32, f32, f32, f32);
    extern void func_L39_00689670(void *, void *);
    Panel_0068E160 panel;
    H_0068E160 lab0;
    H_0068E160 lab1;
    H_0068E160 lab2;
    H_0068E160 lab3;
    Text_0068E160 txa[4];
    Bar_0068E160 bar[4];
    Text_0068E160 txb[7];
    List_0068E160 list;
    H_0068E160 *l0, *l1, *l2, *l3;
    Text_0068E160 *ta0, *ta1, *ta2, *ta3;
    Bar_0068E160 *b0, *b1, *b2, *b3;
    Text_0068E160 *tb0, *tb1, *tb2, *tb3, *tb4, *tb5, *tb6;
    List_0068E160 *li;
    f32 y;
    f32 step;
    f32 zero;
    f32 one;
    s32 color;
    u8 *s;

    func_L39_00688388(self);
    *(void **)(self + 0x60) = D_L39_0047C720;
    *(u8 **)(self + 0x2A4) = self + 0x3BC;
    s = func_00381FF0(0x1328);
    panel.b.type = 0;
    func_L39_0068CD28(&panel, D_001DC590_sda, 0.275f, 0.535f, 0.345f, 0.618f);
    panel.b.type = 5;
    panel.f50 = (s32)s;
    panel.f54 = 0xB;
    panel.f60 = -1;
    panel.f48 = 0;
    panel.f4C = 0;
    panel.f58 = 0;
    panel.f5C = 0;
    panel.f64 = 0;

    step = 0.05f;
    s = func_00381FF0(0xF90);
    y = D_001DC58C_sda;
    l0 = &lab0;
    lab_0068E160(l0, s, 0.687f, y, 1.0f, 1.0f);
    y += step;
    s = func_00381FF0(0x10ED);
    l1 = &lab1;
    lab_0068E160(l1, s, 0.687f, y, 1.0f, 1.0f);
    y += step;
    s = func_00381FF0(0xFC1);
    l2 = &lab2;
    lab_0068E160(l2, s, 0.687f, y, 1.0f, 1.0f);
    zero = 0.0f;
    one = 1.0f;
    s = func_00381FF0(0xFC2);
    l3 = &lab3;
    lab_0068E160(l3, s, 0.27f, 0.185f, one, one);
    s = func_00381FF0(0xF8A);
    ta0 = &txa[0];
    txa[0].b.type = 0;
    func_L39_0068CD28(ta0, s, 0.475f, 0.182f, 0.41f, one);
    txa[0].b.type = 8;
    txa[0].f48 = 0;
    txa[0].f114 = 0;
    txa[0].f115 = 0;
    txa[0].f116 = 0;
    ta0->f110 = 0x20;
    s = func_00381FF0(0x10FC);
    ta1 = &txa[1];
    txa[1].b.type = 0;
    func_L39_0068CD28(ta1, s, 0.475f, 0.229f, 0.41f, one);
    txa[1].b.type = 8;
    txa[1].f48 = 0;
    txa[1].f114 = 0;
    txa[1].f115 = 0;
    txa[1].f116 = 0;
    ta1->f110 = 0x20;
    s = func_00381FF0(0x1322);
    ta2 = &txa[2];
    txa[2].b.type = 0;
    func_L39_0068CD28(ta2, s, 0.48f, 0.276f, 0.39f, one);
    txa[2].b.type = 8;
    txa[2].f48 = 0;
    txa[2].f114 = 0;
    txa[2].f115 = 0;
    txa[2].f116 = 0;
    ta2->f110 = 0x20;
    s = func_00381FF0(0x1101);
    ta3 = &txa[3];
    txa[3].b.type = 0;
    func_L39_0068CD28(ta3, s, 0.475f, 0.32299998f, 0.41f, one);
    txa[3].b.type = 8;
    txa[3].f48 = 0;
    txa[3].f114 = 0;
    txa[3].f115 = 0;
    txa[3].f116 = 0;
    ta3->f110 = 0x20;

    color = 0x706EC8FF;
    b0 = &bar[0];
    bar[0].b.type = 0;
    func_L39_0068CD28(b0, D_001DC590_sda, 0.877f, 0.36999997f, 0.03f, 0.04f);
    bar[0].b.type = 0xC;
    b0->f58 = 0xED26;
    bar[0].f48 = zero;
    bar[0].f50 = zero;
    b0->f4C = one;
    b0->f54 = one;
    b0->f5C = color;
    b1 = &bar[1];
    bar[1].b.type = 0;
    func_L39_0068CD28(b1, D_001DC590_sda, 0.83699995f, 0.36999997f, 0.03f, 0.04f);
    bar[1].b.type = 0xC;
    b1->f58 = 0xED26;
    bar[1].f48 = zero;
    bar[1].f50 = zero;
    b1->f4C = one;
    b1->f54 = one;
    b1->f5C = color;
    b2 = &bar[2];
    bar[2].b.type = 0;
    func_L39_0068CD28(b2, D_001DC590_sda, 0.797f, 0.36999997f, 0.03f, 0.04f);
    bar[2].b.type = 0xC;
    b2->f58 = 0xED26;
    bar[2].f48 = zero;
    bar[2].f50 = zero;
    b2->f4C = one;
    b2->f54 = one;
    b2->f5C = color;
    b3 = &bar[3];
    bar[3].b.type = 0;
    func_L39_0068CD28(b3, D_001DC590_sda, 0.75699997f, 0.36999997f, 0.03f, 0.04f);
    bar[3].b.type = 0xC;
    b3->f58 = 0xED26;
    bar[3].f48 = zero;
    bar[3].f50 = zero;
    b3->f4C = one;
    b3->f54 = one;
    b3->f5C = color;

    s = func_00381FF0(0x160B);
    tb0 = &txb[0];
    txb[0].b.type = 0;
    func_L39_0068CD28(tb0, s, 0.475f, 0.36999997f, 0.41f, one);
    txb[0].b.type = 8;
    txb[0].f48 = 0;
    txb[0].f114 = 0;
    txb[0].f115 = 0;
    txb[0].f116 = 0;
    tb0->f110 = 0x20;
    s = func_00381FF0(0x12A4);
    tb1 = &txb[1];
    txb[1].b.type = 0;
    func_L39_0068CD28(tb1, s, 0.475f, 0.41699997f, 0.41f, one);
    txb[1].b.type = 8;
    txb[1].f48 = 0;
    txb[1].f114 = 0;
    txb[1].f115 = 0;
    txb[1].f116 = 0;
    tb1->f110 = 0x20;
    s = func_00381FF0(0x1334);
    tb2 = &txb[2];
    txb[2].b.type = 0;
    func_L39_0068CD28(tb2, s, 0.475f, 0.46399996f, 0.41f, one);
    txb[2].b.type = 8;
    txb[2].f48 = 0;
    txb[2].f114 = 0;
    txb[2].f115 = 0;
    txb[2].f116 = 0;
    tb2->f110 = 0x20;
    s = func_00381FF0(0x1335);
    tb3 = &txb[3];
    txb[3].b.type = 0;
    func_L39_0068CD28(tb3, s, 0.475f, 0.511f, 0.41f, one);
    txb[3].b.type = 8;
    txb[3].f48 = 0;
    txb[3].f114 = 0;
    txb[3].f115 = 0;
    txb[3].f116 = 0;
    tb3->f110 = 0x20;
    s = func_00381FF0(0x1336);
    tb4 = &txb[4];
    txb[4].b.type = 0;
    func_L39_0068CD28(tb4, s, 0.475f, 0.55799997f, 0.41f, one);
    txb[4].b.type = 8;
    txb[4].f48 = 0;
    txb[4].f114 = 0;
    txb[4].f115 = 0;
    txb[4].f116 = 0;
    tb4->f110 = 0x20;
    s = func_00381FF0(0x1337);
    tb5 = &txb[5];
    txb[5].b.type = 0;
    func_L39_0068CD28(tb5, s, 0.475f, 0.60499996f, 0.41f, one);
    txb[5].b.type = 8;
    txb[5].f48 = 0;
    txb[5].f114 = 0;
    txb[5].f115 = 0;
    txb[5].f116 = 0;
    tb5->f110 = 0x20;
    s = func_00381FF0(0x133E);
    tb6 = &txb[6];
    txb[6].b.type = 0;
    func_L39_0068CD28(tb6, s, 0.475f, 0.65199995f, 0.41f, one);
    txb[6].b.type = 8;
    txb[6].f48 = 0;
    txb[6].f114 = 0;
    txb[6].f115 = 0;
    txb[6].f116 = 0;
    tb6->f110 = 0x20;

    li = &list;
    list.b.type = 0;
    func_L39_0068CD28(li, 0, one, one, one, one);
    li->f48 = 0x2E;
    list.b.y = zero;
    list.count = 0;
    list.b.x = zero;
    li->b.h = one;
    li->b.w = one;
    list.count = 20;
    list.items[0] = &panel;
    list.items[1] = l0;
    list.items[2] = l1;
    list.items[3] = l2;
    list.items[4] = l3;
    list.items[5] = ta0;
    list.items[6] = ta1;
    list.items[7] = ta2;
    list.items[8] = ta3;
    list.items[9] = tb0;
    list.items[10] = tb1;
    list.items[11] = tb2;
    list.items[12] = tb3;
    list.items[13] = tb4;
    list.items[14] = tb5;
    list.items[15] = tb6;
    list.items[16] = b0;
    list.items[17] = b1;
    list.items[18] = b2;
    list.items[19] = b3;
    func_L39_00689670(self, li);
    return self;
}
/* localdecomp:end func_L39_0068E160 */
