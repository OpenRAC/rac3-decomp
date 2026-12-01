/* s1 (2026-11-30): 36 diff with @ps2as (was 53): f8_006A2F50 takes the text limit as a parameter (t->max = max, called with 0x20), so the constant is loaded before the helper's inner call and lives across it in $s1 at the sixth text widget too, as in func_L39_0068FFD8's T_init; D_L39_002487C0 as a sized small array [2] (placeholder size). Left: the three saved registers of self / %hi(D_L39_004B0430) / &spin are rotated (retail $fp / $s6 / $s7; -dl here: &spin 10 refs / 340, self 9 / 380, the high part 10 / 438, so retail's order needs &spin and self at 7 refs or fewer, i.e. their uses inside the helpers on the helpers' own parameter pseudos), two lw $a0 / lwc1 orders and the cell helper's store order. A single-statement move search finds nothing below 36. */
/* r2h (2026-11-30): 53 (was 63): f8 and t7 take (w, h, x, y) so the table loads come in retail's D[2], D[3], D[0]
 * order at those calls; the same for l1 (54) and k6 (56) is not better. u8 *const self, a sized const table: 63;
 * a non-const table: 432; calling func_L39_0068CD28 directly in the helpers: 63. Left: fp/s6/s7 roles and the l1 calls'
 * load order. */
/* w6a (2026-11-30): 63 diff with --flags=@ps2as (was 378): every item is built by a static inline init helper that
 * takes the item's address, as in the matched sibling func_L39_006A69C0 (L39_006A61A0.c): f8/l1/t7/n5/k6/p4/menu
 * helpers and no pointer locals, which gives retail's hoisted stack addresses in retail's spill slots and order
 * (326); the box helper takes sel (318); each cell loop has its own block-scoped q and n (312); t7 takes the label
 * string as a parameter (63). Left: $fp/$s6/$s7 roles (retail fp = self, s7 = &pk, s6 = %hi(D_L39_004B0430)), and
 * at each func_L39_0068CD28 call retail loads D[2] and D[3] before D[0]. */
/* wave 13c c43 (2026-11-28): 378 diff under the line '-O2 -G8 -fopt-stack -mno-check-zero-division @ps2as'
 * (tools/check.py --flags=@ps2as; L39_006A3690.c's line): the li.s constants and the length now match retail. This
 * attempt declares the pointer variables in the order of retail's spill slots (0xEB4 f3, 0xEB8 menu, 0xEC0 f1, ...);
 * left: the slot permutation, fp/s7 roles (retail fp = self, s7 = &pk, s6 = %hi(D_L39_004B0430)) and an extra $f23
 * save. Without any pointer variable (plain &f1 ... &menu) -fopt-stack itself hoists every reused stack address
 * after the box init as retail does (429 diff, in another spill order), so the original most likely had none and the
 * residue is -fopt-stack's pseudo order. r28's notes follow.
 * PAL near miss (wave 13 r28, 2026-11-28), first draft (fresh entry): 429 positional diff under the file's line.
 * Blocker: L39_006A29D0.c's line has no @ps2as, so GNU as turns every li.s of a float literal with a non-zero low
 * half (0.50025, 0.2175, 0.815, 0.15, 0.69, 0.86, 0.335, 0.695, 0.834) into a $gp .lit4 lwc1, where retail has
 * lui/ori/mtc1 (SN's assembler; the sibling menu constructors' files, e.g. L39_006A61A0.c and L39_006B32A8.c,
 * have @ps2as): 20 words shorter, so it cannot match under this line. The rest follows retail: inline cell init
 * in do/while (--n != -1) loops, pointer variables taken after the box init (retail spills them to 0xEB0-0xEE8),
 * direct x.h.type = 0 stores with the pointer passed to func_L39_0068CD28, the name fetched before the type store,
 * const D_L39_004B0430 (t[5]/t[1] stay in f20/f21 across calls), max/sel/f48/w/h stores through the pointers.
 * Left besides li.s: register and spill-slot choice (retail keeps the table's %hi in  and pk's pointer in ). */
#include "common.h"

/* localdecomp:start func_L39_006A2F50 */
typedef struct H_006A2F50 {
    s32 type;
    char name[0x34];
    f32 x;
    f32 y;
    f32 w;
    f32 h;
} H_006A2F50;
typedef struct P_006A2F50 {
    H_006A2F50 h;
    u8 b48;
    s32 f4C;
} P_006A2F50;
typedef struct T_006A2F50 {
    H_006A2F50 h;
    char text[0x50];
    u8 pad98[0x8];
} T_006A2F50;
typedef struct S_006A2F50 {
    H_006A2F50 h;
    f32 f48;
    f32 f4C;
    f32 f50;
    f32 f54;
    s32 f58;
    s32 f5C;
} S_006A2F50;
typedef struct F_006A2F50 {
    H_006A2F50 h;
    u8 b48;
    u8 pad49[0xC7];
    s32 max;
    u8 b114;
    u8 b115;
    u8 b116;
    u8 pad117[9];
} F_006A2F50;
typedef struct N_006A2F50 {
    H_006A2F50 h;
    s32 f48;
    s32 f4C;
    s32 data;
    s32 max;
    s32 f58;
    s32 f5C;
    s32 sel;
    f32 f64;
    u8 pad68[8];
} N_006A2F50;
typedef struct K_006A2F50 {
    H_006A2F50 h;
    s32 f48;
    s32 f4C;
    s32 f50;
    s32 f54;
    s32 f58;
    s32 f5C;
    s32 f60;
    u8 pad64[0xC];
} K_006A2F50;
typedef struct M_006A2F50 {
    H_006A2F50 h;
    s32 f48;
    s32 n;
    void *items[0x60];
} M_006A2F50;

extern u8 D_L39_0047D858[];
extern char D_L39_00248698[];
extern const f32 D_L39_004B0430[];
extern s32 D_L39_002487C0[2];

static __inline__ void item_006A2F50(void *it, void *name, f32 x, f32 y, f32 w, f32 h) {
    extern void func_L39_0068CD28(void *, void *, f32, f32, f32, f32);
    ((H_006A2F50 *)it)->type = 0;
    func_L39_0068CD28(it, name, x, y, w, h);
}

static __inline__ void cell_006A2F50(S_006A2F50 *it) {
    item_006A2F50(it, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    it->h.type = 12;
    it->f58 = -1;
    it->f50 = 0.0f;
    it->f48 = 0.0f;
    it->f54 = 1.0f;
    it->f4C = 1.0f;
    it->f5C = 0x706EC8FF;
}

static __inline__ void f8_006A2F50(F_006A2F50 *t, void *text, f32 w, f32 h, f32 x, f32 y, s32 max) {
    item_006A2F50(t, text, x, y, w, h);
    t->h.type = 8;
    t->b48 = 0;
    t->b114 = 0;
    t->max = max;
    t->b115 = 0;
    t->b116 = 0;
}

static __inline__ void l1_006A2F50(P_006A2F50 *t, void *text, f32 x, f32 y, f32 w, f32 h) {
    item_006A2F50(t, text, x, y, w, h);
    t->h.type = 1;
}

extern void func_00120D28(void *, void *, s32);
static __inline__ void t7_006A2F50(T_006A2F50 *t, void *text, char *label, f32 w, f32 h, f32 x, f32 y) {
    item_006A2F50(t, text, x, y, w, h);
    t->h.type = 7;
    if (label != 0) {
        func_00120D28(t->text, label, 0x4F);
        t->text[0x4F] = 0;
    } else {
        t->text[0] = 0;
    }
}

static __inline__ void n5_006A2F50(N_006A2F50 *t, void *text, f32 x, f32 y, f32 w, f32 h, void *data) {
    item_006A2F50(t, text, x, y, w, h);
    t->data = (s32)data;
    t->h.type = 5;
    t->f48 = 0;
    t->f4C = 0;
    t->max = 8;
    t->f58 = 0;
    t->f5C = 0;
    t->sel = -1;
    t->f64 = 0.0f;
}

static __inline__ void k6_006A2F50(K_006A2F50 *t, void *text, f32 x, f32 y, f32 w, f32 h) {
    item_006A2F50(t, text, x, y, w, h);
    t->h.type = 6;
    t->f50 = 2;
    t->f5C = -1;
    t->f48 = 1;
    t->f4C = 1;
    t->f54 = 1;
    t->f58 = -1;
    t->f60 = -1;
}

static __inline__ void m_006A2F50(M_006A2F50 *t) {
    item_006A2F50(t, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    t->f48 = 0x2E;
    t->n = 0;
    t->h.x = 0.0f;
    t->h.y = 0.0f;
    t->h.w = 1.0f;
    t->h.h = 1.0f;
}

static __inline__ void p4_006A2F50(P_006A2F50 *t, void *text, f32 x, f32 y, f32 w, f32 h, s32 sel) {
    item_006A2F50(t, text, x, y, w, h);
    t->f4C = sel;
    t->h.type = 4;
    t->b48 = 0;
}

void *func_L39_006A2F50(u8 *self) {
    extern void func_L39_00688388(void *);
    extern void func_L39_00689670(void *, void *);
    P_006A2F50 box;
    S_006A2F50 c0[4];
    S_006A2F50 c1[8];
    F_006A2F50 f1;
    F_006A2F50 f2;
    F_006A2F50 f3;
    F_006A2F50 f4;
    T_006A2F50 txt;
    F_006A2F50 f6;
    P_006A2F50 l7;
    P_006A2F50 l8;
    N_006A2F50 spin;
    K_006A2F50 pk;
    P_006A2F50 l11;
    M_006A2F50 menu;
    s32 i;
    void *data;

    func_L39_00688388(self);
    *(u8 **)(self + 0x2A4) = self + 0x340;
    *(void **)(self + 0x60) = D_L39_0047D858;

    p4_006A2F50(&box, D_L39_00248698, 0.50025f, 0.2175f, 0.815f, 0.15f, -1);

    {
        S_006A2F50 *q = c0;
        s32 n = 3;
        do {
            cell_006A2F50(q);
            q++;
        } while (--n != -1);
    }
    {
        S_006A2F50 *q = c1;
        s32 n = 7;
        do {
            cell_006A2F50(q);
            q++;
        } while (--n != -1);
    }

    f8_006A2F50(&f1, func_00381FF0(0xFE6), D_L39_004B0430[2], D_L39_004B0430[3], D_L39_004B0430[0], D_L39_004B0430[5] * 0.0f + D_L39_004B0430[1], 0x20);
    f8_006A2F50(&f2, func_00381FF0(0xFE9), D_L39_004B0430[2], D_L39_004B0430[3], D_L39_004B0430[0], D_L39_004B0430[5] + D_L39_004B0430[1], 0x20);
    f8_006A2F50(&f3, func_00381FF0(0xFEA), D_L39_004B0430[2], D_L39_004B0430[3], D_L39_004B0430[0], D_L39_004B0430[5] * 2.0f + D_L39_004B0430[1], 0x20);
    f8_006A2F50(&f4, func_00381FF0(0x116C), D_L39_004B0430[2], D_L39_004B0430[3], D_L39_004B0430[0], D_L39_004B0430[5] * 3.0f + D_L39_004B0430[1], 0x20);
    t7_006A2F50(&txt, func_00381FF0(0x1607), D_L39_00248698, D_L39_004B0430[2], D_L39_004B0430[3], D_L39_004B0430[0], D_L39_004B0430[5] * 4.0f + D_L39_004B0430[1]);
    f8_006A2F50(&f6, func_00381FF0(0x116D), D_L39_004B0430[2], D_L39_004B0430[3], D_L39_004B0430[0], D_L39_004B0430[5] * 5.0f + D_L39_004B0430[1], 0x20);
    l1_006A2F50(&l7, func_00381FF0(0x169D), D_L39_004B0430[0], D_L39_004B0430[5] * 10.0f + D_L39_004B0430[1], D_L39_004B0430[2], D_L39_004B0430[3]);
    l1_006A2F50(&l8, D_L39_00248698, 0.0f, 0.0f, 0.0f, 0.0f);

    data = func_00381FF0(0x1015);
    n5_006A2F50(&spin, D_L39_00248698, 0.69f, 0.86f, 0.335f, 1.0f, data);

    k6_006A2F50(&pk, func_00381FF0(0xFE7), D_L39_004B0430[12], D_L39_004B0430[17] * 0.0f + D_L39_004B0430[13], D_L39_004B0430[14], D_L39_004B0430[15]);

    l1_006A2F50(&l11, func_00381FF0(0xF8C), 0.695f, 0.834f, 1.0f, 1.0f);

    m_006A2F50(&menu);
    menu.n = 24;
    menu.items[0] = &box;
    for (i = 0; i < 4; i++) {
        c0[i].f58 = 0xED26;
        menu.items[1 + i] = &c0[i];
    }
    for (i = 0; i < 8; i++) {
        c1[i].f58 = D_L39_002487C0[i];
        menu.items[5 + i] = &c1[i];
    }
    menu.items[13] = &f1;
    menu.items[14] = &f2;
    menu.items[15] = &f3;
    menu.items[16] = &f4;
    menu.items[17] = &txt;
    menu.items[18] = &f6;
    menu.items[19] = &l7;
    menu.items[20] = &l8;
    menu.items[21] = &spin;
    menu.items[22] = &pk;
    menu.items[23] = &l11;
    func_L39_00689670(self, &menu);
    *(s32 *)(self + 0x310) = 1;
    *(s32 *)(self + 0x2C0) = 0;
    return self;
}
/* localdecomp:end func_L39_006A2F50 */
