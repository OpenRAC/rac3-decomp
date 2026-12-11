/* k9 a2 retake4 (2026-12-10, stopped at wind-down, no new check below 16; b7's 16 draft unchanged).
 * Untested idea for the x/y/z rows: retail gives v.x and v.z the same $f0 and puts ld z after st x in both loops
 * (ld y, ld x, st x, ld z, st y, st z). An anti-dependence through one pseudo gives exactly that without any alias
 * change: if the source moved x and z through the same f32 variable (one user pseudo, no live-range splitting in
 * 2.95), sched1 cannot issue ld z before st x reads it, and local-alloc then reuses $f0. Look for a plausible shape
 * with that property (a component temp reused, an inline copy helper) before more alias work. */
/* k9 b7 retake3 (2026-12-10): 274 -> 32 diff at level_01, 31 at the other 11 places (same 377 insns as retail).
 * What closed it: (1) the nine loop tables declared __attribute__((section(".sdata"))) as the matched sibling
 *   func_L06_00358A70 declares its tables (L06_00356C80.c): gcc emits one unsplit la per table address, so loop 1's
 *   insn count drops and every table giv is reduced (274 -> 171; all 512 on/off combinations tried, all nine on is best;
 *   D_L01_001E29C0/D_L01_002BB550 alone make no difference); (2) the 5x4 loop reads its rows through row/row2 pointers
 *   set per j (`row = &D_L01_002BB550[j * 12]`): with no j*12 + i*3 index the inner loop has no cheap i*2 giv,
 *   so pass 1 reduces all givs (loop.c needs all_reduced, line ~5036) and eliminates i with retail's
 *   `slt end` pointer test instead of the pass-2 reversal (171 -> 61); (3) the uv index as [i + i] (61 -> 48);
 *   (4) inner store order A0, A4, A8, D0, E0, E4 (all 720 orders tried: 32-35; loop 1's 720 orders: none better).
 * Pass research for the 32 (b7): (a) x/y/z: sched1 (t=25 ready list 1034 1028 1010 1004 685 657 644 670) issues the
 *   v.z load first because the A8 pointer carries the eliminated biv's exit compare (z store -> A8 += 12 -> slt -> branch is
 *   the longest chain), then x, y; retail's z reuses x's $f0, so in retail the z load came after the x store (a dependence
 *   or a lower z priority); local/locals/pointer spellings of the x/y/z reads and stores (11 variants) give 31-374.
 *   (b) j-loop top: `li 48` is local here and local-alloc ties it to the mult's output ($v0, it dies there); retail has it in
 *   $a0, as a reload of a constant loop.c hoisted would be (insn 489 "not desirable": life 1, savings 1 vs 135 insns);
 *   5 spellings of the row offset (12 * j, j * 4 * 3, byte offset, o local, row2 = row + 2): 32-181.
 *   (c) the 0x2BB550/558 table .sdata and [i * 2] vs [i + i]: any two of the four i-loops in [i + i] give 32, fewer 45
 *   (a count effect, like gcse table size); the 232 .sdata on/off sets with <= 3 off: all-on best.
 * Left (32): loop 1 loads v.z into $f2 before the v.x store (retail: $f0 after it); the inner loop's x/y loads in
 *   $f1/$f2 (retail $f0/$f1, y first); the inner preheader's temporaries (0x30 in $v0, retail $a0; row/row2/E4/end in
 *   a3/v1/a1/a0, retail v1/a0/a3/a1) and E4 vs D0 for the spilled pointer (retail spills E4 at 0x74, here D0).
 *   Row pointer order/scope/form (8 variants) no change. Divs row 'func_L01_003CE8A8 2' still needed (check.py injects it).
 * Later (b7): row/row2 assigned at the top of the inner i-loop body (invariant, as if the source wrote the row there):
 *   32 -> 16 at all 12 places; fixes the preheader temporaries and the E4/D0 spill. Swapped order 16, one in/one out 29,
 *   row2 = row + 2 152; the 36 x 36 loop-1/inner x/y/z store orders: none below 16. Left: loop 1's v.z load order, one
 *   lui order row, the inner x/y/z load registers (sched1 priority, see (a)).
 * Alias finding (b7, -dS dump of the 16 draft): it is not sched1 priority. In both loops the x/y/z loads become ready
 *   together after the vadd's sqc2 and the stores only 2 cycles later, so no priority can put the x store before the z
 *   load; retail (ld y, ld x, st x, ld z, st y, st z) needs a true dependence st x -> ld z, i.e. the x store's address
 *   has base term 0 in alias.c (record_set: a pseudo set twice from unrelated values, or set from MEM/MULT/reg+reg)
 *   and the source order is y, x, z. Checked: a user biv `p = D_L01_001E22A0; ... *p = v.x; ... p += 3;` re-set
 *   before both loops (so p has two sets -> base 0) gives exactly retail's ld y, ld x, st x, ld z order, but p then
 *   also orders the E0/E4 copies (base-0 store conflicts with every store/load; retail does the copies before the v
 *   loads, so put them before the x/y/z stores) and p is a long-lived user pseudo that global-alloc spills (0x28):
 *   142-147. `p = D_A0` twice with p[i * 3] is undone by cse (16/21); p = &A0[i * 3] per iteration is a replaceable
 *   giv (16/21); const DF230/DF234/DF210/DF214/2BB550/558 (unchanging loads skip the conflict): 36 on the 16 base,
 *   147 with p. Next: find a shape where only the A0 giv's init pseudo has base 0 but stays a short giv (gcse PRE's
 *   reaching_reg for the D_L01_001E22A0 address, set at several places, is the candidate: A0 is the only table that
 *   is also passed to func_003D3A24 in every pass). */
/* k9/c2 foundation (2026-12-10): no change, 274 at all 12 places. Counterparts: matched L06 member func_L06_00358A70 (xgame 0.84; k9/b3 already compared it), then
 * func_L01_003C8400 0.44; no rac2/rac4 near twin above 0.30. ~34 more plain-C variants through ck1 (level 01), none below 274: loop 1 counted down (295), u32 i (308),
 * 3 * i / 2 * i spellings (274), the six store groups of loop 1 in all 24 orders (best 274; uv copies first = 296-301), positions as a V3 struct array (299), uv
 * as a struct array (302), operand order of the f20/f21 multiplies (274).
 * New diagnosis from GCC's loop.c (ee gcc source in ~/RACSwarm/plans/archive/sister-checkouts-20261108/rac1-decomp/build-sn/ee29linux/work/source/ee/gcc/loop.c):
 * strength_reduce skips a giv when `v->lifetime * threshold * benefit < insn_count && !bl->reversed` (line ~4657), and bl->reversed is still 0 at that point
 * (it is only set by check_dbra_loop afterwards), so reversal cannot rescue it. DEST_ADDR givs have lifetime 1, so each address giv's survival depends only on
 * benefit (the address cost of its expression) times the threshold against the loop's insn_count (54 here). Retail reduced all 10 tables of loop 1 (givs for
 * DF210, DF214, DF230, DF234, E0, E4, 22A0, 22A4, 22A8, 22D0; two spilled at 0x78/0x7C), ours only 7-8; which ones fail changes with the statement order
 * (with the uv copies first, E0/E4/DF234 are reduced and 22A4/22A8 are not), so the loop's insn_count (statements and spills at that stage) sits right at the
 * edge. Retail's loop 1 therefore has fewer insns or larger benefits than ours: look for an expression shape that removes insns from loop 1 (e.g. the colour
 * store -1 hoisted, f20/f21 products, the second vec_add) rather than reordering. Route for the Opus agent: dump -da loop dumps (ck1 with MAC_MAX=0 and
 * -dL if check.py passes it through) and compare `giv of insn ... not worth while, A vs 54` lines per variant; goal: all ten givs reduced and bl->reversed set.
 * Needs the divs row 'func_L01_003CE8A8 2' (not in master's divs_nops.txt; check.py injects it for this function). Flag line: the file's own. */
/* k9/b3 (2026-12-10): still 274. Its matched family member func_L06_00358A70 (src/levels/shared/L06_00356C80.c, xgame
 * 0.84) is not a template for the loop decisions: L06's tables are .sdata (gp-relative), so its loop 1 has 2 movables and
 * 62/45 insns (pass 1/rerun). Retail here keeps 0x22A0/0x22A4/0x22A8 in $s3/$s4/$s5 (separate hoisted pointers), so the
 * per-field symbols below are right; L06's struct spelling (V3[i].x/.y/.z, T3[j][n].a/.b/.c, vec_add_ba) gives 277. */
/* w13i (2026-12-03): 309 -> 274 (all 12 places; divs row 'func_L01_003CE8A8 2' still needed). Changes: no w/w2 temps;
 * the position add is vec_add_ab(&v, &v, &self->pos) and the first add vec_add_ab(&v, &t, &v): retail's 0x30/0x50
 * stack vectors are reload spill slots of the add's pos operand (a TI "j" pseudo that sched1 hoists into the vadd
 * stall; with vf1/vf2 both busy it gets no register), not locals. That needs the E0/E4 uv copies AFTER the add (else
 * the store through D_E0 blocks the hoist) and positions + D0 before the uv copies in loop 1 (statement-order search).
 * Frame is now 0xE0 (retail 0xF0); self/vars 0x20/0x24, q1 0x30, X(&t copy) 0x40, q2 0x50, rot0/1/2 0x64-0x6C as retail.
 * Left: loop.c pass 2 hoists only 5 of the 8 life-1 symbol addresses in loop 1 (54 insns; threshold drops 3 per move),
 * so A4/A8 (and in loop 2: 2BB558, E4, DF234, A4, A8) stay as lui+addu in the loop, i is not reversed in loop 1 nor
 * eliminated in loop 2 (retail: bgez counter / A8-pointer exit test), and the E4/DF234/end pointer spills
 * (0x74-0x80) are missing; &t/j slots swapped (0x70/0x60). Explicit pointer bivs for loop 1 give the reversal but put
 * the pointer spills at low slots (user-var regnos), retail's are loop.c givs: 271-298. Local pointer copies of every
 * table: all reduced but loop 2 reversed instead of eliminated: 294. */
/* w5c (2026-11-30): w/w2 as vu0_q (TImode, slots at first use): same 309 and frame. Index bivs k += 2 / m += 3 in the first loop: the counter is then reversed (bgez) and every table pointer reduced except D_L01_001E22A4/22A8 (m*4 still computed): 311; the positions as D_L01_001E22A0[m + 1]/[m + 2]: one shared pointer, 311. */
/* func_L01_003CE8A8 (Claude wave 14 r54, 2026-11-28). First draft kept here. */
/* PAL near miss (r54, wave 14): first draft of a fresh entry (the native port's functional C as a guide), 309 diff under
 * the file's line with the divs row 'func_L01_003CE8A8 2' injected (retail pads its div.s with two nops; not in
 * config/levels/divs_nops.txt). The render callback of func_L01_003CE3D0 (func_L01_00404A10): flicker colours, phase
 * wrap, distance fade, then the quad strips through func_003D3A24 (2 passes for the base quad, 2 per row of the
 * D_L01_002BB550 table), with the vu0.h vec_add_ba/vec_copy/vec_add_ab sequences retail has. Still differs: retail's frame
 * is 0xF0 (ours 0xC0): its spills of self/vars sit at 0x20/0x24 between the vectors (v 0x0, t 0x10, w 0x30, w2 0x50
 * in retail), which shifts every stack offset; and retail strength-reduces every table address of the first loop into its
 * own pointer (s1/s2/s7/fp, 0x78/0x7C spills, s3-s5 for the three position arrays) with the counter reversed
 * (bgez), where ours shares i*8 and recomputes i*12 (loop.c: 'giv not worth while'); the j loop uses a pointer
 * compare. Explicit pointer increments for the first loop give the same count. */
#include "common.h"

/* localdecomp:start func_L01_003CE8A8 */
typedef struct {
    u8 pad0[0x10];
    f32 phase;      /* 0x10 */
    u8 pad14[0xC];
    f32 f20;        /* 0x20 */
    f32 f24;        /* 0x24 */
    s32 color0;     /* 0x28 */
    s32 color1;     /* 0x2C */
} V_003CE8A8;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;     /* 0x10 */
    u8 pad20[0x48];
    V_003CE8A8 *vars; /* 0x68 */
    u8 pad6C[0x54];
    vu0_v4 rot[3];  /* 0xC0 */
} M_003CE8A8;

extern V4_3C41F0 D_L01_001E29C0 __attribute__((section(".sdata")));
extern s32 D_L01_001DBCA0;
extern s32 D_L01_001DF250;
__asm__(".extern D_L01_001DF250, 4");
extern s32 D_L01_001DF254;
__asm__(".extern D_L01_001DF254, 4");
extern f32 D_L01_001DF20C;
__asm__(".extern D_L01_001DF20C, 4");
extern f32 D_L01_001DF1FC;
__asm__(".extern D_L01_001DF1FC, 4");
extern f32 D_L01_001DF200;
__asm__(".extern D_L01_001DF200, 4");
extern f32 D_L01_001DF210[2];
__asm__(".extern D_L01_001DF210, 8");
extern f32 D_L01_001DF214[] __attribute__((section(".sdata")));
extern f32 D_L01_001DF230[2];
__asm__(".extern D_L01_001DF230, 8");
extern f32 D_L01_001DF234[] __attribute__((section(".sdata")));
extern f32 D_L01_001E22A0[] __attribute__((section(".sdata")));
extern f32 D_L01_001E22A4[] __attribute__((section(".sdata")));
extern f32 D_L01_001E22A8[] __attribute__((section(".sdata")));
extern s32 D_L01_001E22D0[] __attribute__((section(".sdata")));
extern f32 D_L01_001E22E0[] __attribute__((section(".sdata")));
extern f32 D_L01_001E22E4[] __attribute__((section(".sdata")));
extern f32 D_L01_002BB550[] __attribute__((section(".sdata")));
extern f32 D_L01_002BB558[] __attribute__((section(".sdata")));

void func_L01_003CE8A8(M_003CE8A8 *self) {
    extern void func_003A9440(s32, unsigned long);
    extern void func_0038C750(void);
    extern f32 func_0038CF00(void *, void *);
    extern void func_003D3A24(s32, void *, void *, void *, s32);
    extern unsigned long func_00389598(s32);
    vu0_v4 v;
    vu0_v4 t;
    V_003CE8A8 *vars;
    s32 a;
    s32 b;
    s32 i;
    s32 j;
    f32 *row;
    f32 *row2;
    f32 s;
    f32 dist;
    f32 scale;
    f32 f20;
    f32 f21;

    vars = self->vars;
    a = D_L01_001DF250;
    b = D_L01_001DF254;
    vars->color0 = a;
    vars->color1 = b;
    if ((u32)(a & 0xFF000000) > 0x80000000 || (u32)(b & 0xFF000000) > 0x80000000) {
        D_L01_001DBCA0 |= 1;
    }
    s = vars->phase + D_L01_001DF20C;
    vars->phase = s - (f32)(s32)s;
    func_003A9440(8, 0);
    func_003A9440(0x14, 0xFF9000000260);
    func_003A9440(0x47, 0x513F1);
    func_0038C750();
    dist = func_0038CF00(&self->pos, &D_L01_001E29C0);
    if (dist < D_L01_001DF1FC) {
        scale = D_L01_001DF200 + dist / D_L01_001DF1FC * (1.0f - D_L01_001DF200);
    } else {
        scale = 1.0f;
    }
    f20 = vars->f24 * scale;
    f21 = f20 * vars->f20;
    for (i = 0; i < 4; i++) {
        func_0038CE20(&v, &self->rot[0], D_L01_001DF210[i + i] * f21);
        func_0038CE20(&t, &self->rot[1], D_L01_001DF214[i + i] * f20);
        vec_add_ab(&v, &t, &v);
        vec_add_ab(&v, &v, &self->pos);
        D_L01_001E22A0[i * 3] = v.x;
        D_L01_001E22A4[i * 3] = v.y;
        D_L01_001E22A8[i * 3] = v.z;
        D_L01_001E22D0[i] = -1;
        D_L01_001E22E0[i + i] = D_L01_001DF230[i + i];
        D_L01_001E22E4[i + i] = D_L01_001DF234[i + i];
    }
    func_003A9440(6, func_00389598(0x3A));
    func_003A9440(0x42, 0x800000006A);
    func_003D3A24(4, D_L01_001E22A0, D_L01_001E22D0, D_L01_001E22E0, 1);
    for (i = 0; i < 4; i++) {
        D_L01_001E22D0[i] = vars->color0;
        D_L01_001E22E4[i + i] += vars->phase;
    }
    func_003A9440(0x42, 0x8000000058);
    func_003D3A24(4, D_L01_001E22A0, D_L01_001E22D0, D_L01_001E22E0, 1);
    for (j = 0; j < 5; j++) {
        for (i = 0; i < 4; i++) {
            row = &D_L01_002BB550[j * 12];
            row2 = &D_L01_002BB558[j * 12];
            func_0038CE20(&v, &self->rot[0], row[i * 3] * f21);
            func_0038CE20(&t, &self->rot[1], row[i * 3 + 1] * f20);
            vec_add_ab(&v, &t, &v);
            func_0038CE20(&t, &self->rot[2], row2[i * 3] * f20);
            vec_add_ab(&v, &t, &v);
            vec_add_ab(&v, &v, &self->pos);
            D_L01_001E22A0[i * 3] = v.x;
            D_L01_001E22A4[i * 3] = v.y;
            D_L01_001E22A8[i * 3] = v.z;
            D_L01_001E22D0[i] = -1;
            D_L01_001E22E0[i + i] = D_L01_001DF230[i + i];
            D_L01_001E22E4[i + i] = D_L01_001DF234[i + i];
        }
        func_003A9440(0x42, 0x800000006A);
        func_003D3A24(4, D_L01_001E22A0, D_L01_001E22D0, D_L01_001E22E0, 1);
        for (i = 0; i < 4; i++) {
            D_L01_001E22D0[i] = vars->color1;
            D_L01_001E22E4[i + i] += vars->phase;
        }
        func_003A9440(0x42, 0x8000000058);
        func_003D3A24(4, D_L01_001E22A0, D_L01_001E22D0, D_L01_001E22E0, 1);
    }
    func_003A9440(0x47, 0x5360B);
}
/* localdecomp:end func_L01_003CE8A8 */
