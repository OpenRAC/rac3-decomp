/* B (2026-12-02): cause found in the -da dumps; not reachable without a reused variable. After cse the
 * then-block conversion is `p = 148; p = asm(p)` (148 is cvtws_asm's inline return variable, i.e. the
 * mov.s copy), and combine folds the copy into the asm input. The output is then a fresh pseudo next to a
 * global input that local-alloc cannot tie, so it gets $f0. Retail's in-place cvt.s.w $f1,$f1 needs the
 * target to be cse's canonical register, so that cse's copy swap rewrites the asm into `G = asm(G)`. That
 * only happens when the variable lives past the cse block or is first used before it. In retail $f1 holds
 * only 1.0/(1-p) before that point and the loop divisor after it, so this means variable reuse. The
 * divisor reuse (s7) matches. `t = 1.0f - p; pos = t * 30.0f;` makes the swap happen, but t is then global
 * and 1.0 can no longer tie with it: 1.0 loses $f1 to the 0.0714 const/div qty, giving 10 rows (f1/f2
 * swapped). Reusing p as the integer part: 6 (the early p moves to $f4). */
/* s7 (2026-12-01, rejected): a form that MATCHES exists but is steering, so it is not used: `t = cvtws_asm(pos); d = t; d = cvtsw_asm(d); if (pos - d != 0.0f) { t = cvtsw_asm(t); frac = pos - t; ...}` with the same t reused later as the loop divisor (`t = D_L31_001DD1FC;` before the loop, `/ t` inside). The reuse only serves to make t outlive the then-block, so cse keeps the then-block copy as the register that the second conversion converts in place (retail cvt.s.w $f1,$f1). Without the reuse (the divisor read from the global): 2 rows. The game's double-macro spelling `pos - cvtsw_asm(cvtws_asm(pos))` in the test and in frac: 125 positional. */
/* s1 (2026-11-30): 2 diff (was 125) with the divs row func_L31_0034BCA8 2 2 2 (now in config/levels/divs_nops.txt). The two cvt.s.w no longer merge when each site converts in place in a variable that lives beyond the block: d = cvtws_asm(pos); d = cvtsw_asm(d); if (pos - d != 0.0f) { p = cvtws_asm(pos); p = cvtsw_asm(p); frac = pos - p; (cse makes d the canonical register, so overwriting d drops the first conversion from its table; with a block-local first variable the inline temporary stays canonical and the conversions merge). Left: retail converts the copy in place (cvt.s.w $f1, $f1; sub.s $f20, $f21, $f1), here the second conversion writes $f0: after cse the copy p = x is folded into the asm input, and the output takes the lowest free register. Second variable d, t, p or frac: the same 2. */
/* r2i (2026-11-30): the then-block frac in do-while(0) (cuts cse): 125; the FRAC idiom pos - cvtsw_asm(cvtws_asm(pos)) at both sites, with and without do-while(0): 125, the two cvt.s.w still merge. */
/* w4a (2026-11-30): evidence for what the two cvt.s.w need, not usable C: a file-local copy of cvtsw_asm
 * declared __volatile__ (so cse cannot merge the two) gives 15 diff / 9 aligned (with the divs row), the
 * rest being where the second conversion and mtc1 $zero, $f22 sit; retail converts a mov.s copy of t in
 * place (cvt.s.w $f1, $f1). An in-place "+f" helper merges like the plain one (125); in-place and
 * volatile: 134. Volatile asm on an ordinary instruction is not allowed (AGENTS.md), so no change here. */
/* func_L31_0034BCA8 (Claude wave 14 r64, 2026-11-28). First draft kept here. */
/* func_L31_0034BCA8, first draft (fresh entry, wave 14 r64). Plain C under the file's own line; needs the
 * divs metadata 2 2 2 (three div.s with two nops each, no row in config/levels/divs_nops.txt yet).
 * Everything matches except the integer-part test: retail truncates pos once in the FPU (cvt.w.s, then
 * mov.s to keep a copy) and converts it back twice (cvt.s.w f0 for the != 0 test, cvt.s.w f1 for frac),
 * with two sub.s. The vu0.h helper cvtsw_asm is an inline function, so both uses carry the header's
 * line and gcc merges them into one cvt.s.w/sub.s (4 words shorter, then the colour loop's .p2align 3
 * pads a nop): tried frac reassign, empty-then/else, label, do-while(0), two cvtws_asm, -= form: same
 * bytes. D_L31_001E12D0 needs section(".sdata") (as the file's siblings declare it) for retail's
 * sll-before-lui order; col.x = col.y = col.z gives retail's x, z, y store order. */
#include "common.h"

/* localdecomp:start func_L31_0034BCA8 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_0034BCA8;

typedef struct {
    void *owner;
    u8 pad4[0x4];
    s32 w8;
} Cv_0034BCA8;

typedef struct {
    u8 pad0[0x68];
    Cv_0034BCA8 *vars;
} Child_0034BCA8;

typedef struct {
    u8 pad0[0xD4];
    s32 timer;
    u8 padD8[0x158 - 0xD8];
    Child_0034BCA8 *child;
} Vars_0034BCA8;

typedef struct {
    u8 pad0[0x68];
    Vars_0034BCA8 *vars;
} Moby_0034BCA8;

typedef struct {
    vu0_q colour;
    u8 pad10[0x30];
} Row_0034BCA8;

__asm__(".extern D_L31_001DD250, 4");
__asm__(".extern D_L31_001DD1FC, 4");
extern s32 D_L31_001DD250;
extern f32 D_L31_001DD1FC;
extern void *D_L31_001E12D0[] __attribute__((section(".sdata")));
extern Row_0034BCA8 D_L31_00284130[];

void func_L31_0034BCA8(Moby_0034BCA8 *m) {
    extern s32 func_L01_003303B8(V4_0034BCA8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                                 s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                                 s32, s32);
    extern void func_L31_0034ADF0(Moby_0034BCA8 *, V4_0034BCA8 *, s32);
    extern void func_003C2F58(void *, s32, void *);
    extern void func_0038CE20(void *, void *, f32);
    Vars_0034BCA8 *v = m->vars;
    Cv_0034BCA8 *cv = v->child->vars;
    V4_0034BCA8 a;
    V4_0034BCA8 b;
    V4_0034BCA8 col;
    f32 p;
    f32 pos;
    f32 frac;
    f32 d;
    f32 t;
    s32 idx;
    s32 seg;
    s32 i;

    p = 1.0f - (f32)v->timer / (f32)D_L31_001DD250;
    idx = p / 0.0714286f;
    pos = (1.0f - p) * 30.0f;
    if ((cv != 0 && D_L31_001E12D0[idx] == 0) || (cv->owner == m && cv->w8 == 0)) {
        seg = pos;
        func_003C2F58(m, seg, &a);
        func_003C2F58(m, seg + 1, &b);
        d = cvtws_asm(pos);
        d = cvtsw_asm(d);
        if (pos - d != 0.0f) {
            p = cvtws_asm(pos);
            p = cvtsw_asm(p);
            frac = pos - p;
            func_0038CE20(&b, &b, frac);
            func_0038CE20(&a, &a, 1.0f - frac);
            vec_add_ab(&a, &a, &b);
        }
        func_L01_003303B8(&a, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 0.9f, 0.0f, 0.0f, 2.0f,
                          1, 1, 0, 0, 1, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                          0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        func_L31_0034ADF0(m, &a, idx);
    }
    for (i = 0; i < 30; i++) {
        d = i;
        if (pos < d) {
            D_L31_00284130[i].colour = *(vu0_q *)D_L31_001D66B0;
        } else {
            d = fabs_asm(d - pos) / D_L31_001DD1FC;
            if (1.0f < d) {
                d = 1.0f;
            }
            col.x = col.y = col.z = d;
            D_L31_00284130[i].colour = *(vu0_q *)&col;
        }
    }
}
/* localdecomp:end func_L31_0034BCA8 */
