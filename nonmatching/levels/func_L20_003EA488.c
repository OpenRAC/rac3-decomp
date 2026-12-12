/* k11 (2026-12-11, Opus 5.5): MATCH at level 20 with the file's line, and the file's other functions still match
 * with it in place. It names three constant call arguments (`s32 mode = 1; s32 nfix = 3; s32 alpha = 0x80;`):
 * gcse's cprop folds them, but they bring the insn count to 312, so the expression table has 157 buckets and PRE
 * orders sp+0x40/sp+0x50 as retail (155 buckets swap $s6/$s7). The same construct for the same effect is in
 * matched func_L20_003E90C0. The honesty review removed two undeclared constructs a first version had
 * (`(s32)matrix` casts, a temporary reused for the next phase: rac2's ternary gives the same bytes); this file is
 * that cleaned version. Not moved to src/ yet: it needs an independent review. */
/* a4 (k9 retake4 past the limit, 2026-12-10, still 14): reload/global research on issue (2), from the
 * gcc 2.95.3 sources (reload1.c order_regs_for_reload/find_reload_regs/choose_reload_regs, global.c).
 * - The `li $t2,0x90` is an input reload of the hoisted 0x90 pseudo (483, REG_EQUIV const, unallocated).
 *   2.95.3 picks it per insn: find_reload_regs takes the first reg in REG_ALLOC_ORDER (numeric on MIPS)
 *   with no allocated pseudo live before/after the insn and no live hard reg, and choose_reload_regs may
 *   only use that chain's used_spill_regs (reload_reg_unavailable), so no round-robin is involved here.
 *   Retail's $t2 therefore needs $a0..$t1 all occupied at the mult in sched1 order. Retail's $a0 (uv1)
 *   and $a1 (col) are computed from that mult's $v1, so with the draft's RTL (one mult feeding all three
 *   givs) no sched1 order can give $t2: at most DF260/DF264/count/i+1 can be live there. Retail's RTL
 *   before reload must differ (e.g. more than one i*0x90 product/reload, or col/uv1 not fed by this mult).
 * - loop.c (-dL): the k-loop givs are reduced in combine order uv1 (481), DF264 (487), uv0 (495),
 *   DF260 (501), col (514); strength_reduce emits one `li 0x90; mult` per i-dependent giv, the rerun
 *   hoists the three li as one movable (483, savings 3) and cse2 merges the mults into one (1090).
 * - global.c: all givs have refs 11, so priority is live length: later sched1 birth = allocated first.
 *   Retail's uv1 $a0 < col $a1 < DF260 $a2 < DF264 $a3 < count $t0 needs births DF264, DF260, col, uv1
 *   in that order (ours: DF264, col, uv1, uv0, DF260, so DF260 is allocated first and takes $a0).
 *   uv0 keeps $v1 through its hard-reg preference (it is set where the product in $v1 dies).
 * - A do-while(0) right before the k-loop (40) gives col $a0, uv1 $v1, uv0 $v0, DF260 $a1, DF264 $a2,
 *   count $a3 and the reload in $v1: retail is that order with uv1 moved in front because $v0/$v1 are
 *   busy (TI copy, product).
 * - Swept, no `li $t2`: k as while / do-while / function-scope / u32 (85) / `u32 c` local / cast (14),
 *   count-down k (99), Q pointer p->col (349), flat uv[0][k*2] (354), k step 2 (331), uv store first (20).
 */
/* b6 (k9 retake4, 2026-12-10, nobetter, 14): measured (sched_explain -dG): the count-up first 24-loop
 * (`for (count = 0; count < 24; count++)`, 20) has a 155-bucket expression table; every count-up shape tried
 * (!= 24, <= 23, 1..24, do/while ++count < 24, while + count++) is also 155, and the count-down forms
 * (count = 24 ... --count, for count > 0) are 153 but keep the wrong order (15). Diagnostic probe (NOT
 * committable): count-up plus loop-carried dead pairs in the first i loop (157 buckets) gives 12 for every
 * size tried, so issue (1) is solved by count-up plus +4 or more pre-gcse insns (or -1), leaving only issue (2).
 * No natural +4/-1 found yet: the phase update as a ternary or `phase +=` (20/59), fade clamp as a ternary,
 * without else, or reordered (56/324/330), loop 2 without fi or loop 1 with fi (20), k -> j (27), split phase
 * read (23), 0.75f * phase (20); second-loop shapes with the count-up first loop: 20-45. Next: a spelling with a
 * cross-block recomputation that PRE deletes (as matched func_L01_00306A98 with pool->dst[j] arms). */
/* r2g (2026-11-30, no closer): the first 24-count loop with i reused as its counter (do/while --i >= 0, or for (i = 23; i >= 0; i--): 14, same rows), count = 24 with --count > 0 or != 0 (15), for (j = 0; j < 24; j++) (307). The hoisted &matrix still lands after the count init. */
/* PAL near miss: 14 aligned rows with the owning file's flags (was 20; 27 before a separate counter
 * for the second UV/colour loop).
 * Round 30 (W16): the phase temporary is now the block-scoped offset variable of each i-loop body
 * (`off`: offset, then next phase), which drops the $f3 copy preference that global.c's
 * expand_preferences merged into a separate `next` (next <- phase <- the vars+0x20 load in $f3):
 * add.s $f1 / mov.s $f23, $f1 as retail (6 rows). Without that preference a separate next gets $f0.
 * Remaining: (1) after the first i-loop retail sets $s0 = &matrix before $s1 = 23 (ours 23 first;
 * a count-up for loop gives the order but swaps $s6/$s7, 19); (2) second UV loop: li 0x90 is a reload
 * of the hoisted, unallocated constant (pseudo with REG_EQUIV, crosses calls): reload1.c picks spill
 * registers round-robin, so $a0 vs retail's $t2 depends on how many reloads come before it; the col /
 * uv1 / DF260 givs get $a2/$a1/$a0 against retail's $a1/$a0/$a2 (global.c priority = init order in
 * the preheader after sched1; the six statement orders of the k-loop body and j/k/count counters
 * give the same registers).
 * The owning source remains assembly.
 * w3a (2026-11-30): still 14 aligned. A static inline fill helper (col/uv loop) for both i-loops or only the second (162 / 104 aligned), a `u32 *cp = q[i].col` pointer in the second loop (88), the second loop storing `color` set to 0x7F7F7F7F per iteration or before the loop (36 / 40), and an unsigned constant (14, same bytes).
 * 2026-12-08 (still 14): causes located, no spelling yet.
 * (1) A count-up `for (count = 0; count < 24; count++)` for the first 24-loop gives retail's
 *     `addiu $s0,$sp,0x1b0` / `li $s1,0x17` order (loop.c emits the reversed init after the hoisted
 *     &matrix), but it is one insn more before gcse (308 instead of 307): the expression hash table
 *     grows from 153 to 155 buckets, PRE creates its pseudos in bucket order and sp+0x40 then comes
 *     after sp+0x50, which swaps $s6/$s7 (20). Any table size but 155 keeps the order, so the for
 *     form needs <= 307 or >= 312 insns before gcse.
 * (2) Second uv loop: retail's registers ($a1 col, $a0 uv1, $a2/$a3 table pointers, `li $t2,0x90`)
 *     are what sched1 gives when the loop set-up (multiply, table pointers, counter, three sums) is
 *     scheduled as a block of its own after the four vertex copies, as happens in the first i-loop
 *     where a call precedes it; sched2 then sees one block. $t2 is the reload round-robin's choice
 *     when $v0 is free at the multiply. The source of that sched1-only boundary is not known.
 */
#include "common.h"
#include "vu0.h"
/* localdecomp:start func_L20_003EA488 */
/* Builds three quads around the object (q[], GS packets on the stack) and draws them 24 times, turning the
 * matrix a step each time (func_0038D5F0, func_003D2DA0): first with a colour faded by func_0038DBD8, then,
 * after func_003D93B0 on each quad, with a fixed 0x7F7F7F7F colour.
 *
 * The second pass counts with its own n. With i reused, gcse's PRE makes one register for the i + 1 of both
 * passes; with n, the second one (retail's `addiu $t1,$s1,1`) is a register of its own. sched1 then issues
 * it first after the b.y call, in place of the 0.75f load, so that load and the first vertex copy's lq come
 * one cycle later and the 0x90 multiply goes before the lq into $v0. Reload's round robin then gives retail's
 * `li $t2,0x90`, and the uv loop's table pointers are set before its col and uv1 sums, which global.c turns
 * into retail's $a0..$a3 (with i: 12 rows, the 0x90 in $a0 and those registers shifted).
 *
 * The rotation loops count up: loop.c reverses them and emits the reversed counter init after the hoisted
 * &matrix, so the first loop sets $s0 = &matrix before $s1 = 0x17 as retail does (counting down with a
 * do-while gives the other order). mode (func_003D2DA0's draw mode), blend and fix (func_003D93B0's blend
 * index and FIX) hold constant call arguments, as lo, seg, split ... in func_L20_003E90C0: gcse's constant
 * propagation folds each into its argument register, so the code is the same as with literals, but each
 * is an insn when gcse sizes its expression hash table (insns / 2, made odd). The count-up loops alone
 * give 309 insns before gcse (155 buckets), and PRE then creates the reaching registers of sp+0x40 and
 * sp+0x50 in the other order ($s6/$s7 swapped); with the three constants it is 312 (157 buckets). */
typedef struct {
    vu0_v4 v[4];
    u32 col[4];
    f32 uv[4][2];
    unsigned long u70;
    unsigned long u78;
    unsigned long u80;
    unsigned long gif;
} Q_003EA488;
/* The size hints make the assembler address these from $gp, as retail does (without any one of them, 20 to
 * 97 rows of lui pairs); the file's other functions declare their D_L20_001DF2xx externs the same way.
 * D_L20_001DF264 is in .sdata, as D_L20_001E2640 in L20_003D65D0.c: cc1 then takes its address from $gp in
 * one insn (without it, 306 rows). The uv table is declared as its two columns, D_L20_001DF260 and
 * D_L20_001DF264, as the rac2 twin (L12_0041AEF0-g8.c) declares D_L12_001B1CD0 and D_L12_001B1CD4. Declared
 * once as a { u, v } table with the hint and .sdata, as func_L20_003E90C0 declares its UV table, the code is
 * the same, but gcse sees 310 insns (155 buckets, $s6/$s7 swapped). */
extern f32 D_L20_001DF23C;
extern s32 D_L20_001DF244, D_L20_001DF248, D_L20_001DF24C, D_L20_001DF250, D_L20_001DF254;
extern f32 D_L20_001DF258;
extern f32 D_L20_001DF260[];
__asm__(".extern D_L20_001DF260, 4");
extern f32 D_L20_001DF264[] __attribute__((section(".sdata")));
__asm__(".extern D_L20_001DF23C, 4");
__asm__(".extern D_L20_001DF244, 4");
__asm__(".extern D_L20_001DF248, 4");
__asm__(".extern D_L20_001DF24C, 4");
__asm__(".extern D_L20_001DF250, 4");
__asm__(".extern D_L20_001DF254, 4");
__asm__(".extern D_L20_001DF258, 4");
void func_L20_003EA488(void *obj) {
    void func_0038D570(void *, void *);
    void func_0038D328(void *, void *);
    unsigned long func_00389598(s32);
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern f32 func_L01_00443A18(f32, f32);
    extern s32 func_0038DBD8(s32, s32, f32);
    void func_0038D5F0(void *, void *, void *);
    extern void func_003D2DA0(void *, void *, s32);
    extern void func_003D93B0(void *, s32, s32, s32);
    Q_003EA488 q[3];
    vu0_v4 matrix[4], rotation[4];
    vu0_v4 axis, a,b;
    u8 *m = obj;
    u8 *vars = *(u8 **)(m+0x68);
    f32 fade, phase;
    s32 i,j,k,count,color,n;
    s32 mode = 1;
    s32 blend = 3;
    s32 fix = 0x80;
    *(vu0_q *)&axis = 0;
    axis.z = 0.2617994f;
    func_0038D570(matrix, *(u8 **)(m+0xB8)+0xC0);
    *(vu0_q *)&matrix[3] = *(vu0_q *)(m+0x10);
    matrix[3].w = 1.0f;
    func_0038D328(rotation,&axis);
    fade = (D_L20_001DF23C - *(f32 *)(vars+0x1C)) * 0.5f;
    phase = *(f32 *)(vars+0x20) - (s32)*(f32 *)(vars+0x20);
    if (fade > 1.0f) fade = 1.0f;
    else if (fade < 0.0f) fade = 0.0f;
    for (i=0; i<3; i++) {
        f32 angle, nextAngle, radius, off;
        q[i].u78 = func_00389598(D_L20_001DF24C);
        q[i].u80 = 0xFF9000000260UL;
        q[i].u70 = 5;
        q[i].gif = ((unsigned long)D_L20_001DF250 << 2) | ((unsigned long)D_L20_001DF254 << 6) | (0x8000UL << 24);
        radius = *(f32 *)(vars+0x1C) - i * 0.05f;
        angle = i * 0.08726646f;
        nextAngle = func_0038DAB8(angle,0.2617994f);
        a.x = func_0038D098(angle)*radius;
        a.y = func_0038D0B0(angle)*radius;
        a.z = 0;
        a.w = 1;
        b.x = func_0038D098(nextAngle)*radius;
        b.y = func_0038D0B0(nextAngle)*radius;
        b.z = 0;
        b.w = 1;
        off = phase * (D_L20_001DF258 + func_L01_00443A18(0.2f,0.6f));
        *(vu0_q *)&q[i].v[0] = *(vu0_q *)&a;
        q[i].v[0].z = off;
        *(vu0_q *)&q[i].v[1] = *(vu0_q *)&a;
        q[i].v[1].z = -off;
        *(vu0_q *)&q[i].v[2] = *(vu0_q *)&b;
        q[i].v[2].z = off;
        *(vu0_q *)&q[i].v[3] = *(vu0_q *)&b;
        q[i].v[3].z = -off;
        color = func_0038DBD8(D_L20_001DF248,D_L20_001DF244,(1.0f-phase)*fade);
        for (j=0;j<4;j++) {
            q[i].col[j] = color;
            q[i].uv[j][0] = D_L20_001DF260[j*2];
            q[i].uv[j][1] = D_L20_001DF264[j*2];
        }
        phase = phase >= 0.666f ? phase + -0.666f : phase + 0.333f;
    }
    for (count = 0; count < 24; count++) {
        func_0038D5F0(matrix,matrix,rotation);
        func_003D2DA0(&q[0],matrix,mode);
        func_003D2DA0(&q[1],matrix,mode);
        func_003D2DA0(&q[2],matrix,mode);
    }
    for (n=0;n<3;n++) {
        f32 angle, nextAngle, radius, off;
        func_003D93B0(&q[n],D_L20_001DF24C,blend,fix);
        radius = *(f32 *)(vars+0x1C) - n * 0.05f;
        angle = n * 0.08726646f;
        nextAngle = func_0038DAB8(angle,0.2617994f);
        a.x = func_0038D098(angle)*radius;
        a.y = func_0038D0B0(angle)*radius;
        a.z = 0;
        a.w = 1;
        b.x = func_0038D098(nextAngle)*radius;
        b.y = func_0038D0B0(nextAngle)*radius;
        b.z = 0;
        b.w = 1;
        off = phase * 0.75f;
        *(vu0_q *)&q[n].v[0] = *(vu0_q *)&a;
        q[n].v[0].z = off;
        *(vu0_q *)&q[n].v[1] = *(vu0_q *)&a;
        q[n].v[1].z = -off;
        *(vu0_q *)&q[n].v[2] = *(vu0_q *)&b;
        q[n].v[2].z = off;
        *(vu0_q *)&q[n].v[3] = *(vu0_q *)&b;
        q[n].v[3].z = -off;
        for (k=0;k<4;k++) {
            q[n].col[k] = 0x7F7F7F7F;
            q[n].uv[k][0] = D_L20_001DF260[k*2];
            q[n].uv[k][1] = D_L20_001DF264[k*2];
        }
        phase = phase >= 0.666f ? phase + -0.666f : phase + 0.333f;
    }
    for (count = 0; count < 24; count++) {
        func_0038D5F0(matrix,matrix,rotation);
        func_003D2DA0(&q[0],matrix,mode);
        func_003D2DA0(&q[1],matrix,mode);
        func_003D2DA0(&q[2],matrix,mode);
    }
}
/* localdecomp:end func_L20_003EA488 */
