/* k9 b1 retake4 (2026-12-10): 77 -> 76 raw with `do { i = 0; } while (0);` before the second table search (code
 * below otherwise unchanged; that group is not in the code yet). Label alignment research (final.c shorten_branches):
 * the first CODE_LABEL after any NOTE_INSN_LOOP_BEG gets LOOP_ALIGN (.p2align 3), and the search walks past the
 * group's own LOOP_END (nest goes 1 -> 0 and continues), so a do-while(0) right before `if (ctx->count > 0) { L_T2:`
 * aligns T2's head as retail's pad does. Here T2 is already 8-aligned (our extra dsrl32 in S0's slot shifts it by
 * one word), so the pad appears only once S0 is fixed.
 * E14 (the bottom `goto L_C0`, beq 0x1BA): a do-while(0) whose body starts at L_C0 (LOOP_BEG right before the label:
 * mostly_true_jump returns 2) gives retail's fill from the target (move $a0,$s1 copied, branch retargeted to the jal)
 * and the jal gets the loop-top pad: G2 = `do { L_C0: func_00137620(r, b); acc = r->acc; } while (0);` 174 raw, G1
 * (through L_D4) 155, G3 (to L_DD0) 152; the extra pad is only there because S0 still copies dsrl32 from L_CC.
 * S0 in pass 1: fill_eager_delay_slots copies from the target whenever the fall-through is not owned
 * (own_thread_p fails on L_C0's label while E14 still targets it), whatever the prediction: with prediction <= 0 it
 * still takes dsrl32 (safe on the fall-through, the call clobbers $v1). Retail's S0 fill from the fall-through
 * therefore needs S0 to be skipped in pass 1 (no condition from get_branch_condition, or not yet in the unfilled
 * list) or L_C0 unreferenced when S0 is reached. Wrapping only S0 in a group (LABEL_OUTSIDE_LOOP_P): 76, no change. */
/* k9 a1 (2026-12-10, retake3, reorg/loop-note research; code below unchanged, 77 raw / 27 aligned).
 * Retail's delay-slot fills show the parse was built from real loops (gcc 2.9-ee reorg.c mostly_true_jump):
 * (1) the bottom `goto L_C0` (E14, beq 0x1BA) is filled from its target (move $a0,$s1 copied, branch moved
 * to the jal): predicted taken, which here needs a NOTE_INSN_LOOP_BEG right before L_C0 (gotos give EQ -> 0,
 * fall-through fill). The jal at 0x139BC0 is 8-aligned, consistent with a loop top there. (2) the
 * `nbits < bits` exit (bnez -> return) and the first bottom test `(acc>>40) != 1` (bne -> E04) are filled from
 * the fall-through (li 0x1BA): predicted -1, i.e. LABEL_OUTSIDE_LOOP_P on their label_refs, so both are exits
 * of a loop. (3) S0 (`!= 0x1BA` -> L_CC) is filled from the fall-through too: its label_ref also needs the
 * flag (invert_jump/redirect_exp keep it in place), and its fall-through must be owned at fill time, i.e.
 * E14 already retargeted to the jal (pass 1) while S0 stays unfilled until pass 2. (4) retail's nop before
 * the T2 head is a LOOP_ALIGN pad: T2 is a real loop. (5) no constant or &b->h is hoisted: the loops holding
 * the tests are not valid for loop.c (a real inner `while` hoists &b->h into $fp, frame 0x160).
 * Best structured form tried (37 aligned): T1 and T2 as for loops (T2 `break`s after the callback; no
 * do-while(0) group), S0 `goto L_CC` into `for (;;) { func_00137620(r, b); acc = r->acc; L_CC: <goto
 * inner as below> L_E04: if (nbits < bits || hi != 0x1BA) break; }` (the goto makes the loop invalid, so
 * 0x1BA stays rematerialised). It fixes the T2 nop and both tail slots (li 0x1BA, move $a0,$s1) but swaps
 * obj/fn ($fp/$s7: fn refs 9 live 392 pri .0689 vs obj 7/208 .0673, one ref apart), changes block 1's x
 * temp ($a2) and S0 is still filled from L_CC in pass 1 (B's top label is in its fall-through until E14 is
 * retargeted). do-while(0) around T1+S0 (rac2 L05_00444840-g8.c shape) flags S0 but does not change that
 * order (46). Making the inner part an invalid loop too (`for (;;) { L_CC: if (!pk) break; if (!(bits <
 * nbits)) break; if (ok == 0) break; ...; acc = r->acc; }` inside the outer for (;;), S0's goto lands on its
 * top) gives obj/fn retail's $s7/$fp (obj 9/212 .127 > fn 11/400 .083) with no hoisting, but then ok (16
 * refs, .260) outranks ctx (13, .186), so ctx/ok take $s5/$s4 the other way, and S0 becomes a bnel threaded
 * into the exit tests (59 aligned): the depth weights are right in kind, the inner loop's exact shape is not.
 * Variants and gen scripts: k9/a1 scratch/c9a70/wgen.py (y4, u1). */
/* k9 a1 (2026-12-10, retake2): 106 -> 77 raw (60 -> 27 aligned rows). (1) a do { } while (0) group around the
 * first callback block's parameter set-up (rac2 src/pal/game/0034F068-menu-g8.c precedent): flow counts b's refs
 * there at depth 2, so global allocates the &bb pointer ($s2) before the table index i ($s3), as retail (any
 * contiguous wrap of statements 0-9 of that block gives the same; the second block wrapped instead: 85).
 * (2) both table searches index tbl[i].field directly (no Ent pointer): the address is then expanded as
 * (plus (ashift i 5) tbl), retail's `addu $v0, $v0, $v1` / `addu $a3, $v0, $v1` operand order.
 * (4) the first start-code test reads r->acc itself and sets acc only on the goto path: no copy of the PRE
 * reaching register in that block, so sched1 issues the dsra32 before li 0x1BA (REG_DEAD weight), as retail.
 * (3) Ent.gp and gp2 typed void * (they go to CpuSwapGp): the p.size store (s32) no longer conflicts with the
 * tbl[i].gp load by TBAA, so sched1 orders the block-1 stores v90, p2, size, v98 as retail.
 * Left (31 aligned rows, ee29 -da dumps via scratch tools): (a) block 1's locals: retail y=$a1, size=$a0,
 * v98=$v1, gp=$v0. That allocation needs the v98 load (b->h.f18) scheduled before the v90 store in sched1;
 * here 408 depends on 400 (both u64, alias set 6, b's base not provably distinct from the frame). Reading
 * bb.h.* directly removes the dependence and gives retail's v98/gp registers (34-35) but sp-based loads;
 * a TS {u64,u64} struct copy for v90/v98 moves them after the stores (33-43). (b) the zero-init store order
 * in the prologue (arg/bits, acc/gp2). (c) after the first table search reorg fills retail's bne slot from the fall-through (move $a0,$s1),
 * ours from the L_CC target (dsrl32): reorg's mostly_true_jump predicts an NE branch taken unless the target
 * label is outside a loop (LABEL_OUTSIDE_LOOP_P) or rarer; retail's parse is probably a real loop whose
 * first test exits it (gotos give no loop notes). (d) the same 0x1BA/
 * slt ordering in the tail tests. (e) retail's nop at the T2 loop head (lw $v1 before the label). */
/* k9 b8 (2026-12-10): 112 -> 106. `ok = 1` set after the other zero inits (live 236, priority above
 * nbits): ok/nbits now take $s5/$s6 as retail (tools/regalloc.py --flags "@ee29 -O2 -G0").
 * Left: i ($s2, refs 11, live 138, priority 0.239) outranks the &bb pointer ($s3, refs 14, live 194,
 * 0.216); retail has them the other way. A separate counter for the first table loop gives b $s2 but
 * the counter then lands in $a1 (retail $s3); b set later becomes an unnamed pseudo (live 184, 0.228).
 * Real for loops for either table search (loop-depth ref weights): 166-220. Also left: the inline
 * reader set-up's zero stores interleave with arg/gp2 = 0 in retail's other order (store orders in
 * the helper, zero inits after it: no better). */
/* PAL near miss: 112 raw positional word differences with @ee29 -O2 -G0 (tools/check.py
 * --target boot_elf; Claude Opus, 2026-11-28, from the 130-word regional study of 2026-11-24).
 * The bit reader's setup and first refill are an inline function that ends with bits = 0
 * (retail fills through its own pointer register, $a2, and sets the reader pointer $s1 only
 * after it): the prologue and the refill loop now match word for word. The post-parse length
 * test jumps to the accumulator reload before the start-code tests (retail's bnel steals that
 * load), and the tail is one return. Remaining: ok/nbits and the packet-header pointer/loop
 * index take each other's saved registers ($s5/$s6, $s2/$s3), and the table-search loop's exit
 * reloads the accumulator once where retail loads it on each of its two paths; both shift the
 * words after them. The $gp switches are CpuSwapGp() at both callback sites and match.
 * Not linked; no full-build match is claimed.
 */
#include "common.h"
#include "cpu.h"
/* localdecomp:start func_00139A70 */
typedef struct Ent_139A70 {
    u64 key;
    u64 mask;
    s32 (*fn)(void *, void *, s32);
    s32 arg;
    void *gp;
    s32 pad1C;
} Ent_139A70;
typedef struct Ctx_139A70 {
    u8 pad0[0x60];
    Ent_139A70 *tbl;
    s32 count;
} Ctx_139A70;
typedef struct Obj_139A70 {
    u8 pad0[0x40];
    Ctx_139A70 *ctx;
} Obj_139A70;
typedef struct R_139A70 {
    u64 acc;
    u64 bits;
    u8 *cur;
    u8 *rp;
    s32 fill;
    u8 *start;
    u8 *end;
    s32 size;
} R_139A70;
typedef struct H_139A70 {
    u64 code;
    u64 f8;
    u64 f10;
    u64 f18;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
} H_139A70;
typedef struct P_139A70 {
    s32 type;
    u8 *p1;
    u8 *p2;
    s32 size;
    u64 v90;
    u64 v98;
} P_139A70;
typedef struct B_139A70 {
    u8 pk[0x18];
    H_139A70 h;
} B_139A70;
extern void func_00137620(R_139A70 *, B_139A70 *);
extern void func_00137CC8(Ctx_139A70 *, R_139A70 *, H_139A70 *);

static inline void init_139A70(R_139A70 *rd, u8 *buf, u8 *start, s32 size) {
    rd->size = size;
    rd->cur = buf;
    rd->rp = buf;
    rd->bits = 0;
    rd->start = start;
    rd->end = start + size;
    rd->acc = 0;
    rd->fill = 0;
    do {
        s32 fill = rd->fill;
        u8 *q = rd->rp;
        rd->acc |= (u64)*q << (0x38 - fill);
        q++;
        rd->rp = q;
        if (!(q < rd->end)) {
            rd->rp = rd->start;
        }
        rd->fill = fill + 8;
    } while (rd->fill < 0x39);
    rd->bits = 0;
}

s32 func_00139A70(Obj_139A70 *obj, u8 *a1, s32 nbytes, u8 *a3, s32 a4) {
    s32 i;
    R_139A70 rr;
    B_139A70 bb;
    P_139A70 p;
    R_139A70 *r;
    B_139A70 *b;
    s32 arg;
    Ctx_139A70 *ctx;
    Ent_139A70 *tbl;
    s32 ret;
    void *gp2;
    s32 (*fn)(void *, void *, s32);
    s32 ok;
    s32 nbits;
    u64 acc;

    fn = 0;
    nbits = nbytes << 3;
    b = &bb;
    ctx = obj->ctx;
    tbl = ctx->tbl;
    arg = 0;
    ret = 0;
    gp2 = 0;
    ok = 1;
    init_139A70(&rr, a1, a3, a4);
    r = &rr;
    i = 0;
    if (ctx->count > 0) {
L_T1:
        {
            if (tbl[i].key == 0xBDFF000000ULL) {
                fn = tbl[i].fn;
                arg = tbl[i].arg;
                gp2 = tbl[i].gp;
            }
            i++;
            if (fn == 0 && i < ctx->count) {
                goto L_T1;
            }
        }
    }
    if ((s32)(r->acc >> 32) != 0x1BA) {
        acc = r->acc;
        goto L_CC;
    }
L_C0:
    func_00137620(r, b);
    acc = r->acc;
L_CC:
    if ((acc >> 40) != 1) {
        goto L_E04;
    }
    if ((s32)(acc >> 32) == 0x1BA) {
        goto L_E04;
    }
    if ((s32)(acc >> 32) == 0x1B9) {
        goto L_E04;
    }
L_F8:
    if (!((s32)r->bits < nbits)) {
        goto L_E04;
    }
    if (ok == 0) {
        goto L_E04;
    }
    func_00137CC8(ctx, r, &b->h);
    if (nbits < (s32)r->bits) {
        goto L_DD0;
    }
    i = 0;
    if (ctx->count > 0) {
L_T2:
        {
            if (tbl[i].key == (b->h.code & tbl[i].mask)) {
                void *old;
                u8 *x;
                /* do { } while (0) group, as rac2 src/pal/game/0034F068-menu-g8.c: its loop notes make flow
                   count b's refs here at a deeper loop level, so global allocates the &bb pointer ($s2)
                   before the table index i ($s3), as retail */
                do {
                    x = r->cur + (b->h.f28 >> 3);
                    p.type = 6;
                    if (!(x < r->end)) {
                        x -= r->size;
                    }
                    p.p1 = x;
                    x = r->cur + (b->h.f20 >> 3);
                    if (!(x < r->end)) {
                        x -= r->size;
                    }
                    p.p2 = x;
                    p.v90 = b->h.f10;
                    p.size = b->h.f24;
                    p.v98 = b->h.f18;
                } while (0);
                old = CpuSwapGp(tbl[i].gp);
                ok = tbl[i].fn(obj, &p, tbl[i].arg);
                CpuSwapGp(old);
                goto L_T2End;
            }
            i++;
            if (i < ctx->count) {
                goto L_T2;
            }
        }
    }
L_T2End:
    if (i == ctx->count && fn != 0) {
        void *old;
        u8 *x;
        x = r->cur + (b->h.f28 >> 3);
        p.type = 6;
        if (!(x < r->end)) {
            x -= r->size;
        }
        p.p1 = x;
        x = r->cur + (b->h.f20 >> 3);
        if (!(x < r->end)) {
            x -= r->size;
        }
        p.p2 = x;
        p.v90 = b->h.f10;
        p.size = b->h.f24;
        p.v98 = b->h.f18;
        old = CpuSwapGp(gp2);
        ok = fn(obj, &p, arg);
        CpuSwapGp(old);
    }
    if (ok != 0) {
        ret = (s32)(r->bits >> 3);
    }
L_DD0:
    acc = r->acc;
L_D4:
    if ((acc >> 40) != 1) {
        goto L_E04;
    }
    if ((s32)(acc >> 32) == 0x1BA) {
        goto L_E04;
    }
    if ((s32)(acc >> 32) != 0x1B9) {
        goto L_F8;
    }
L_E04:
    if (!(nbits < (s32)r->bits) && (s32)(acc >> 32) == 0x1BA) {
        goto L_C0;
    }
    return ret;
}
/* localdecomp:end func_00139A70 */
