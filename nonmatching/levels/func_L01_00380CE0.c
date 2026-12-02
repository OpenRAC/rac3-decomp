/* w2 (2026-12-02): 5 diff. Live lengths of the f13/f14/f15 parameter pseudos (-dl dump): forms that reach the right priority bucket change the code (ternary inverse on l0 266, on len 73, `last = n - 1` 150, `i <= n - 2` 324/139, `i + 1 < n` 166); these keep 5 to 13: separate inverse vars, single-line if, u32 c1/c2, operand order, s1/s2 store order, pts forms, `w = width`, `la > lb`. Walked pointers 94 to 249. */
/* s1 (2026-11-30, nobetter): height/width lives stay 284/283 (need 283/282 or 285/284 for the 30000/len tie). Coalescable float copies of l0/l1/len (cse removes them), pts[i] in place of p, i + 2 == n, uv constants, col/a store order: 5-15, lives unchanged; s2.d or s2.c as its own constant gives 283/282 but 109-111 diff (the constant is rebuilt). */
/* r2b (2026-11-30): -dl dump: height (reg 122) 284 insns, width (123) 283, refs 3 each; a match needs both in the same 30000/len bucket, i.e. width live 281, 282 or 284. Tried: one l0 for l0/l1 (5, same lengths), the first loop as a while (5), split col stores (5), s2.d/s2.c/s2.a as constants (86-349), s2.a = s1.a = 0 (lengths 283/282 but 86 diff: the zero store moves). */
/* w6a (2026-11-30): 5 diff (was 360): ported from its matched level 39 twin func_L39_00527460
 * (src/levels/shared/L39_00524E00.c) with the level 1 globals for its constants (318), the .extern hints for
 * D_L01_001DDC54/44 repeated in the block (74), D_L01_001DDC44 * l order (72), and the divs row corrected to
 * 'func_L01_00380CE0 2 2 2 2 0' (Ps2EeAs adds the hazard nop after the mtc1 before the last div.s itself) (5).
 * Left: only $f22/$f23 swapped for the two float parameters (height, width). Cause (-dlg): global.c's priority
 * 3 * 10000 / live_length is 105 for height (284 insns) and 106 for width (283), so width is allocated first; the
 * twin has 282/281 (both 106, a tie, so the lower regno, height, goes first). Any +-1 insn in the span that leaves the
 * code alone would match; tried without luck: chained vs separate col stores, p = pts + i, a zero local, branch
 * polarity of the length tests, qcopy_00380880, a last local (247), a center pointer (331), a late height copy. */
/* func_L01_00380CE0 (Claude wave 14 r55, 2026-11-28). Replaces the earlier draft of this function (Codex wave 8 near miss). */
/* func_L01_00380CE0 rewritten from the retail assembly (worker r55, wave 14). The earlier Codex wave 8
 * draft no longer compiled in its file (its definition conflicted with the file's prototype
 * (vu0_v4 *, s32, s32, s32, s32, f32, f32, f32) from func_L01_00380880's block) and used multi-instruction
 * asm blocks with hard-coded vf1/vf2 and memory copies standing in for retail's spill slots. This one uses
 * the include/vu0.h helpers (retail interleaves single lqc2/sqc2/vadd/vsub with the scalar code), the
 * file's prototype and globals, block-scoped length variables (retail keeps them in f0/f1, with 1.0f in
 * f20 and the uv zero in f21), and the uv zero re-read after the first helper's store (retail's lwc1 f21,
 * 0xE0). Retail has 2 2 2 2 1 nops before its five div.s: NEEDS divs row 'func_L01_00380CE0 2 2 2 2 1'.
 * Still differs: register allocation and spills. Retail's frame is 0x2A0 (count and count - 1 spilled at
 * 0x1C0 / 0x210, vf spills at 0x1D0-0x200 and 0x220); this C's is 0x260 and keeps the %hi of D_L01_001E29C0
 * in one callee-saved register for the whole function, where retail rebuilds it before the second
 * func_00389598 call (s0), in every iteration of the first loop (v0) and once before the second (s2). */
#include "common.h"

/* localdecomp:start func_L01_00380CE0 */
#include "vu0.h"
typedef struct {
    vu0_v4 pos[4];
    u32 col[4];
    f32 uv[4][2];
    long a;
    long tex;
    long c;
    long d;
} S_00380CE0;
__asm__(".extern D_L01_001DDC6C, 4");
__asm__(".extern D_L01_001DDC70, 4");
__asm__(".extern D_L01_001DDC50, 4");
__asm__(".extern D_L01_001DDC54, 4");
__asm__(".extern D_L01_001DDC44, 4");
extern s32 D_L01_001DDC6C;
extern s32 D_L01_001DDC70;
extern u32 D_L01_001DDC50;
extern vu0_v4 D_L01_001E29C0_00380CE0;

void func_L01_00380CE0(vu0_v4 *pts, s32 a1, s32 a2, s32 n, s32 color, f32 unused, f32 height, f32 width) {
    extern long func_00389598(s32);
    extern void func_0038CE90(void *, void *, void *);
    extern f32 func_0038CEA8(void *);
    extern void func_0038CE20(Q_0037F860 *, Q_0037F860 *, f32);
    extern void func_003D2DA0(void *, s32, s32);
    extern void func_003A9440(s32 reg, long value);
    S_00380CE0 s1;
    S_00380CE0 s2;
    vu0_v4 nrm;
    vu0_v4 h;
    vu0_v4 d0;
    vu0_v4 d1;
    vu0_v4 e;
    vu0_v4 f;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 d2;
    vu0_v4 g;
    vu0_v4 *p;
    s32 c1;
    s32 c2;
    s32 i;
    f32 len;
    f32 l0;
    f32 l1;
    f32 la;
    f32 lb;

    s1.tex = func_00389598(D_L01_001DDC6C);
    c1 = D_L01_001DDC50 | (a1 << 24);
    s1.d = 0x8000000048L;
    s1.c = 0xFF9000000260L;
    s1.a = 0;
    s1.col[0] = s1.col[1] = s1.col[2] = s1.col[3] = c1;
    s2.tex = func_00389598(D_L01_001DDC70);
    s2.d = s1.d;
    s2.c = s1.c;
    s2.a = s1.a;
    c2 = color | (a2 << 24);
    s2.col[0] = s2.col[1] = s2.col[2] = s2.col[3] = c2;
    s2.uv[0][0] = 0.0f;
    s2.uv[0][1] = 0.0f;
    s2.uv[1][0] = 0.0f;
    s2.uv[1][1] = 1.0f;
    s2.uv[2][0] = 1.0f;
    s2.uv[2][1] = 0.0f;
    s2.uv[3][0] = 1.0f;
    s2.uv[3][1] = 1.0f;
    s1.uv[0][0] = D_L01_001DDC54 + s2.uv[0][0];
    s1.uv[0][1] = s2.uv[0][1];
    s1.uv[1][0] = D_L01_001DDC54 + s2.uv[1][0];
    s1.uv[1][1] = s2.uv[1][1];
    s1.uv[2][0] = D_L01_001DDC54 + s2.uv[2][0];
    s1.uv[2][1] = s2.uv[2][1];
    s1.uv[3][0] = D_L01_001DDC54 + s2.uv[3][0];
    s1.uv[3][1] = s2.uv[3][1];

    vec_sub_ab(&d0, &pts[0], &D_L01_001E29C0_00380CE0);
    vec_sub_ab(&d1, &pts[1], &pts[0]);
    func_0038CE90(&nrm, &d1, &d0);
    l0 = func_0038CEA8(&nrm);
    if (l0 != 0.0f) {
        l0 = 1.0f / l0;
    }
    func_0038CE20((Q_0037F860 *)&nrm, (Q_0037F860 *)&nrm, D_L01_001DDC44 * l0);
    vec_add_ba(&s1.pos[0], &pts[0], &nrm);
    vec_sub_ab(&s1.pos[1], &pts[0], &nrm);

    for (i = 1; i < n - 1; i++) {
        p = &pts[i];
        vec_sub_ab(&d0, p, &D_L01_001E29C0_00380CE0);
        vec_sub_ab(&d1, p + 1, p);
        func_0038CE90(&nrm, &d1, &d0);
        l1 = func_0038CEA8(&nrm);
        if (l1 != 0.0f) {
            l1 = 1.0f / l1;
        }
        func_0038CE20((Q_0037F860 *)&nrm, (Q_0037F860 *)&nrm, D_L01_001DDC44 * l1);
        vec_add_ba(&s1.pos[2], p, &nrm);
        vec_sub_ab(&s1.pos[3], p, &nrm);
        if (i == 1) {
            s1.col[0] = s1.col[1] = D_L01_001DDC50;
        } else if (i == n - 2) {
            s1.col[2] = s1.col[3] = D_L01_001DDC50;
        } else if (i == 2) {
            s1.col[0] = s1.col[1] = c1;
        }
        func_003D2DA0(&s1, 0, 0);
        s1.pos[0] = s1.pos[2];
        s1.pos[1] = s1.pos[3];
    }

    for (i = 0; i < n - 1; i++) {
        p = &pts[i];
        vec_sub_ab(&a, p, &D_L01_001E29C0_00380CE0);
        vec_sub_ab(&b, p + 1, &D_L01_001E29C0_00380CE0);
        la = func_0038CEA8(&a);
        lb = func_0038CEA8(&b);
        if (lb < la) {
            if (lb == 0.0f) {
                b = a;
            } else {
                func_0038CE20((Q_0037F860 *)&b, (Q_0037F860 *)&b, la / lb);
            }
        } else {
            if (la == 0.0f) {
                a = b;
            } else {
                func_0038CE20((Q_0037F860 *)&a, (Q_0037F860 *)&a, lb / la);
            }
        }
        vec_add_ba(&e, &D_L01_001E29C0_00380CE0, &a);
        vec_add_ab(&f, &D_L01_001E29C0_00380CE0, &b);
        vec_sub_ba(&d1, &f, &e);
        func_0038CE20((Q_0037F860 *)&g, (Q_0037F860 *)&d1, width);
        vec_sub_ab(&e, &e, &g);
        vec_add_ab(&f, &f, &g);
        vec_sub_ba(&d2, &D_L01_001E29C0_00380CE0, &e);
        func_0038CE90(&nrm, &d2, &d1);
        len = func_0038CEA8(&nrm);
        if (len != 0.0f) {
            len = 1.0f / len;
        }
        func_0038CE20((Q_0037F860 *)&h, (Q_0037F860 *)&nrm, height * len);
        vec_add_ba(&s2.pos[0], &e, &h);
        vec_sub_ab(&s2.pos[1], &e, &h);
        vec_add_ba(&s2.pos[2], &f, &h);
        vec_sub_ab(&s2.pos[3], &f, &h);
        if (i == 0) {
            s2.col[0] = s2.col[1] = color;
        } else if (i == n - 2) {
            s2.col[2] = s2.col[3] = color;
        } else if (i == 1) {
            s2.col[0] = s2.col[1] = c2;
        }
        func_003D2DA0(&s2, 0, 0);
    }
    func_003A9440(0x47, 0x5360B);
}
/* localdecomp:end func_L01_00380CE0 */
