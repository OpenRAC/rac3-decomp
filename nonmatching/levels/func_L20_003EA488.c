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
/* localdecomp:start func_L20_003EA488 */
#include "vu0.h"
typedef struct {
    vu0_v4 v[4];
    u32 col[4];
    f32 uv[4][2];
    unsigned long u70;
    unsigned long u78;
    unsigned long u80;
    unsigned long gif;
} Q_003EA488;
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
    extern void func_003D2DA0(void *, s32, s32);
    extern void func_003D93B0(void *, s32, s32, s32);
    Q_003EA488 q[3];
    vu0_v4 matrix[4], rotation[4];
    vu0_v4 axis, a,b;
    u8 *m = obj;
    u8 *vars = *(u8 **)(m+0x68);
    f32 fade, phase, angle, nextAngle, radius;
    s32 i,j,count,color;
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
        if (phase >= 0.666f) off = phase + -0.666f;
        else off = phase + 0.333f;
        phase = off;
    }
    count = 23;
    do {
        func_0038D5F0(matrix,matrix,rotation);
        func_003D2DA0(&q[0],(s32)matrix,1);
        func_003D2DA0(&q[1],(s32)matrix,1);
        func_003D2DA0(&q[2],(s32)matrix,1);
    } while (--count >= 0);
    for (i=0;i<3;i++) {
        f32 fi, off;
        func_003D93B0(&q[i],D_L20_001DF24C,3,0x80);
        fi = i;
        radius = *(f32 *)(vars+0x1C) - fi * 0.05f;
        angle = fi * 0.08726646f;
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
        *(vu0_q *)&q[i].v[0] = *(vu0_q *)&a;
        q[i].v[0].z = off;
        *(vu0_q *)&q[i].v[1] = *(vu0_q *)&a;
        q[i].v[1].z = -off;
        *(vu0_q *)&q[i].v[2] = *(vu0_q *)&b;
        q[i].v[2].z = off;
        *(vu0_q *)&q[i].v[3] = *(vu0_q *)&b;
        q[i].v[3].z = -off;
        { s32 k;
        for (k=0;k<4;k++) {
            q[i].col[k] = 0x7F7F7F7F;
            q[i].uv[k][0] = D_L20_001DF260[k*2];
            q[i].uv[k][1] = D_L20_001DF264[k*2];
        }
        }
        if (phase >= 0.666f) off = phase + -0.666f;
        else off = phase + 0.333f;
        phase = off;
    }
    count = 23;
    do {
        func_0038D5F0(matrix,matrix,rotation);
        func_003D2DA0(&q[0],(s32)matrix,1);
        func_003D2DA0(&q[1],(s32)matrix,1);
        func_003D2DA0(&q[2],(s32)matrix,1);
    } while (--count >= 0);
}
/* localdecomp:end func_L20_003EA488 */
