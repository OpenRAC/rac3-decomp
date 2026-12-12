/* k11 (2026-12-11, Opus 5.5): MATCH at 15 of 15 places (with and without context). TO CHECK THIS FILE: cut
 * src/levels/shared/L39_005598D8.c at 0x00559A38 (8-aligned at all 15 places) into L39_00559A38.c on the existing
 * line `-mvu0-use-vf0-vf2 -O2 -G8 -fopt-stack -mno-check-zero-division @ps2as`, and add the divs_nops row
 * `func_L39_00559A38 2`. The honesty review turned leftover steering locals into literals (this file). Two points
 * stay open before src/: the helper steer_00559A38 works at the two 0x109D sites through a dead test (a folded `g
 * != 0.0f` compare that lives until flow), and spread_00559A38 takes a parameter copy of k; each needs another
 * form or a stated, plain-C reason. */
/* k9 a3 retake4 (2026-12-10): probes on top of a1's draft below (op-aligned 20 / full 64), same cut, line and divs
 * row; the body is left as a1's because both levers found need constructs that are not acceptable as they stand.
 * - Zero rows (retail `mov.s $f12,$f26`, ours `mtc1 $zero,$f12` at both func_0038DAB8 calls): retail's 0.0 is a
 *   movable merged into f26. A once-used constant pseudo is substituted at its use by loop.c's single-usage scan, so
 *   it never becomes a movable. Writing each call as `f32 turn = 0.0f; h = func_0038DAB8(turn, h); if (turn !=
 *   0.0f) { ..tgt = m->pos; }` fixes all of them (op 20 -> 18): cse1 folds the compare but leaves a dead $fcc0 set
 *   that survives to flow, so turn is used twice, stays a pseudo, and combine_movables merges it with the other 0.0
 *   sets into f26. It is a dead test, mirroring 0x109F's `if (g != zero)` block: a mechanism, not a proposal.
 *   __attribute__((const)) on func_0038DAB8 does nothing here.
 * - Target-arm tail (retail keeps i+1 after the out[i] store and has no cross-jumped tail): the PRE copy of i+1 is
 *   put at the end of the join block, and sched1 lifts it above the call. An asm volatile("") in a join block J
 *   between the arms and `continue` proves it (op 20 -> 8, full 37), so retail had something there that is gone by
 *   sched1 (dead after cse1/flow, like the $fcc0 above), but no natural J was found. A do-while(0) around each arm's
 *   body (the then arm with the turn test) gives op 10 / full 50: the loop notes are sched1 barriers. The else-arm one
 *   puts a NOTE_INSN_LOOP_BEG in the shared tail after cross-jump, so final.c's shorten_branches aligns the next
 *   label ($L74, odd word) to LOOP_ALIGN 8 and adds a nop, which cascades into a second nop before $L184; a
 *   do-while(0) after the if/else (578, op 12) or inside the else after the store (583, op 16) is worse.
 * - Left in the best probe besides those nops: sll s7 / addiu s5 order at 0x109F's tail, `lw $v0,0x2ec($s0)` vs ours
 *   `$a0`, the s7/fp swap, f1/f2 in 0x109F's t clamp (renames). */
/* k9 a1 retake3 (2026-12-10): 559 -> op-aligned 20 / full-aligned 64 (positional 589 because the tail shifts), all
 * with the cut 0x00559A38-0x0055A880 under `-mvu0-use-vf0-vf2 -O2 -G8 -fopt-stack -mno-check-zero-division @ps2as`
 * and divs row `func_L39_00559A38 2`; this draft also declares the neighbours func_0038CF38/func_0038CF68/
 * func_L39_00559980 after the start marker (908 without them). Steps, each measured with tools/check.py:
 * - The second k test: B as a static inline helper `spread_00559A38(.., s32 k, ..)` with both k tests inside. The
 *   parameter copy is a different pseudo at the first thread_jumps, so jump 1 is not threaded early and cse1 keeps
 *   the A-path test; the late thread_jumps then gives retail's shape (559 -> 251, op 39 -> 33). Same rows as the
 *   k2 = k copy (a steering variable), but with a natural reason: B was a helper in the original.
 * - The gp lwc1 f12/f13 orders: the moby vars as structs (VD_00559A38 for 0x109D, VF_00559A38 for 0x109F) instead
 *   of u8 * + offsets, plain struct assignment for the V copies. The field stores are MEM_IN_STRUCT_P, so
 *   fixed_scalar_and_varying_struct_p lets sched1 lift the scalar gp loads above them (op 33 -> 25).
 * - The state-1 pass guards: two separate break tests (hAA != 0x109D, then the distance) in the first loop and an
 *   hAA break in the second, as retail's delay slots show (op 25 -> 21).
 * - The 109F 5.0f block: mv->tgt = m->pos before mv->valid = 0 (lq/sq order, op 21 -> 20).
 * Left (20 op-aligned rows):
 * - The two func_0038DAB8(zero, ..) calls: ours mtc1 $zero,$f12, retail mov.s $f12,$f26. A measurement-only probe
 *   (asm("" : "+f"(zero)), not honest) gives retail's rows: gcse's const/copy propagation substitutes the set-once
 *   zero = 0.0f and reload rematerialises it. A literal 0.0f is substituted by loop.c's single-use rule instead
 *   (worse). In retail zero must reach the calls as a value cse/gcse cannot see as constant; not found:
 *   zero before the loop, in the for-init, as the literal, -fno-gcse on the line (853).
 * - The target branch's tail (`if (d8C->valid == 1) { DAB8; out[i] = mv->tgt; } else x78 = 0;`): gcse PRE
 *   (-dG: "PRE/HOIST: end of bb 61/62 .. expression 36 to reg 706") puts `706 = i + 1` at the end of both arms. The
 *   pseudo already crosses calls (PRE also sets it before the 0x109F test and before the search loop, as retail's
 *   `addiu $a1,$s4,1; sw $a1,0x98` show), so sched1 fills the f13-load stall before the call with it
 *   (-dS: t=2 ready list only 2552). Retail keeps it after the out[i] copy, so jump2 cross-jumps the two arms there;
 *   ours cannot, and jump2 instead merges the 0x109F 5.0f block's `x78 = 0; continue` (our `b -0x4a8` where retail
 *   has its own `b 0x3c4; sw $zero,0x78`). The arms' then/else written as else-if chains or without continue
 *   compile identically (589).
 * - s7/fp swapped (i*16 and &mv->tgt), one lw $a0 where retail has $v0 at 0x2ec, 2 rows of length at the end.
 * - The search loop's duplicated stack copies (t60 = t70 then t60 = t70 again, t50 twice) are retail's stores but
 *   read as dead stores; they probably come from inlined vector helpers in the original and need rewriting that way
 *   before landing. */
/* k9/b5 retake2 (2026-12-10, nobetter honest: 559 / op-aligned 39 / full 91; code below unchanged). The second k test,
 * found by pass order (toplev.c): thread_jumps runs twice, before cse1 (flag_before_loop=1) and after cse2. Retail's
 * shape (jump 1 `bnez k` threaded straight to B, the A path still testing `lw 0x94; beqz`) is what you get when the
 * FIRST thread_jumps fails and the second succeeds: with jump 1 unthreaded, L98 keeps a use, cse1's extended block
 * on A's path stops at L98 (no fold of the A-path test), and the late thread_jumps then retargets jump 1 past it.
 * Ours: the early thread_jumps threads jump 1 (both tests compare the same pseudo), L98 loses its last use and cse1
 * folds the A-path test into `b`. Measured: -fno-thread-jumps on the line keeps the A-path test (253 / op 33 /
 * full 88) but leaves jump 1 unthreaded (bnez to the test); a copy `k2 = k;` after the call with the B test on k2
 * (`if (k2 != 0)`; `k2 = k = func(..)` the same) gives exactly retail's k rows: 251 / op 33 / full 86, all with the
 * cut line + divs row. The copy is a steering variable, so not kept: the natural source must make the second test
 * compare a different pseudo before cse (an inline helper's parameter, a second variable from the original's own
 * logic) that cse1/cse2 later prove equal to k. Not that: do { } while (0) in A, `if (k == 0)` nested in A,
 * a foldable `zero == 0.0f` test in A, `k == 0 && mv->valid != 0` (262 / op 39). Other left rows (op-aligned):
 * bnel+delay fills at y167/y198 ($v1/$a0 picks), the two gp lwc1 f12/f13 orders, zero propagated as mtc1 $zero
 * where retail passes $f26 (twice), lq/sq vs sw $zero 0x78 order, s7/fp swap, one lw reg. */
/* k9 a2 (2026-12-10): same 556/559 (op-aligned 39, full 91 with the divs row). The second k test: -dj/-ds show
 * expand gives `if (k != 0) goto L98; A; L98: if (k == 0) goto L_after_B; B`, and cse1 folds the L98 test into
 * a jump (it records the comparison (ne k 0) as false on A's path, threads jump 1 past L98 and continues past the
 * label). It does not fold `k >= 1` / `k > 0` (254 diff, blez where retail has beqz); `(u32)k > 0`, `(u32)k >= 1`,
 * `0 < (u32)k` and `k != 0 && k` are folded to the plain ne first (559). A larger B first block (cse table space)
 * does not stop the fold either. Moving zero = 0.0f to its declaration: 477 positional but op-aligned 43 / full 97
 * (worse); literal 0.5f/0.0f instead of half/zero: worse (51/118). */
/* w9a (2026-12-02): 559 honest at all 15 places (was 681) under `-mvu0-use-vf0-vf2 -O2 -G8 -fopt-stack -mno-check-zero-division @ps2as` (needs a cut 0x00559A38-0x0055A880) with divs row `func_L39_00559A38 2`. Angle searches as do { ... } while (func_L39_00558D80(..) == 1) (681 -> 433); gp globals as D_L39_<addr> in .sdata with .extern hints (as L39_0051FD90.c). Writing the second k test `if (k > 0)` gives 254 but changes meaning (retail beqz): not used. Left: cse1 drops the second k test on the k==0 path; zero propagated into func_0038DAB8; s7/fp swap; tail layout. */
/* r2g (2026-11-30): 705 -> 681 (tools/check.py --flags=-mvu0-use-vf0-vf2 --as ps2as, level 39). The 0x109D branch's 1.5f as a local `back = 1.5f;` set with f = 1.0f before the angle search and used for the two func_0038D098/0B0(m->fF8) * back stores after it: retail keeps it in $f24 across the loop (lui 0x3FC0; mtc1 $f24 at the branch top), which gives the seventh float callee-saved register, f20-f26, and retail's 0x130 frame. Left: the 0x109D/0x109F branch bodies are 0x44 bytes shorter and j/0x109D take s1/s3 for retail's s4/s1. */
/* Wave 13c (c41, 2026-11-28): measured under the line it needs, "-mvu0-use-vf0-vf2 -O2 -G8 -fopt-stack
 * -mno-check-zero-division @ps2as" (existing; the file's two C functions give 23/29 diff under it, so it needs
 * its own object, 0x00559A38-0x0055A880 with the 4 pad bytes before L39_0055A880.c): 705 positional / 336
 * aligned differences (r28's draft: 888 / 446). Changed against r28: the VU0 sequences are include/vu0.h's
 * vec_add_ab/vec_sub_ab (one asm per instruction, so they schedule as retail's do), the $gp globals use their
 * slot names (D_001DFC90/94/98/9C_sda, D_001DFC8C_sda, D_001DFBE4/E8/EC_sda with `.extern X, 4`, as retail
 * reads them gp-relative), retail's literals 0.040000003f/0.060000002f/0.14000001f, the base copy before
 * state = 1, the two state-1 passes as for loops (retail walks v->mobys with a pointer and keeps 0x109D in a
 * register), and half/zero set at the top of the moby loop (loop.c hoists them into the preheader after the
 * count guard, as retail's blezl delay slot shows). Still differs: register allocation (j in s1 vs retail s4,
 * 0x109D in s3 vs s1), one float callee-saved register fewer (f20-f25 vs f20-f26, frame 0x120 vs 0x130), and the
 * body of the 0x109D/0x109F branches.
 * Earlier header (r28): first draft (fresh entry, written from the retail assembly): 880
 * positional diff under the file's line, 29 words short. Blockers under L39_005598D8.c's line (no @ps2as, no
 * -mvu0-use-vf0-vf2): GNU as turns the li.s literals with a non-zero low half (0.04, 0.017453292, 0.3, 0.06, 0.14)
 * into $gp .lit4 loads where retail has lui/ori/mtc1, and the 64 VU0 instructions are asm blocks here while retail
 * schedules other insns between lqc2/vadd/sqc2 (e.g. 0x5AC-0x5C4); it can only match with an @ps2as VU0 line.
 * Control flow, callees and argument order follow retail: the empty-player cleanup loop, the state/distance block
 * (state 0 -> 1 with the base copy), the two 0x109F/0x109D lookups, the all-in-range state-1 pass, then per moby
 * the 0x109D branch (target, func_L39_00558DB8 hit, the angle search loop with func_L39_00558D80, the z clamp, the
 * k-dependent radius, the random height) and the 0x109F branch (approach, angle search, func_L39_00558A58 steer,
 * the frame & 0x3F throttle of func_L39_00558CA0). Left besides the blockers: retail hoists 0.5/0.0 into f25/f26
 * (frame 0x130, ours 0x120 with f20-f24), register allocation and the spill slots (obj at 0x80, next i at 0x98). */
#include "common.h"

/* localdecomp:start func_L39_00559A38 */
extern f32 func_0038CF38(u8 *, u8 *);
extern void func_0038CF68(u8 *, u8 *, f32);
extern void func_L39_00559980(u8 *);
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00559A38;
typedef struct VD_00559A38 {
    u8 pad0[0x254];
    u16 state;
    u8 pad256[0x2E0 - 0x256];
    V_00559A38 tgt;
    u8 pad2F0[0x350 - 0x2F0];
    f32 heading;
    s32 valid;
    u8 pad358[0x3A0 - 0x358];
    V_00559A38 aim;
} VD_00559A38;
typedef struct VF_00559A38 {
    u8 pad0[0x264];
    u16 state;
    u8 pad266[0x2D3 - 0x266];
    u8 flag;
    u8 pad2D4[0x2E4 - 0x2D4];
    f32 heading;
    u8 pad2E8[4];
    s32 valid;
    u8 pad2F0[0x310 - 0x2F0];
    V_00559A38 tgt;
    u8 pad320[0x350 - 0x320];
    V_00559A38 home;
    u8 pad360[0x374 - 0x360];
    s32 init;
    u8 pad378[0x3A0 - 0x378];
    u8 x3A0[0x10];
} VF_00559A38;
typedef struct M_00559A38 {
    u8 pad0[0x10];
    V_00559A38 pos;
    u8 pad20[0x48];
    void *vars;
    u8 pad6C[0x24];
    u8 *x90;
    u8 pad94[0x16];
    s16 hAA;
    u8 padAC[0x4C];
    f32 fF8;
} M_00559A38;
typedef struct G_00559A38 {
    s32 count;
    u8 pad4[4];
    u8 *player;
    u8 padC[4];
    M_00559A38 *mobys[0x18];
    s32 state;
    u8 pad74[4];
    s32 x78;
    f32 f7C;
    V_00559A38 base;
    V_00559A38 out[5];
    V_00559A38 offs[5];
    u8 pad130[0x14];
    f32 *x144;
} G_00559A38;

extern f32 D_L39_0024B3A4 __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B3A4, 4");
extern f32 D_L39_0024B3A0 __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B3A0, 4");
extern f32 D_L39_0024B3A8 __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B3A8, 4");
extern f32 D_L39_0024B3AC __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B3AC, 4");
extern f32 D_L39_0024B2FC __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B2FC, 4");
extern f32 D_L39_0024B39C __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B39C, 4");
extern f32 D_L39_0024B2F8 __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B2F8, 4");
__asm__(".extern D_L39_0024B310, 4");
extern f32 D_L39_0024B310[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B330, 4");
extern f32 D_L39_0024B330[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B350, 4");
extern f32 D_L39_0024B350[] __attribute__((section(".sdata")));
extern f32 *D_L39_0024B2F4 __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B2F4, 4");
extern f32 D_L39_0024B2C8[];
extern s32 D_L39_0024112C;

/* Spreads a 0x109D moby around the target's aim point when k (func_L39_00559740) is
   set; pt0/pt50/pt60 are the caller's work vectors. Retail needs k to reach these two
   tests as a copy (the inline parameter): the first thread_jumps then does not thread
   the caller's `k == 0` jump past them and cse1 keeps the test on the k == 0 path
   (k9 a1/b5). Written in place: 406 rows; in place with a block-local copy of k for
   the two tests it matches too. LESSONS "Static inline helpers and hoisting"
   (func_L01_00348A98: a helper whose parameter copy is retail's move). */
static inline void spread_00559A38(G_00559A38 *v, M_00559A38 *m, VD_00559A38 *mv, VD_00559A38 *d8C, s32 i, s32 k, V_00559A38 *pt0, V_00559A38 *pt50, V_00559A38 *pt60) {
    extern f32 func_0038D160(f32, f32);
    if (k != 0) {
        func_0038CF68((u8 *)pt0, (u8 *)pt0, (f32)i * D_L39_0024B39C + func_0038CF38((u8 *)&d8C->aim, (u8 *)&v->base));
        vec_add_ab(&mv->tgt, pt0, &v->base);
        mv->tgt.z = v->f7C;
        *pt50 = m->pos;
        *pt60 = mv->tgt;
        if (4.0f < m->pos.z - v->f7C) {
            pt60->z = m->pos.z + 0.5f;
        } else if (4.0f < v->f7C - m->pos.z) {
            pt50->z = v->f7C + 0.5f;
        }
        mv->heading = func_0038D160(pt60->x - pt50->x, pt60->y - pt50->y);
        if (k != 1) {
            v->x78 = 0;
        }
    }
}

/* Turns *heading by g (func_0038DAB8) and, when g is not zero, puts the target
   3 units ahead along the new heading; t is the caller's work vector. The 0x109D
   arms call it with 0.0f. There the inlined `g != 0.0f` test is decided at
   inlining, but its $fcc0 compare of g's copy (a hard-register set) stays until
   flow; that use keeps the copy `g = 0.0` alive past jump1 (which deletes a copy
   nothing uses), so cse1 passes g instead of the constant in the call's block and
   loop.c hoists the copy out of the loop, the function's other 0.0 sets merged with
   it, into $f26, as retail does (`mov.s $f12,$f26`).
   The literal 0.0f at those calls, or a helper that only makes the call: 511 rows.
   A local vector in place of t takes a stack slot of its own (94 rows, offsets):
   the caller's vector is reused as scratch, as func_L01_0038BB10 reuses its hit
   record (LESSONS, "A struct reused as scratch space"). */
static inline void steer_00559A38(f32 g, f32 *heading, V_00559A38 *tgt, M_00559A38 *m, V_00559A38 *t) {
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    *heading = func_0038DAB8(g, *heading);
    if (g != 0.0f) {
        t->x = func_0038D098(*heading) * 3.0f;
        t->y = func_0038D0B0(*heading) * 3.0f;
        t->z = 0.0f;
        vec_add_ab(t, &m->pos, t);
        *tgt = *t;
    }
}

void func_L39_00559A38(u8 *obj) {
    extern void func_L39_005596B0(u8 *);
    extern void func_L39_0066C470(s32);
    extern void func_L39_005593F8(u8 *);
    extern void func_L39_00559018(u8 *);
    extern M_00559A38 *func_L39_005589F0(u8 *, s32);
    extern void func_L39_005591C8(M_00559A38 *, u8 *);
    extern void func_L39_00559268(M_00559A38 *, u8 *, s32);
    extern s32 func_L39_00558E68(u8 *);
    extern s32 func_L39_00559740(u8 *);
    extern s32 func_L39_00558DB8(u8 *, M_00559A38 *, V_00559A38 *);
    extern s32 func_L39_00558D80(V_00559A38 *, V_00559A38 *);
    extern f32 func_L39_00558A58(f32, M_00559A38 *, u8 *, u8 *);
    extern void func_L39_00558CA0(M_00559A38 *, u8 *, u8 *);
    extern void func_L39_00558118(u8 *);
    extern f32 func_L39_005B4410(f32, f32);
    extern f32 func_0038D160(f32, f32);
    extern f32 func_0038DAB8(f32, f32);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    G_00559A38 *v = *(G_00559A38 **)(obj + 0x68);
    V_00559A38 t0;
    V_00559A38 t10;
    V_00559A38 t20;
    V_00559A38 t30;
    V_00559A38 t40;
    V_00559A38 t50;
    V_00559A38 t60;
    V_00559A38 t70;
    M_00559A38 *m1;
    M_00559A38 *m2;
    VF_00559A38 *d88;
    VD_00559A38 *d8C;
    M_00559A38 *target;
    M_00559A38 *m;
    VD_00559A38 *mv;
    s32 k;
    s32 i;
    s32 j;

    func_L39_005596B0(obj);
    if (v->player == 0 || *(u8 **)(v->player + 0x2558) == 0) {
        for (j = 0; j < v->count; j++) {
            u8 *e = v->mobys[j]->x90;
            if (e[0x31] == 1) {
                func_L39_0066C470(*(s32 *)e);
            }
        }
        v->count = 0;
        return;
    }
    if (*(f32 *)(v->player + 0x1A4) < 0.040000003f || v->state == 1) {
        if (v->state == 0) {
            v->base = (*(M_00559A38 **)(v->player + 0x2524))->pos;
            v->state = 1;
        }
        if (D_L39_0024B3A4 < func_0038CF38((u8 *)&v->base, (u8 *)&(*(M_00559A38 **)(v->player + 0x2524))->pos)) {
            v->state = 0;
        }
    } else {
        v->state = 0;
        func_L39_005593F8(obj);
    }
    func_L39_00559018(obj);
    if (v->count > 0) {
        v->player[0x1A11] = 1;
    } else {
        v->player[0x1A11] = 0;
    }
    func_L39_00559980(obj);
    m1 = func_L39_005589F0(obj, 0x109F);
    m2 = func_L39_005589F0(obj, 0x109D);
    if (m1 == 0 && m2 == 0) {
        return;
    }
    d88 = 0;
    d8C = 0;
    if (m2 != 0) {
        d8C = m2->vars;
    }
    if (m1 != 0) {
        d88 = m1->vars;
    }
    target = m1;
    v->x78 = -1;
    if (m2 != 0) {
        target = m2;
    }
    if (m1 != 0) {
        func_L39_005591C8(m1, obj);
    }
    if (m2 != 0) {
        func_L39_00559268(m2, obj, 0);
    }
    if (v->x144 == 0) {
        v->x144 = D_L39_0024B2C8;
    }
    D_L39_0024B2F4 = v->x144;
    if (func_L39_00558E68(obj) != 0) {
        for (i = 0; i < v->count; i++) {
            m = v->mobys[i];
            if (m->hAA == 0x109F) {
                ((VF_00559A38 *)m->vars)->flag = 1;
            }
        }
    }
    if (v->state == 1) {
        for (i = 0; i < v->count; i++) {
            if (v->mobys[i]->hAA != 0x109D) {
                break;
            }
            if (D_L39_0024B3A0 < func_0038CF38((u8 *)&v->mobys[i]->pos, *(u8 **)(v->player + 0x2558) + 0x180)) {
                break;
            }
        }
        if (i == v->count) {
            for (i = 0; i < v->count; i++) {
                VD_00559A38 *e;
                if (v->mobys[i]->hAA != 0x109D) {
                    break;
                }
                e = v->mobys[i]->vars;
                e->state = 1;
                e->tgt = v->mobys[i]->pos;
                e->valid = 0;
            }
            v->x78 = 0;
            return;
        }
    }
    k = func_L39_00559740(obj);
    for (i = 0; i < v->count; i++) {
        m = v->mobys[i];
        if (m->hAA == 0x109D) {
            mv = m->vars;
            mv->state = v->state;
            if (m == target) {
                d8C->tgt = d8C->aim;
                d8C->valid = 1;
                vec_add_ab(&d8C->tgt, &d8C->tgt, &v->offs[i]);
                t20 = m2->pos;
                t30 = d8C->tgt;
                if (4.0f < m2->pos.z - v->f7C) {
                    t30.z = m2->pos.z + 0.5f;
                } else if (4.0f < v->f7C - m2->pos.z) {
                    t20.z = v->f7C + 0.5f;
                }
                d8C->heading = func_0038D160(t30.x - t20.x, t30.y - t20.y);
                if (v->player == 0 || *(s16 *)(v->player + 0x2D8) == 0) {
                    mv->tgt.z = v->f7C + D_L39_0024B2FC + func_L39_005B4410(D_L39_0024B3A8, D_L39_0024B3AC);
                } else {
                    mv->tgt.z = v->f7C;
                    t40 = *(V_00559A38 *)(v->player + 0x250);
                    func_0038CF68((u8 *)&t40, (u8 *)&t40, -(D_L39_0024B2FC + func_L39_005B4410(D_L39_0024B3A8, D_L39_0024B3AC)));
                    vec_add_ab(&mv->tgt, &mv->tgt, &t40);
                }
                if (mv->valid == 0) {
                    mv->tgt = m->pos;
                }
                if (d8C == 0) {
                    break;
                }
                if (d8C->valid == 1) {
                    steer_00559A38(0.0f, &d8C->heading, &d8C->tgt, m, &t40);
                    *(v->out + i) = mv->tgt;
                } else {
                    v->x78 = 0;
                }
                /* Dead store, deleted by flow after gcse: it keeps a join block
                   between this if/else and the continue, where gcse PRE inserts
                   i + 1 as in retail. Without it PRE puts i + 1 at the end of both
                   arms and jump2 cross-jumps the else arm with the 0x109F
                   `v->x78 = 0; continue;` (587 diff). Precedent: LESSONS
                   func_L01_0033AC78 (`ok = 0;`), rac3 func_L01_0036B670. */
                mv = 0;
                continue;
            }
            if (func_L39_00558DB8(v->player, m, &t20) != 0) {
                mv->heading = func_0038D160(t20.x - m->pos.x, t20.y - m->pos.y);
                mv->valid = 1;
                continue;
            }
            {
                f32 r;
                f32 f;
                f32 ang;
                f32 tab;

                vec_sub_ab(&t0, &d8C->aim, &v->base);
                f = 1.0f;
                ang = func_0038DAB8(func_0038D160(t0.x, t0.y), D_L39_0024B310[i] * 0.017453292f);
                tab = D_L39_0024B2F4[i];
                do {
                    r = f * tab;
                    t10.x = func_0038D098(ang) * r;
                    t10.y = func_0038D0B0(ang) * r;
                    t10.z = 0.0f;
                    f += 0.3f;
                    vec_add_ab(&mv->tgt, &v->base, &t10);
                    mv->tgt.z = v->f7C;
                    vec_sub_ab(&t60, &mv->tgt, &m->pos);
                    t50 = t60;
                    t30 = t60;
                    vec_sub_ab(&t60, &(*(M_00559A38 **)(v->player + 0x2524))->pos, &v->base);
                    t40 = t60;
                    t50 = t60;
                    t40.z = 0.0f;
                    if (1.0f <= f) {
                        if (func_L39_00558D80(&t30, &t40) == 1) {
                            if (func_0038CF38((u8 *)&m->pos, (u8 *)&mv->tgt) < 0.0f) {
                                mv->tgt.x = func_0038D098(m->fF8) * 1.5f;
                                mv->tgt.y = func_0038D0B0(m->fF8) * 1.5f;
                                mv->tgt.z = 0.0f;
                                vec_add_ab(&mv->tgt, &mv->tgt, &m->pos);
                            }
                        }
                        break;
                    }
                    if (*(f32 *)(v->player + 0x1A4) < 0.060000002f) {
                        break;
                    }
                } while (func_L39_00558D80(&t30, &t40) == 1);
                mv->valid = 1;
                vec_add_ab(&mv->tgt, &mv->tgt, &v->offs[i]);
                t50 = m->pos;
                t60 = mv->tgt;
                if (4.0f < m->pos.z - v->f7C) {
                    t60.z = m->pos.z + 0.5f;
                } else if (4.0f < v->f7C - m->pos.z) {
                    t50.z = v->f7C + 0.5f;
                }
                if (k == 0) {
                    mv->heading = func_0038D160(t60.x - t50.x, t60.y - t50.y);
                }
                spread_00559A38(v, m, mv, d8C, i, k, &t0, &t50, &t60);
                if (v->player == 0 || *(s16 *)(v->player + 0x2D8) == 0) {
                    mv->tgt.z = v->f7C + D_L39_0024B2FC + func_L39_005B4410(D_L39_0024B3A8, D_L39_0024B3AC);
                } else {
                    mv->tgt.z = v->f7C;
                    t70 = *(V_00559A38 *)(v->player + 0x250);
                    func_0038CF68((u8 *)&t70, (u8 *)&t70, -(D_L39_0024B2FC + func_L39_005B4410(D_L39_0024B3A8, D_L39_0024B3AC)));
                    vec_add_ab(&mv->tgt, &mv->tgt, &t70);
                }
                if (mv->valid == 0) {
                    mv->tgt = m->pos;
                }
                if (mv->valid == 1) {
                    steer_00559A38(0.0f, &mv->heading, &mv->tgt, m, &t40);
                    *(v->out + i) = mv->tgt;
                } else {
                    v->x78 = 0;
                }
            }
        } else if (m->hAA == 0x109F) {
            f32 t;
            f32 ang;
            f32 f;
            f32 r;
            VF_00559A38 *mv;

            mv = m->vars;
            mv->state = v->state;
            if (v->state == 1) {
                if (func_0038CF38((u8 *)&m->pos, *(u8 **)(v->player + 0x2558) + 0x180) < 5.0f) {
                    mv->tgt = m->pos;
                    mv->valid = 0;
                    v->x78 = 0;
                    continue;
                }
            }
            vec_sub_ab(&t20, &d88->home, &v->base);
            ang = func_0038D160(t20.x, t20.y);
            t = *(f32 *)(v->player + 0x1A4);
            if (v->state == 1 || t < 0.060000002f) {
                t = 0.0f;
            }
            t = t / 0.14000001f;
            if (1.0f < t) {
                t = 1.0f;
            } else if (t < 0.0f) {
                t = 0.0f;
            }
            t = (D_L39_0024B330[i] - D_L39_0024B350[i]) + t * D_L39_0024B350[i];
            ang = func_0038DAB8(ang, t * 0.017453292f);
            func_0038CF38((u8 *)&m->pos, (u8 *)&v->base);
            /* f is set after the call: with the call right before the loop
               label, flow adds a (use (const_int 0)) after it and sched1 orders
               the preheader differently (2 diff). */
            f = 1.0f;
            do {
                r = f * D_L39_0024B2F8;
                t30.x = func_0038D098(ang) * r;
                t30.y = func_0038D0B0(ang) * r;
                t30.z = 0.0f;
                f += 0.3f;
                vec_add_ab(&mv->tgt, &v->base, &t30);
                mv->tgt.z = v->f7C;
                vec_sub_ab(&t70, &mv->tgt, &m->pos);
                t60 = t70;
                t40 = t70;
                vec_sub_ab(&t70, &(*(M_00559A38 **)(v->player + 0x2524))->pos, &v->base);
                t50 = t70;
                t60 = t70;
                t50.z = 0.0f;
                if (1.0f <= f) {
                    if (func_L39_00558D80(&t40, &t50) == 1) {
                        if (func_0038CF38((u8 *)&m->pos, (u8 *)&mv->tgt) < 1.5f) {
                            mv->tgt.x = func_0038D098(m->fF8) * 1.5f;
                            mv->tgt.y = func_0038D0B0(m->fF8) * 1.5f;
                            mv->tgt.z = 0.0f;
                            vec_add_ab(&mv->tgt, &mv->tgt, &m->pos);
                        }
                    }
                    break;
                }
                if (*(f32 *)(v->player + 0x1A4) < 0.060000002f) {
                    break;
                }
            } while (func_L39_00558D80(&t40, &t50) == 1);
            mv->valid = 1;
            mv->heading = func_0038D160(mv->tgt.x - m->pos.x, mv->tgt.y - m->pos.y);
            if (mv->init == 0) {
                mv->init = 1;
                t60 = m->pos;
                t70 = mv->tgt;
                if (4.0f < v->f7C - t60.z) {
                    t60.z = v->f7C + 0.5f;
                } else if (4.0f < t60.z - v->f7C) {
                    t70.z = t60.z + 0.5f;
                }
                *(v->out + i) = mv->tgt;
            } else {
                *(v->out + i) = mv->tgt;
            }
            /* The two stores above are one in retail (jump2 cross-jumps the
               identical tails after reload); written once after the if/else,
               the register choices differ (17 diff). The stagger test below
               is moved by gcse PRE to the end of the loop preheader, after
               mv + 0x310, as in retail. */
            if (mv->valid == 1) {
                steer_00559A38(func_L39_00558A58(mv->heading, m, (u8 *)&mv->x3A0, v->player), &mv->heading, &mv->tgt, m, &t40);
            }
            if ((D_L39_0024112C & 0x3F) == (((s32)m >> 8) & 0x3F)) {
                func_L39_00558CA0(m, (u8 *)&mv->x3A0, obj);
            }
            if (i == 1) {
                func_L39_00558118(obj);
            }
        }
    }
    if (v->x78 == -1) {
        v->x78 = 1;
    }
}
/* localdecomp:end func_L39_00559A38 */
