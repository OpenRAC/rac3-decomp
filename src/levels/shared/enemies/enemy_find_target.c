#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/variants/levels/shared/enemies/enemy_find_target.h"

typedef struct {
    u8 pad0[0x10];
    f32 x;
    f32 y;
    u8 pad18[0xAA - 0x18];
    s16 h170;
    u8 padAC[0xF8 - 0xAC];
    f32 f248;
} TargetMoby;
typedef struct {
    u8 pad0[0x2F];
    u8 b47;
} TargetDamageRecord;
typedef struct { u8 pad[0x25C0]; TargetMoby *body_moby; } HeroBodyView;
extern HeroBodyView hero;
extern s32 level_custom_gravity;
extern s16 D_L01_001E0180_00456270[32] __attribute__((section(".sdata")));   /* [0] = count, then moby indices */
extern u8 *moby_array;
extern s32 enemy_roster_count;
extern void *enemy_roster_mobys[];
extern int enemy_roster_teams[];
extern s16 qwack_duck_moby_list[32] __attribute__((section(".sdata")));

/* 2026-12-14 (pins, MATCH): mode == 0 arm: `1` pinned in $3 and kept live by a volatile asm use, target store
 * in a do-while(0), `hb = &`hero`` + two `__asm__("" : "+r"(hb))`, asm between the kind stores (see FAKEMATCH
 * notes there). Why target-first gave 10-295: reload's round-robin spill reg (last_spill_reg) picks $v1 for the
 * lui remat when $3 is dead, flipping v0/v1 in every later reload; and local-alloc fake lifetimes alternate regs. */
/* 2026-12-14 (pins): 5 with the cut + sq_ra row and a pinned `1` in $v1:
 * `do { out->valid = ({ register s32 one __asm__("$3") = 1; one; }); } while (0);` in the mode == 0 arm.
 * The cut file needs the M_453408/V_453408/State_00456910 typedefs and eight externs from L01_00454728.c.
 * Left: retail stores target before valid, and loads kind after `addiu $a0,$v0,0x4be0`. Every form that puts
 * the target store first (before the do, inside it, through asm "m" inputs) gives 295+; volatile stores 5-10. */
/* k11 (2026-12-11, Opus 5.5): 7 differences at all 27 places (30 before) with the cut 0x456C98-0x4572B0, the line
 * `-O2 -G8 -mno-check-zero-division @ps2as -mvu0-use-vf0-vf2` (no -fopt-stack) and the sq_ra_funcs row
 * ``enemy_find_target``. `enemy_target_score` takes scale 3rd and `enemy_find_target_in_zone` scale 1st (their definitions to
 * change). Two do { } while (0) groups for global-alloc priorities (precedent rac2
 * src/pal/game/0034F068-menu-g8.c). Left: the mode == 0 arm's stores: local-alloc (qty_compare, find_free_reg)
 * gives the `valid` constant $v0 where retail has $v1. */
/* `enemy_find_target` (w13g, 2026-12-03): 42 diff at all 27 places with the cut line
 * -O2 -G8 -mno-check-zero-division @ps2as -mvu0-use-vf0-vf2 + sq_ra row (74 with the file's -fopt-stack line; was 308/325).
 * Changes vs the wave-14 draft:
 * - `enemy_target_score` called as (a, b, f32 scale, c, d, e, g): fixes the arg order at all four calls. The definition
 *   matches with scale 3rd too, and `enemy_find_target_in_zone` then matches calling it directly (no cast). Proper fix: change the
 *   definition's order; here a per-caller name `enemy_target_score`.
 * - `enemy_find_target_in_zone` called with scale first (any position 0-6 gives the same bytes; definition matches with scale first).
 *   Per-caller name `enemy_find_target_in_zone_00456C98`. This also makes scale's live length tie height's (207/207).
 * - like the matched sibling `enemy_select_aim_target`: the id path ends with its own `return out->valid;`, its two D_673C tests are
 *   `if (!D) add; else call;`, the best-target test `if (D) call; else add;`: the best tail now matches (own call kept).
 * - mode == 0 arm stores in order valid, kind, kind, target (best of all 72 store orders of both arms).
 * Left: $f21/$f22 height/scale swap (12 lines; priorities tie 3*9/207, lower pseudo = height wins; retail needs scale
 *   strictly ahead; else-path statement order, param order with ints in between, -fno-gcse: no help);
 *   mode == 0 arm local regs (kind2 v1 vs v0, hero load v0 vs v1, sw target late) and so the mode != 0 call merges into
 *   the best call's tail instead of fully into the mode == 0 call (retail). A `return out->valid;` at the end of the mode != 0 arm
 *   over-merges (376 insns) until those arm regs match. * k9/a5 (2026-12-10), still 42 at level 01 under the cut line + sq_ra row (checked with text_parts line 446 minus
 *   -fopt-stack and a sq_ra_funcs row; neither committed). `out->kind = kind` (s32 kind) gives the same bytes as the cast.
 *   Findings, so the next attempt can skip them:
 *   - f21/f22: wrapping the id-path call in `do { item = `enemy_find_target_in_zone_00456C98`(...); } while (0);` (rac2
 *     0034F068-menu-g8.c precedent) fixes all 12 f21/f22 rows (scale 10 refs > height 9) but bumps mode (also an
 *     argument) past best (s5/s4 swap): 52. The same wrap on the hero-block 004566F8 call fixes the f regs without
 *     touching mode, but the loop label lands a .p2align 3 (two nops): 262. A height copy `h` (any form) or a scale copy:
 *     no help. Scale's arg position in 00456910 only lengthens its live range (pos 0 = 207, the minimum).
 *   - Store orders (12, mode == 0 arm): vkkt 42, kvtk/ktvk 45, tvkk 51 (tvkk is retail's order, regs wrong). Field
 *     types of target/moby (void *, s32, struct ptr): no effect.
 *   - Cross-jumping (the call/add merges) happens in jump2, which runs AFTER sched2 in this compiler (dump order
 *     greg, flow2, sched2, jump2, dbr), so it compares scheduled insns. With B (mode == 0) written add-first, B's call
 *     falls into the id-return label and flow adds `(use (const_int 0))` after it, which stops A's call cross-jumping
 *     into B's; A then merges into the best tail's call. With B call-first (`if (D) call; else add;`), A's call does
 *     merge into B's (retail shape for A, e.g. A `if (D) call; else { add; return out->valid; }`, B y0: 94), but in a
 *     later pass, after the id-return lh merges with the else-path lh, B's call shares the tail call's label and
 *     merges into it. All 125 D-test/return-placement combos of A, B and tail x 2 store orders, and 256 with the
 *     add written `x = v + x`: nothing under 42. Retail keeps B's and the tail's calls apart, so something makes
 *     their last two scheduled insns or their labels differ there.

 * k9/a3 retake2 (2026-12-10), draft code unchanged (42); pass research for the next holder:
 *   - f21/f22 is global.c allocno_compare: int((floor_log2(refs)*refs/live_length)*10000), ties -> lower allocno.
 *     lreg: radius 124 8 refs/208, height 125 9/207, scale 126 9/207 -> 1304 each, so height (lower pseudo) gets f21.
 *     Per-insn liveness (flow dump) of the three differs only at the entry copies (ABI order), height's
 *     `height = 60.0f` block (dead before the set) and scale's one insn in the id path (arg move at position 0).
 *     No statement order moves this; scale needs one more weighted ref (loop depth, the do-while precedent) or one
 *     insn less, or height one more live insn.
 *   - Cross-jumping (jump.c find_cross_jump, jump2 after sched2): flow inserts (use (const_int 0)) after a call that
 *     falls into a label. A call followed by that USE never matches a call followed directly by a jump (INSN vs
 *     CALL_INSN at the first compare); stream 1 stops at a CODE_LABEL. The tail's call is "call; jump" (no USE).
 *     Retail (A into B, B kept, all adds into the tail add) therefore needs USE after B's call (B add-first, as
 *     here) AND after A's call, plus A's own call label (target of A's D test) still present when A merges, so
 *     the merge stops at mtc1. A's USE needs a surviving label after A's call: `return out->valid;` at the end of
 *     the mode != 0 arm gives it (both calls get the USE), but A then merges late, after A's add merged into the
 *     tail add and the jump-around-jump dropped A's call label: A merges from the kind store on (317, with B's regs
 *     equal to A's there). Test-only probes on that form: A's add written -= gives exactly retail's A/B/tail call
 *     and add layout (A bnez D -> B's call, B beql -> tail add with its own call); B's add -= gives the A/B merge at
 *     mtc1 but A's D test inverted. So the shape is A add-first + A-arm return + B add-first + tail call-first,
 *     and what is left is jump2 pass timing: something must keep A's add from merging before the A/B call merge.
 *   - B block regs (tvkk order, retail's): ours valid v0, lui v1, kind2 v1, hero v0; retail v1, v0, v0, v1 (kind1
 *     v0 in both). The lui is a reload of global pseudo 336 (high `hero`, REG_EQUIV, 5 refs/438 insns, crosses
 *     9 calls, no hard reg); local-alloc takes hero (life 2) first into v0, so retail's sched1 order must keep v0
 *     busy over the hero load. Retail B also loads `same` into v0 where A uses v1.
 * k9/a4 retake4 (2026-12-10): 42 -> 30 at all 27 places (same cut line `-O2 -G8 -mno-check-zero-division @ps2as
 *   -mvu0-use-vf0-vf2` + sq_ra row; neither committed). Checked as text_parts line 446 plus --flags=-fno-opt-stack.
 *   - Fixed f21/f22 (all 12 rows): the body of the type-0xCB moby loop (best_kind = 2) wrapped in `do { ... } while (0);`,
 *     the do-while precedent of rac2 src/pal/game/0034F068-menu-g8.c. Its LOOP notes give scale one more loop-weighted
 *     ref, so scale beats height, and mode/best stay as they were (unlike a5's id-path wrap, 52). No nop: SN final puts
 *     `.p2align 3` on the first CODE_LABEL after any NOTE_INSN_LOOP_BEG, and here that label (0x368) is already 8-aligned
 *     (a5's hero-block wrap hit an unaligned one: 262). The same wrap on the best_kind = 4 loop instead: also 30.
 *   - register_precision (the lever the lead named, rac2 L01_00324550-narrowsave.c): no use here. SN cc1 drops the
 *     first attribute on the prototype; written twice it gives retail's sq save slots but moves the stack-argument
 *     offsets (0xa8 instead of 0xf8), so the stack args (radius onwards) all load wrong. The sq_ra row already gives
 *     retail's all-sq saves; keep that route.
 *   - Left (30): the A (mode != 0) / B (mode == 0) / best-tail cross-jump layout plus B's store regs (a3's notes above
 *     still hold). Swept 592 variants on top of this draft (D-test polarity of A/B/tail, early-out vs nested ifs,
 *     returns after add or call, store orders, `x = v + x`): best 85, nothing under 30. The a0b0t0 shape (A, B and
 *     tail all call-first) gives retail's A block exactly, but B's call then merges into the tail call. In jump.c
 *     terms, retail needs A's call (with its USE) to cross-jump into B's call in a jump2 pass strictly before A's add
 *     merges into the tail add; once A's add merges first, the jump-around-jump inversion of A's bnez runs before
 *     follow_jumps can retarget it, and A's call label is gone. No source shape found that orders those two merges.
 */
#include "common.h"

/* localdecomp:start func_L01_00456C98 */
typedef int Q_00456C98 __attribute__((mode(TI)));
typedef struct { Q_00456C98 pos; u8 *target; s16 valid; u8 pad16[6]; s16 kind; } SeekerTarget;
typedef struct {
    u8 pad0[0xD0];
    Q_00456C98 pos;                /* 0xD0 */
    u8 padE0[0x25C0 - 0xE0];
    u8 *moby;                      /* 0x25C0 */
    s32 state;                     /* 0x25C4 */
} TargetHeroView;
extern s32 game_mode_current;
extern void moby_add_local_offset(void *, void *, f32, f32, f32);
extern TargetMoby *enemy_find_target_in_zone(TargetMoby *source, s32 index, s32 *out, s32 team, s32 c, s32 d, s32 check, s32 g, f32 scale);
extern f32 enemy_target_score(TargetMoby *a, TargetMoby *b, f32 scale, s32 c, s32 d, s32 e, s32 g);
extern TargetMoby *enemy_find_target_in_zone_00456C98(f32 scale, TargetMoby *source, s32 index, s32 *out, s32 team, s32 c, s32 d, s32 check, s32 g);
extern int enemy_target_in_range(u8 *p, u8 *q, f32 f12, f32 f13);

/* Chooses a seeker's target, a zone's or else the best of the hero, roster enemies and class
   0xCB and 7107 mobys in range, and writes it with its aim point to the record at pvars +0xC.
   Returns 1 when a target was found; the default is the hero's position. */
s32 enemy_find_target(u8 *seeker, s32 zone, void *position, s32 ignore_hero_state, s32 exclude_hero, s32 skip_same_class, s32 team, s32 zone_check_line, f32 radius, f32 height, f32 scale, u8 check_line, u8 no_hero_bonus) {
    Q_00456C98 origin[1];
    s32 kind;
    SeekerTarget *out;
    u8 *item;
    u8 *best;
    s32 best_kind;
    s32 i;
    f32 score, distance;
    TargetDamageRecord *vars;
    TargetHeroView *hb;

    if (!(*(u16 *)(seeker + 0x34) & 0x20)) return 0;
    out = *(SeekerTarget **)(*(u8 **)(seeker + 0x68) + 0xC);
    if (position) origin[0] = *(Q_00456C98 *)position;
    else origin[0] = *(Q_00456C98 *)(seeker + 0x10);
    out->target = ((TargetHeroView *)&hero)->moby;
    out->pos = ((TargetHeroView *)&hero)->pos;
    out->kind = 0;
    out->valid = 0;
    if (!ignore_hero_state) {
        if (game_mode_current) return 0;
        if (((TargetHeroView *)&hero)->state == 116) return 0;
    }
    if (zone != -1) {
        item = (u8 *)enemy_find_target_in_zone_00456C98(scale, (TargetMoby *)seeker, zone, &kind, team, exclude_hero, zone_check_line, check_line, no_hero_bonus);
        if (item) {
            if (exclude_hero) {
                if (item != ((TargetHeroView *)&hero)->moby
                    && !(skip_same_class && *(s16 *)(item + 0xAA) == *(s16 *)(seeker + 0xAA))) {
                    /* do-while(0): flow1 weights these refs by loop depth, so global-alloc's allocno priority of
                       `out` stays above the else-path loop counter ($s1/$s2); rac2 src/pal/game/0034F068-menu-g8.c */
                    do {
                        out->target = item;
                        out->valid = 1;
                        out->kind = kind;
                    } while (0);
                    if (item != ((TargetHeroView *)&hero)->moby) {
                        out->pos = *(Q_00456C98 *)(item + 0x10);
                        vars = moby_damage_record((TargetMoby *)item);
                        if (vars) {
                            if (!level_custom_gravity) {
                            add:
                                *(f32 *)((u8 *)out + 8) += *(f32 *)((u8 *)vars + 0x10);
                            } else moby_add_local_offset(item, out, 0.0f, 0.0f, *(f32 *)((u8 *)vars + 0x10));
                            best = item; /* dead store (flow1 deletes it): keeps the label after the call until flow1,
                               which then adds the call's USE that jump2 needs; rac3 `shock_blaster_update` (#254, L01_0036B670.c) */
                        }
                    }
                }
            } else {
                if (!(skip_same_class && *(s16 *)(item + 0xAA) == *(s16 *)(seeker + 0xAA))) {
                    {
                        /* FAKEMATCH: `1` pinned in $v1 (retail's valid reg); kept live up to the volatile asm below,
                           so reload's round-robin gives the rematerialized lui of `hero` $v0, not $v1 */
                        register s32 one __asm__("$3") = 1;
                        /* do-while(0): its LOOP_END makes the valid store the sched barrier after the target store */
                        do {
                            out->target = item;
                        } while (0);
                        out->valid = one;
                        hb = (TargetHeroView *)&hero;
                        /* FAKEMATCH: two empty asms lengthen hb's chain so sched1 puts the lo_sum before the kind load
                           (kind then gets $v0 and loads after addiu $a0) */
                        __asm__("" : "+r"(hb));
                        __asm__("" : "+r"(hb));
                        out->kind = kind;
                        /* FAKEMATCH: volatile asm uses `one` (keeps $v1 live past the lo_sum) and splits the two kind
                           loads, so local-alloc's fake lifetimes give both $v0 and the hero load $v1 */
                        __asm__ volatile("" : : "r"(one));
                        out->kind = kind;
                    }
                    if (item != hb->moby) {
                        out->pos = *(Q_00456C98 *)(item + 0x10);
                        vars = moby_damage_record((TargetMoby *)item);
                        if (vars) {
                            if (!level_custom_gravity) goto add; /* shares the add above: jump2 order, see header */
                            moby_add_local_offset(item, out, 0.0f, 0.0f, *(f32 *)((u8 *)vars + 0x10));
                        }
                    }
                }
            }
        }
        return out->valid;
    } else {
        if (((TargetHeroView *)&hero)->state == 49) height = 60.0f;
        distance = 9999999.0f;
        best = 0;
        best_kind = 0;
        if (!exclude_hero) {
            item = ((TargetHeroView *)&hero)->moby;
            if (enemy_target_in_range(item, (u8 *)origin, radius, height)) {
                score = enemy_target_score((TargetMoby *)seeker, (TargetMoby *)item, scale, 0, 0, check_line, no_hero_bonus);
                if (score < distance) { best = item; best_kind = 1; distance = score; }
            }
        }
        if (!exclude_hero) {
            for (i = 1; i <= D_L01_001E0180_00456270[0]; i++) {
                item = moby_array + (D_L01_001E0180_00456270[i] << 8);
                if (item && *(s16 *)(item + 0xAA) == 203 && item[0x20] != 254 && item[0x20] != 253 && item[0x20] == 3) {
                    if (enemy_target_in_range(item, (u8 *)origin, radius, height)) {
                        /* do-while(0): rac2 src/pal/game/0034F068-menu-g8.c precedent; fixes f21/f22 */
                        do {
                            score = enemy_target_score((TargetMoby *)seeker, (TargetMoby *)item, scale, exclude_hero, 0, check_line, no_hero_bonus);
                            if (score < distance) { best = item; best_kind = 2; distance = score; }
                        } while (0);
                    }
                }
            }
        }
        for (i = 0; i < enemy_roster_count; i++) {
            item = enemy_roster_mobys[i];
            if (skip_same_class && *(s16 *)(item + 0xAA) == *(s16 *)(seeker + 0xAA)) continue;
            if (enemy_target_in_range(item, (u8 *)origin, radius, height) && item && item[0x20] != 254 && item[0x20] != 253 && item != seeker) {
                score = enemy_target_score((TargetMoby *)seeker, (TargetMoby *)item, scale, exclude_hero, 0, check_line, no_hero_bonus);
                if (score < distance) {
                    if (team) {
                        if (enemy_roster_teams[i] != team) continue;
                        best = item; best_kind = enemy_roster_teams[i]; distance = score;
                    } else { best = item; best_kind = 3; distance = score; }
                }
            }
        }
        if (!exclude_hero) {
            for (i = 1; i <= qwack_duck_moby_list[0]; i++) {
                item = moby_array + (qwack_duck_moby_list[i] << 8);
                if (item && *(s16 *)(item + 0xAA) == 7107 && item[0x20] != 254 && item[0x20] != 253) {
                    if (enemy_target_in_range(item, (u8 *)origin, radius, height)) {
                        score = enemy_target_score((TargetMoby *)seeker, (TargetMoby *)item, scale, exclude_hero, 0, check_line, no_hero_bonus);
                        if (score < distance) { best = item; best_kind = 4; distance = score; }
                    }
                }
            }
        }
        if (best) {
            out->valid = 1; out->kind = best_kind; out->target = best;
            if (best == ((TargetHeroView *)&hero)->moby) out->pos = ((TargetHeroView *)&hero)->pos;
            else {
                out->pos = *(Q_00456C98 *)(best + 0x10);
                vars = moby_damage_record((TargetMoby *)best);
                if (vars) {
                    if (level_custom_gravity) moby_add_local_offset(best, out, 0.0f, 0.0f, *(f32 *)((u8 *)vars + 0x10));
                    else *(f32 *)((u8 *)out + 8) += *(f32 *)((u8 *)vars + 0x10);
                }
            }
        }
    }
    return out->valid;
}
/* localdecomp:end func_L01_00456C98 */
