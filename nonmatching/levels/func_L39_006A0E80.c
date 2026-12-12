/* k11 (2026-12-11, Opus 5.5): MATCH under `-O2 -G8 -fopt-stack -mno-check-zero-division @ps2as` (338 under the
 * file's current line). TO CHECK THIS FILE: give that line to all of L39_006A0E68.c (its other C function,
 * func_L39_006A1730, matches under both lines) or cut it at 0x006A0E80. Earlier versions used a steering local and
 * a second name for the empty string; the honesty review found that plain literal "" uses give the same bytes, and
 * this file is that plain version. Not moved to src/ yet: it needs an independent review. */
/* 2026-12-12. Passing the string id to the inline spinner and looking it up
 * inside gives 18 differences. Looking it up in the caller gives 2 with kind
 * passed in, 29 with a constant kind. Separate cell UV pairs also give 29
 * with a constant kind. */
/* PAL near miss, func_L39_006A0E80: 2 diff (ck1.sh, level 39) under `-O2 -G8 -fopt-stack
 * -mno-check-zero-division @ps2as` (needs that line for L39_006A0E68.c; func_L39_006A1730 matches under it).
 * Left: the spin's kind 5 is rematerialised by reload into $a1 (`addiu $a1, $zero, 5` / `sw $a1, 0x420($sp)`)
 * where retail has $v0. Everything else matches.
 * k9 a1 retake4 (2026-12-10), from 159 rows (k9/c4 draft) to 2:
 * - Option lists as array initialisers with the calls inside (`char *a[11] = { func_00381FF0(0xFBF), ... }`):
 *   2.95's safe_from_p fails on the calls, so expand builds a temporary and block-copies it: retail's
 *   tmp + ldl/ldr/sdl/sdr copy (159 -> 140; L39_006B2120.c/L39_006A4510.c use the same form).
 * - `extern void *func_L39_006CC120(void *)` and `void *func_L39_00688388(void *)` (constructors return this):
 *   puts self + 0x1644 in $v1 as retail.
 * - `char *const empty = D_L39_002485E0;` at the top, used for the one-entry option list: c-decl's
 *   decl_constant_value folds the use to the address, but the init still expands first, and its
 *   HIGH(D_L39_002485E0) stays in cse's table after the LO_SUM dies; the later use shares that HIGH, which
 *   crosses the calls into $s0 and sched2 hoists `lui $s0, 0x25` into the prologue as retail. A plain
 *   variable (118) or the list hoisted to the top (116) don't share it. (A dead `str = ""` init gives the
 *   same; this const form is used, not dead.)
 * - The spin's kind as a parameter (`spin(..., 5, 12, -1)`): the inline parameter copy of 5 is one more
 *   floating insn in sched1 ahead of the label call, which moves the colour's `lui $a2, 0x706e` after it
 *   as retail (29 -> 2). Its cost is the last 2 rows: the parameter pseudo crosses the base call, gets no
 *   register, and reload rematerialises it from its REG_EQUIV; the reload-register rotation (last_spill_reg
 *   over v0/v1/a0/a1/a2) lands on $a1. A plain `p->b.kind = 5` loses the colour placement (29).
 * Tried without effect on the 2: kind stored at each position of the spin's stores (positions 1-3 give 2,
 * later 15, first 410), kind first/last in the parameter list, label/text order, u8/s16/int kind, max or
 * sel as constants (2 / 385), kind passed through a base helper for the spin or all widgets (410/453),
 * kind as a parameter of the other widgets (no change). Next lever: what retail does to make the 5 a
 * $v0 reload (one reload more or fewer before insn 657 shifts the rotation), e.g. the colour's
 * spill/reload chain (lw/ori/sw at 0x7EC) in another order before reload.
 * k9 a1 eighth shift (2026-12-10), pass research, still 2:
 * - Reload here is the 2.9-ee/2.95 hybrid: one function-wide spill set {v0,v1,a0,a1,a2} with round-robin
 *   last_spill_reg, limited per insn to regs not live (finish_spills / choose_reload_regs). Reload order
 *   before the spin: ... a0 (insn 1023, the 0x7e8 store); kind 5 (1026) takes a1, the spin's 12 (1029) a2,
 *   the cell's 12 (1032, cse-merged into the spin's n pseudo) v0. Retail's v0 for kind with a2 for 12 is
 *   what a NON-reload kind gives: a local pseudo after the base call gets v0 from local-alloc, and 12 then
 *   skips a1 (live: the next call's $a1 is set before insn 660) to a2. So retail's kind is most likely a
 *   plain constant store, and the colour lui placement comes from something else.
 * - sched1 (haifa, 2-issue): the floaters (constant sets with no deps) fill the single-issue cycles in
 *   priority order. Free slots t=8,10,11,12 then t=18; with kind as a param: 5 (prio 39), 12 (38), -1 (36),
 *   0xED26 (32) take them and the colour lui (31) lands at t=18 as retail. With kind constant the lui gets
 *   t=12 (29 rows). Retail needs a fourth alu floater with priority > 31 that leaves no trace after reload
 *   and does not consume a reload register.
 * - Zero-valued parameters (s32 or f32) for any of f48/f4C/f58/f5C/f64 do not float: cse folds 0 into the
 *   store before sched1 (45 + 45 variants, all 29). Sweep of param-vs-constant for spin kind/n/sel and cell
 *   kind/id/colour/uv (128 variants): 2 only when spin kind and sel are params; everything else 29 or more.
 * - Open: an invisible floater candidate (a non-zero constant whose use reload can rewrite without a
 *   register), or a shape that fills one of the t=8..12 single-issue cycles with a chain insn. */
#include "common.h"

/* localdecomp:start func_L39_006A0E80 */
typedef struct { s32 kind; u8 pad04[0x34]; f32 x, y, w, h; } B_006A0E80;
typedef struct {
    B_006A0E80 b;
    s32 id, count;
    void *children[13];
    u8 pad84[0x14C];
} Root_006A0E80;
typedef struct {
    B_006A0E80 b;
    s32 count;
    void *options;
    s32 value;
    u8 pad54[0x1C];
} Select_006A0E80;
typedef struct { B_006A0E80 b; u8 pad48[8]; } Small_006A0E80;
typedef struct { B_006A0E80 b; char text[80]; u8 pad98[8]; } Text_006A0E80;
typedef struct {
    B_006A0E80 b;
    s32 f48, f4C;
    char *label;
    s32 max;
    s32 f58, f5C;
    s32 sel;
    s32 f64;
    u8 pad68[8];
} Spin_006A0E80;
typedef struct {
    B_006A0E80 b;
    f32 u0, u1, v0, v1;
    s32 tex;
    u32 color;
} Cell_006A0E80;
extern u8 D_L39_0047D730[];
/* This file's "" (retail's .sdata at 0x2485E0 holds "", then the "2" to "8" of the list g, every
 * 8 bytes). Declared unsized, it is what a string literal is to cc1: not small data (mips.h
 * ENCODE_SECTION_INFO flags only a VAR_DECL in .sdata/.sbss or of known size up to -G 8). Retail
 * shows exactly that: the list entry is cc1's split %hi/%lo (`lui $s0` kept across the calls,
 * `addiu $s0, %lo` at the list), and each of the five captions is one `la $a1, D_L39_002485E0`
 * (see the function's comment). The size hint (1 byte, the literal's) is for the assembler only:
 * under @ps2as, SN's Ps2EeAs expands the `la` of a symbol it knows to be small through $gp,
 * retail's `addiu $a1, $gp, 0x620`, as it does for a literal in .sdata.
 * Same construct for the same effect: D_L39_00247CA0, the "" that the twin func_L39_0068E160
 * (L39_0068DDC8.c) passes to the same spin and four cells (`extern u8 D_L39_00247CA0[];` with
 * `.extern D_L39_00247CA0, 4`: five `la $5` there too, retail `addiu $5, $gp, -0x320`).
 * No hint (or a size of 16): 185 rows. Sized `[1]` or section(".sdata"), which make cc1 take $gp
 * for every use: 326 rows. */
__asm__(".extern D_L39_002485E0, 1");
extern char D_L39_002485E0[];
extern char D_L39_002485E8[];
extern char D_L39_002485F0[];
extern char D_L39_002485F8[];
extern char D_L39_00248600[];
extern char D_L39_00248608[];
extern char D_L39_00248610[];
extern char D_L39_00248618[];
extern void *func_L39_00688388(void *);
extern void *func_L39_006CC120(void *);
extern char *func_00381FF0(s32);
extern void func_00120D28(void *, void *, s32);
extern void func_L39_0068CD28(void *, char *, f32, f32, f32, f32);
extern void func_L39_00689670(void *, void *);

static __inline__ void base_006A0E80(B_006A0E80 *b, char *text, f32 x, f32 y, f32 w, f32 h) {
    b->kind = 0;
    func_L39_0068CD28(b, text, x, y, w, h);
}
static __inline__ Select_006A0E80 *select_006A0E80(Select_006A0E80 *p, char *text, f32 y, s32 count, void *options) {
    base_006A0E80(&p->b, text, 0.10500002f, y, 0.39f, 0.05f);
    p->b.kind = 3;
    p->count = count;
    p->options = options;
    p->value = 0;
    return p;
}
static __inline__ Small_006A0E80 *small_006A0E80(Small_006A0E80 *p, char *text, f32 x, f32 y, f32 w, f32 h) {
    base_006A0E80(&p->b, text, x, y, w, h);
    p->b.kind = 1;
    return p;
}
static __inline__ Text_006A0E80 *text_006A0E80(Text_006A0E80 *p, char *label, f32 x, f32 y, f32 w, f32 h, char *value) {
    base_006A0E80(&p->b, label, x, y, w, h);
    p->b.kind = 7;
    if (value) {
        func_00120D28(p->text, value, 79);
        p->text[79] = 0;
    } else p->text[0] = 0;
    return p;
}
static __inline__ void spin_006A0E80(Spin_006A0E80 *p, char *text, char *label, f32 x, f32 y, f32 w, f32 h, s32 n, s32 sel) {
    base_006A0E80(&p->b, text, x, y, w, h);
    p->label = label;
    p->b.kind = 5;
    p->f48 = 0;
    p->f4C = 0;
    p->max = n;
    p->f58 = 0;
    p->f5C = 0;
    p->sel = sel;
    p->f64 = 0;
}
static __inline__ void cell_006A0E80(Cell_006A0E80 *p, char *text, f32 x, f32 y, f32 w, f32 h, s32 id, u32 color, f32 lo, f32 hi) {
    base_006A0E80(&p->b, text, x, y, w, h);
    p->b.kind = 12;
    p->tex = id;
    p->u0 = lo;
    p->v0 = lo;
    p->u1 = hi;
    p->v1 = hi;
    p->color = color;
}
static __inline__ void root_006A0E80(Root_006A0E80 *p) {
    base_006A0E80(&p->b, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    p->id = 46;
    p->count = 0;
    p->b.x = 0.0f;
    p->b.y = 0.0f;
    p->b.w = 1.0f;
    p->b.h = 1.0f;
}

/* Plain C; the one construct outside plain C is the `.extern` size hint above.
 * How the passes give retail's code (cc1 dumps of this C):
 * - The option lists are array initialisers with the calls inside, as in L39_006B2120.c and
 *   L39_006A4510.c: the calls make expr.c's safe_from_p fail for the array, so expand builds each
 *   list in a temporary and block-copies it (retail's ldl/ldr/sdl/sdr).
 * - The constructors are declared as they are defined (both return the object: L39_00688340.c,
 *   L39_006CC0E8.c; func_L39_006CC120 declared void puts self + 0x1644 in $v0, not retail's $v1),
 *   and the spin's kind is a plain store, as in the twin's B_init (L39_0068DDC8.c) and in
 *   L39_0068FA80.c.
 * - The widgets are locals of the inner block, after the lists (declared at the top of the
 *   function, their frame offsets change: 383 rows).
 * - The list entry one[0]: its HIGH(D_L39_002485E0) is a pseudo that crosses calls, so sched1
 *   adds no dependence on the last call for it (haifa-sched.c sched_analyze_1) and moves it to the
 *   top of the first block; local-alloc gives it $s0, and sched2 puts `lui $s0` among the
 *   prologue's saves, as retail.
 * - The five captions: cse.c replaces the cells' copies of the `text` argument by the spin's
 *   pseudo, set once from the LO_SUM; local-alloc's update_equiv_regs turns its REG_EQUAL into a
 *   REG_EQUIV; global.c's find_reg takes its local-alloc register ($s6) for a pseudo that needs it
 *   more; reload then puts the symbol in each `$a1` move (an `la`) and deletes the set.
 */
void *func_L39_006A0E80(u8 *self) {
    func_L39_00688388(self);
    *(void **)(self + 0x60) = D_L39_0047D730;
    func_L39_006CC120(self + 0x10C4);
    func_L39_006CC120(self + 0x1298);
    func_L39_006CC120(self + 0x146C);
    *(void **)(self + 0x2A4) = self + 0x1644;
    {
        char *a[11] = { func_00381FF0(0xFBF), func_00381FF0(0xBB1), func_00381FF0(0xBB2), func_00381FF0(0xDA),
                        func_00381FF0(0xBB4), func_00381FF0(0xD8), func_00381FF0(0xD4), func_00381FF0(0x18C4),
                        func_00381FF0(0x18C5), func_00381FF0(0x18C6), func_00381FF0(0x18C7) };
        char *d[4] = { func_00381FF0(0xFBF), func_00381FF0(0x1024), func_00381FF0(0x10E2), func_00381FF0(0x1026) };
        char *e[2] = { func_00381FF0(0x116C), func_00381FF0(0xF67) };
        char *one[1] = { D_L39_002485E0 };
        char *g[8] = { func_00381FF0(0xFBF), D_L39_002485E8, D_L39_002485F0, D_L39_002485F8, D_L39_00248600,
                       D_L39_00248608, D_L39_00248610, D_L39_00248618 };
        Select_006A0E80 s0;
        Select_006A0E80 s1;
        Select_006A0E80 s2;
        Text_006A0E80 t;
        Select_006A0E80 s3;
        Select_006A0E80 s4;
        Small_006A0E80 l0;
        Small_006A0E80 l1;
        Spin_006A0E80 sp;
        Cell_006A0E80 c0;
        Cell_006A0E80 c1;
        Cell_006A0E80 c2;
        Cell_006A0E80 c3;
        Root_006A0E80 root;

        select_006A0E80(&s0, func_00381FF0(0xFEA), 0.20383331f, 2, e);
        select_006A0E80(&s1, func_00381FF0(0xFBA), 0.3055f, 11, a);
        select_006A0E80(&s2, func_00381FF0(0xFBB), 0.40716666f, 4, d);
        text_006A0E80(&t, func_00381FF0(0x160B), 0.10500002f, 0.50883335f, 0.39f, 0.05f,
                      func_00381FF0(0xFBF));
        select_006A0E80(&s3, func_00381FF0(0xFB8), 0.6105f, 8, g);
        select_006A0E80(&s4, func_00381FF0(0x116C), 0.71216667f, 1, one);
        small_006A0E80(&l0, func_00381FF0(0x10E9), 0.3f, 0.82f, 0.39f, 0.05f);
        small_006A0E80(&l1, func_00381FF0(0x10EA), 0.715f, 0.19f, 1.0f, 1.0f);
        spin_006A0E80(&sp, D_L39_002485E0, func_00381FF0(0x1016), 0.716f, 0.52f, 0.36f, 0.6f, 12, -1);
        cell_006A0E80(&c0, D_L39_002485E0, 0.48f, 0.50883335f, 0.03f, 0.04f, 0xED26, 0x706EC8FF, 0.0f, 1.0f);
        cell_006A0E80(&c1, D_L39_002485E0, 0.445f, 0.50883335f, 0.03f, 0.04f, 0xED26, 0x706EC8FF, 0.0f, 1.0f);
        cell_006A0E80(&c2, D_L39_002485E0, 0.405f, 0.50883335f, 0.03f, 0.04f, 0xED26, 0x706EC8FF, 0.0f, 1.0f);
        cell_006A0E80(&c3, D_L39_002485E0, 0.37f, 0.50883335f, 0.03f, 0.04f, 0xED26, 0x706EC8FF, 0.0f, 1.0f);
        root_006A0E80(&root);
        root.count = 13;
        root.children[0] = &s0;
        root.children[1] = &s1;
        root.children[2] = &s2;
        root.children[3] = &t;
        root.children[4] = &s3;
        root.children[5] = &s4;
        root.children[6] = &l0;
        root.children[7] = &l1;
        root.children[8] = &sp;
        root.children[9] = &c0;
        root.children[10] = &c1;
        root.children[11] = &c2;
        root.children[12] = &c3;
        func_L39_00689670(self, &root);
    }
    self[0x2A8] = 0;
    *(s32 *)(self + 0x2B0) = 0;
    *(s32 *)(self + 0x2B4) = 0;
    *(s32 *)(self + 0x1640) = 0;
    return self;
}
/* localdecomp:end func_L39_006A0E80 */
