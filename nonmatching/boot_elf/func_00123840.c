/* k11 (2026-12-11, Opus 5.5): MATCH (boot_elf, the file's own line @ee29 -O2 -G0, with its context; func_00123B10
 * still matches in the same file). Not moved to src/: it rests on two dead stores of the local `slot` (`slot =
 * D_0013DC00_00123840;` after func_0011EE60 and `slot = D_155840_00123840;` in the else arm). cse1 keeps them
 * because slot is read, and gcse's PRE then takes their high parts as the reaching expressions; flow deletes them.
 * That C has had no honesty review yet. Without the two stores the earlier draft gives 4 (two luid ties). */
/* k9 a4 (2026-12-10, retake4 after b9): 9 -> 4 with this code. Taken from b9's nested form: `do { i = 0; do { async =
 *   flags & 0x8000; } while (0); } while (0);` mirrors rac2 src/pal/game/002CD520-hud-g8.c (line 229: a statement, then
 *   an inner do-while(0), in an outer one, for allocation weight), so it counts as plausible. It fixes the async/s swap
 *   ($s2/$s3) and the copy in the bne delay slot. Left: the 2 LUID-tie pairs (4 rows): `move $a2,$zero` before
 *   `lui $a3,0x14` in the first-test block, and `move $s2,$zero` before `lui $s0,0x15` in the else block.
 *   Pass findings (haifa-sched.c of gnu-ee-binutils-gcc-1.1, @ee29 -da dumps):
 *   - A LOOP note in a block makes the next insn a full barrier: it depends on every earlier insn and every later insn
 *     depends on it, so it is always scheduled first in its region. Retail's order (lui, i = 0, lw, li, copy in the
 *     slot) is what one region {i = 0, copy, dup'd test} gives with 2 alu units (lui prio 4 and i = 0 issue together,
 *     copy last by priority/LUID, reorg then takes the copy). With any note before i = 0 that region's first insn
 *     (i = 0 or the copy) leads it: `W; do {} while (0); i = 0; copy; for (;;)` gives i = 0 first (14, s/async swapped
 *     back); copy first gives i = 0 in the slot. No note before the region: the copy floats above the jal, since
 *     sched_analyze pins a set after the last call only when its pseudo crosses no call (async crosses the later ones).
 *   - Tie 2: gcse PRE puts high(D_156300) and high(D_155840) at the END of the else block, after async = 0; all
 *     rank_for_schedule keys tie (priority 1, reg weight 1 each, no deps, no jump), so the LUID keeps async = 0 first.
 *     Retail needs async = 0 to enter the else block after gcse; else-arm forms (plain, `async = flags & 0x8000` that
 *     cse folds to 0, single or nested do-while) do not move it: plain 4, grouped 124+.
 *   - Swept 30 groupings of {W, i = 0, copy} x 3 else forms and 11 with the for loop inside the groups (127-129: the
 *     loop's refs gain weight and the prologue order changes). Nothing under 4.
 */
/* k9 b9 (2026-12-10, retake4): still 9 (code unchanged). global.c / sched1 research (@ee29 -da dumps):
 * - The async/s swap is global.c's allocno order: priority = (int)(floor_log2(refs)*refs/live_length*10000).
 *   With a3's do-while(0) barrier (14): s = 7 refs / 78 insns -> 1794, async = 5 refs / 61 -> 1639 (the copy
 *   inside the do-while counts 2). Retail needs async above s: async >= 6 refs, or s <= 6 refs.
 *   . else { do { async = 0; } while (0); } gives async 6 refs and the right s2/s3, but gcse's PRE inserts for
 *     high(D_156300)/high(D_155840) land inside the same loop notes, rise above buf/size, and size spills (124).
 *   . a nested do { do { async = flags & 0x8000; } while (0); } while (0) (copy weight 3) gives 4 rows, all
 *     sched1 LUID ties; no rac2 precedent for nesting, so not used.
 *   . p->x0 = func_0011EE20(&q); ... s = p->x0; gives s 6 refs and the right registers (10), but the store then
 *     uses $v0 and move $s3,$v0 is scheduled late; s = p->x0 right after the store lets regmove fold it back (7 refs).
 * - The two LUID ties left (move $a2,$zero vs lui $a3; move $s2,$zero vs lui $s0) need the zero sets after the
 *   highs in the insn stream. In the first-test block the high has priority 4 vs i=0 1, so retail had i = 0 and
 *   the dup'd exit test in one barrier-free region; the copy still stayed below the jal, so it sat after a loop
 *   note that does not split i = 0 from the high. 104 single/paired and 50 nested do-while(0) groupings of
 *   {WaitSema, i = 0, copy, loop} measured: singles >= 14, only the nested copy reaches 4/5.
 * - Ruled out: void/s32 returns for func_0011EE60/40/30 (no change), copy at top of the loop body or in its test
 *   (the exit-test roll copies it into the loop: 97), copy after the loop or after func_0011EE40 (103), async from
 *   a join-block flags & 0x8000 or ternary (100), a second if (!(flags & 0x8000)) async = 0 (movz, 93+),
 *   scoped t (notes do not change live lengths).
 */
/* k9 a3 (2026-12-10, retake3): still 9 (this draft). Pass research with @ee29 -da dumps:
 * - haifa sched1 gives an insn an anti-dependence on the last call only when its pseudo crosses no call yet
 *   (REG_N_CALLS_CROSSED == 0); async crosses the later calls, so a plain async = flags & 0x8000 after
 *   func_0011EE60 is hoisted above the jal (16, no sema local).
 * - A do-while(0) scheduler barrier around that copy (rac2 src/core/00124568.c cd_shutdown precedent), with
 *   i = 0 before it, keeps the copy after the jal and reorg puts it in the loop's first bne delay slot as retail
 *   does: 14. Left there: async/s registers swapped ($s3/$s2, retail $s2/$s3): global.c priority
 *   floor_log2(refs) * refs / live_length favours s; async needs >= 6 refs (or a shorter range). Putting the
 *   copy at the top of the loop body (loop-depth weighted refs) gives async $s2, but loop.c keeps a copy per
 *   iteration (97).
 * - i = 0 vs lui $a3, and the else block's move $s2,$zero vs lui $s0: every rank_for_schedule key ties and the
 *   LUID decides. gcse PRE inserts the D_155840 high part at the end of the else block, after async = 0, so
 *   retail's async = 0 must enter the stream after gcse; no source form found for that. */
/* k6-a3 2026-11-26: 9 raw rows with the file's flags (was 16): the semaphore id read once into a local
 * (sema = D_0013DC94[0] after func_0011EE60, func_0011EE40(sema)) gives async its register. Left: retail keeps
 * flags & 0x8000 in $s0 and copies it to async ($s2) inside the loop's first test; ours computes the andi
 * straight into $s2, and retail reloads the semaphore id for func_0011EE40 where we keep it in $t0. */
/* NTSC-U draft (Claude wave E): C of func_00123840 as NTSC-U has it, with NTSC-U names and addresses.
 * near miss: 16 words differ on NTSC-U with the file's flags (NTSC-U twin "func_00123840").
 * Worker's note: 16 diff with `@ee29 -O2 -G0` (Sony 2.9-ee: 16-byte save slots, $ra restored first; 152 diff with the file's SN line), same shape as the matched siblings func_001236C0 (close) and func_00123430 (open) of 123430.c (file I/O RPC, libkernl 'SceStdioReadSema'): ...
 */
#include "common.h"

/* localdecomp:start func_00123840 */
typedef struct {
    s32 x0;
    void *x4;
    s32 x8;
    s32 xC;
    void *x10;
    s32 x14;
    s32 x18;
    s32 x1C;
} P_123840;
typedef struct {
    s32 count;
    s32 max;
    s32 init;
    s32 wait;
    u32 attr;
    void *option;
} Q_123840;
extern s32 func_0011EE20_00123840(Q_123840 *);
extern s32 func_001230D8_00123840(s32);
extern P_123840 D_154C00_00123840;
extern s32 D_0013DC00_00123840[];
extern s32 D_0013DC94_00123840[];
extern s32 D_155840_00123840[];
extern char D_00150B38[];

s32 func_00123840(s32 fd, void *buf, s32 size) {
    F_1236C0 *f;
    Q_123840 q;
    s32 res;
    s32 s;
    s32 r;
    s32 flags;
    s32 async;
    s32 i;
    s32 t;
    s32 *slot;
    P_123840 *p = &D_154C00_00123840;

    f = func_00122C58(fd);
    func_001230D8_00123840(2);
    if (D_0013DC84[0] == 0 || f == 0 || (flags = f->x4) == 0) {
        func_00123108();
        return -9;
    }
    p->xC = f->x0;
    p->x1C = f - D_156100_001236C0;
    q.max = 1;
    q.option = D_00150B38;
    p->x10 = buf;
    p->x14 = size;
    q.init = 0;
    s = func_0011EE20_00123840(&q);
    p->x4 = &res;
    p->x8 = 4;
    p->x0 = s;
    if (flags & 0x8000) {
        func_0011EE60(D_0013DC94_00123840[0]);
        /* Dead initialisation: slot is set again in the loop and flow deletes this store. Until then its
         * high(D_0013DC00) is the first one after the call, and gcse's PRE reuses it for the loop test that
         * jump.c copies above the loop, so the lui leads i = 0 as in retail. Dead initialisers kept for
         * gcse/cse: rac3 func_L01_0036B670 (#254), func_L05_0032A4D8. */
        slot = D_0013DC00_00123840;
        do { /* nested do-while(0) groups: their loop notes keep the async copy below the call and after
              * i = 0 (sched1/sched2 barriers; reorg then fills the first bne slot with it) and weight its
              * references for global.c's priority (async in $s2, s in $s3), as in rac2
              * src/pal/game/002CD520-hud-g8.c */
            i = 0;
            do {
                async = flags & 0x8000;
            } while (0);
        } while (0);
        for (; i < 0x20; i++) {
            if (D_0013DC00_00123840[i] == -1) {
                slot = &D_0013DC00_00123840[i];
                t = p->x0;
                *slot = t;
                p->x0 = -t;
                break;
            }
        }
        func_0011EE40(D_0013DC94_00123840[0]);
    } else {
        /* Dead store (flow deletes it): high(D_155840) computed here, before async = 0, is what gcse's PRE
         * copies for the receive buffer of func_00122B68 below. Without it PRE inserts that high part on
         * the edge into the join, after async = 0, and the schedulers' LUID tie-break keeps async = 0 first.
         * A dead store kept for a pass: rac2 src/pal/levels/06_notak/L06_00405FA8-hz.c. */
        slot = D_155840_00123840;
        async = 0;
    }
    if (!(flags & 0x20000000)) {
        func_00121F38(buf, size);
    }
    func_00121F38(p, 0x20);
    if (func_00122B68(D_156300, 2, 0, &D_154C00_00123840, 0x20, D_155840_00123840, 4, 0, 0, async) < 0) {
        func_0011EE30(s);
        func_00123108();
        return -11;
    }
    r = *(s32 *)((u32)D_155840_00123840 | 0x20000000);
    func_00123108();
    if (r == 0) {
        func_0011EE30(s);
        return -11;
    }
    if (async) {
        func_0011EE30(s);
        return 0;
    }
    func_0011EE60(s);
    func_0011EE30(s);
    return res;
}
/* localdecomp:end func_00123840 */
