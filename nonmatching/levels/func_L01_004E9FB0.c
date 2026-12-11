/* b6 (k9 retake3, 2026-12-10, 5 diff at every place checked, was 15): the combine_movables merge is broken by making the
 * destroy constant's pseudo set more than once: `slots[i]->destroy = enabled = 1; enabled = 0;` (combine_movables only
 * takes leaders/members with n_times_set == 1). The active/fading constants and the whole slots/i+1 block after it then
 * match. Still differs: only the destroy store. Here the 1 lives in enabled's register ($a0, `li $4,1` in the beqz
 * delay slot), while retail puts `enabled = 0` in that delay slot and the 1 in a separate $v0, with the slot pointer in $v1
 * (ours $v0). So retail's constant is a different pseudo that is still not merged or hoisted. Tried, no better: destroy
 * = !enabled / enabled + 1 after enabled = 0 (cse folds back to a fresh constant, 15), store before enabled = 0 (16),
 * do { } while (0) around the store (15) or around the if (328). A diagnostic dead-insn probe at the loop top perturbs
 * everything (333-412), so the insn-count route (514+ loop insns) can't be measured that way. */
/* b4 (k9 retake2, 2026-12-10, nobetter, 15): the merge is loop.c combine_movables (gcc 2.95): the leader (insn 153,
 * the SImode `destroy = 1` constant, first in the loop) takes later constant-1 movables whose mode is no wider than its own
 * (the QImode active/fading sets 627/678) and adds their lifetime and savings, so 3 x 3 x threshold. A QImode leader
 * would not take the SImode one. Movables that loop.c printed as moved/not desirable fit a threshold of 57 minus the number
 * moved so far (153: 54*9 = 486 >= 458 moved; 642: 49*9 < 458 not desirable), so the loop needs 29+ more RTL insns or one
 * of the three constants unmatched (n_times_used 2, or a QImode constant-1 movable ahead of `destroy`). File flags
 * -fno-gcse / -fno-rerun-loop-opt / -fno-strength-reduce / -fno-rerun-cse-after-loop: 358-414. */
/* NEAR MISS: func_L01_004E9FB0 (hero_hold_layers_update), k9/b3 (2026-12-10): 15 diff at level 01 (was 300).
 * Ported from its matched rac2 twin (xgame_index 0.949): rac2 src/pal/levels/shared/L00_002AEC50-cc-g8.c
 * update_hero_item_slot_animation_blends_pal, the same routine with rac3's extra allocator arguments.
 * What closed 300 -> 15 on top of the plain port (29):
 *   - `p` (the slot) declared with the function's locals, not in the block: gcse PRE makes the reaching
 *     registers in expression-hash-bucket order (197 buckets, hash = 59 + regno + constant here), and only
 *     a function-scope p (pseudo ~120) puts i+1 (bucket 176) before p+6 and p+0x38, which gives retail's
 *     spill slots (p+0x38 at 4, i+1 at 8, p+6 at 0xC) without the old `anim` local;
 *   - `active = 1` first in the restart block, `fading = 1` before `ids[1] = 0` (retail's store order).
 * Left (all 15): the three `1` stores (destroy, active, fading) take $a1/$v1/$a0, retail $v0/$v0/$v1. Here
 * loop.c hoists one constant-1 pseudo out of the i loop (-dL: insn 153 matches the two QImode sets, savings 3,
 * life 3: 57*3*3 = 513 >= 458 insns) and reload rematerialises it in rotating reload registers; retail's
 * picks are first-free ones, i.e. three in-loop constants. Breaking the merge (any one of the three) or a
 * loop of 514+ RTL insns would do it. Tried without effect: the destroy store through a local, s8/u32 field
 * types, `different` as xor, `!= 0` tests, store-order permutations (a0x best); transition as a plain
 * s16/s32 local is 249 (rac2's struct { short v; } is needed).
 */
/* w13a (2026-12-03, no closer): fresh write from asm (no twin in rac1/rac2/rac4/US) reached 326 (413 without f32 constant locals for 0.072/0.432; this draft stays best at 300). Learned: retail keeps the hoisted &D_001A4BE0 (9 uses) in $fp and i in $s7; a fresh draft loses that pseudo to arm-2 on/buf locals (priority 0.13 vs 0.16/0.17). Spring stores in US order (func_L01_004EEC00): gun gain, damping, target_y, then other. */
/* r2g (2026-11-30, no closer): springs stores with the constants written in place of gain/damping (415: the constants are no longer the hoisted $f23/$f22), chained `other_gain = gun_gain = ...` forms (415), `off = offset` copied before the kind/blending test (413). sched_explain (sched1, the springs block): all six stores are ready at t=1 with priority 2; 0x694 wins on reg weight (w=+0, the last use of offset, REG_DEAD) and 0x5E4 next by LUID; retail's source order needs offset live past that block. */
/* NEAR MISS: func_L01_004E9FB0 (hero_hold_layers_update).
 * 2026-11-22 (r13): 300 words positionally (check.py), 60 structurally, 21 ignoring register
 * names (scratch/match/r13_a/sd.py), from 305/65/31. Remeasured 2026-11-23 with the file's new
 * -mvu0-use-vf0-vf2: the same 300/60/21. What closed the gap:
 *   - the file split left L01_004E8EE0.c without D_L01_002F4540: declared here as u8[] (the
 *     springs are still written through Springs_4E9FB0);
 *   - `u8 **anim = layer->anim;` at the top of the static (not-blending) arm, so retail's spill
 *     slots come out: anim pointer at 4($sp), i+1 at 8, low pointer at 0xC. Making `low` a
 *     local too gives anim, low, i+1 (39 words); a `seq` local alone is 83;
 *   - `want = 0` before the `leaving = 1` store in the no_hold block (retail's delay slot);
 *   - the static arm as if/else on `changing` instead of the gotos (same bytes, plainer).
 * Still differs:
 *   - temp registers in the want block (the two lui halves, i+1 in $v1 after the hero address)
 *     and in the no_hold block (the layer in $v1, the 1 in $v0);
 *   - the changed block: retail rematerialises the hero base in $a2 (lui/addiu in the beqz
 *     delay slot) for moby/fire_layer/fire_fade, ours reads them through $fp; a direct
 *     ((H_4E9FB0 *)D_001A4BE0) there is 67 words;
 *   - `sltu $v0; move $s2,$v0` in retail for changing, `sltu $s2` here;
 *   - the springs stores: retail 5E4 6D4 6D8 694 624 628 (source order), ours puts both
 *     $f0 stores (5E4, 694) first in every source order tried;
 *   - the static arm computes layer+6 before layer+0x38 in retail ($a1 then $v1);
 *   - the loop-head lui of D_001A5A50 is $a0 in retail, $v1 here.
 * Same bytes (don't repeat): a local for D_001A5A50[i] (or layer) in the no_hold block;
 * `changing` as s16, as a `!=` of the two bytes, or through a block temporary; the anim local
 * also in the blending arm; three other orders of the springs stores (all worse or equal).
 * 2026-11-23: also the same 21: the springs through a Springs_4E9FB0 * or f32 * local;
 * `changing` as u8/u16/s8, as `?1:0`, as `(u32)x > 0`. Worse: the springs at u8 offsets (29),
 * gun_target_y copied from other_target_y (45), a fresh D_001A4BE0 pointer taken before the
 * `layer == 0` test (66: the hero leaves $fp everywhere).
 * Older notes (r10): structure, branch layout, stack layout and callee-saved registers (hero in
 * $fp, i in $s7, layer $s1) match; the k-loops' counter/pointer registers were swapped.
 * Externs not in the src file: func_003C4138 (core f32 step function), func_L01_004DFE80,
 * D_001A5A50, D_L01_002F4540, D_L01_00254080, D_L01_00257080 (all unique to this function).
 * w3a (2026-11-30): still 300 positional (62 aligned by difflib). The hero base without a local: every hero-> access as ((H_4E9FB0 *)D_001A4BE0)-> (154 aligned), also the p/pd/pe block locals (97), all but the changed block (158); the changed block's pd as a fresh cast taken before the `layer == 0` test (143): retail keeps $fp and rematerialises only there, none of these reproduce it. */
__asm__(".extern D_L01_001DBD48, 8");
__asm__(".extern D_L01_001DBDA0, 8");
extern s32 D_L01_001DBD48[2];
extern s32 D_L01_001DBDA0[2];
extern u8 D_001A4BE0[];
extern u8 D_L01_001FDBD0[];
extern u8 *D_L01_001FD180[];
extern u8 D_L01_002F4540[];
extern u8 D_L01_00254080[];
extern u8 D_L01_00257080[];
extern f32 func_003C4138(f32 *, f32, f32);
extern u8 *func_L01_00439CB8(void *, s32, s32, s32);
extern void func_L01_00439D70(M004E9888 *, s32 *);
extern void func_L01_00439E10(u8 *, u8 *);
extern s32 func_L01_004E9358(u8 *, s32);
extern s32 func_L01_004E9370(s32, f32 *);
extern u32 func_L01_004DFE80(s32);
typedef struct {
    u8 pad0[6]; u8 flags[2]; f32 opacity; u8 padC[12]; u8 *icon; u8 pad1C[4];
    u8 ids[2]; u8 modes[2]; f32 progress, scale, speed; s16 transition; u8 active, fading;
    s32 destroy; u8 *buffers[2];
} Slot_4E9FB0;
typedef struct { u8 pad0[0x40]; u8 ids[2], modes[2]; f32 progress; } Player_4E9FB0;
typedef struct {
    u8 pad0[0xC0C]; s32 fC0C; u8 padC10[0xE70 - 0xC10];
    Slot_4E9FB0 *slots[2]; s32 fE78; u8 padE7C[8]; s32 fE84;
    u8 padE88[0x25C0 - 0xE88]; Player_4E9FB0 *f25C0;
    u8 pad25C4[0x25EC - 0x25C4]; u8 f25EC; u8 pad25ED[3]; u8 f25F0;
} State_4E9FB0;
typedef struct {
    u8 pad0[0x5E4]; f32 f5e4; u8 pad5e8[0x624 - 0x5E8]; f32 f624, f628;
    u8 pad62c[0x694 - 0x62C]; f32 f694; u8 pad698[0x6D4 - 0x698]; f32 f6d4, f6d8;
} Springs_4E9FB0;

void func_L01_004E9FB0(void)
{
    s32 i, j, enabled, different, active; struct { s16 v; } transition; f32 amount;
    Slot_4E9FB0 *p;
    for (i = 0; i < 2; i++) {
        State_4E9FB0 *g = (State_4E9FB0 *)D_001A4BE0;
        Slot_4E9FB0 *t0 = ((State_4E9FB0 *)D_001A4BE0)->slots[i];
        if (t0 && t0->destroy) {
            if (func_003C4138(&t0->opacity, 0.0f, 0.120000005f) == 0.0f)
                func_L01_00439D70((M004E9888 *)g->f25C0, (s32 *)&((State_4E9FB0 *)D_001A4BE0)->slots[i]);
        } else {
            enabled = 0;
            if (g->f25EC && (i == 0 || g->f25EC == 2)) enabled = 1;
            { State_4E9FB0 *k = (State_4E9FB0 *)D_001A4BE0;
            if (k->f25F0) {
                if (((State_4E9FB0 *)D_001A4BE0)->slots[i]) ((State_4E9FB0 *)D_001A4BE0)->slots[i]->destroy = enabled = 1;
                enabled = 0;
            } }
            if (enabled) {
                State_4E9FB0 *h = (State_4E9FB0 *)D_001A4BE0;
                if (!((State_4E9FB0 *)D_001A4BE0)->slots[i]) {
                    ((State_4E9FB0 *)D_001A4BE0)->slots[i] = (Slot_4E9FB0 *)func_L01_00439CB8(h->f25C0, D_L01_001DBD48[i], D_L01_001DBDA0[i], 0x3C0);
                    ((State_4E9FB0 *)D_001A4BE0)->slots[i]->opacity = 0.0f;
                    ((State_4E9FB0 *)D_001A4BE0)->slots[i]->icon = D_L01_001FD180[D_L01_001FDBD0[i + 1]];
                }
            } else {
                State_4E9FB0 *h = (State_4E9FB0 *)D_001A4BE0;
                if (!((State_4E9FB0 *)D_001A4BE0)->slots[i]) continue;
                if (func_003C4138(&((State_4E9FB0 *)D_001A4BE0)->slots[i]->opacity, 0.0f, 0.18f) == 0.0f)
                    func_L01_00439D70((M004E9888 *)h->f25C0, (s32 *)&((State_4E9FB0 *)D_001A4BE0)->slots[i]);
            }
        }
        {
        State_4E9FB0 *h = (State_4E9FB0 *)D_001A4BE0;
        p = ((State_4E9FB0 *)D_001A4BE0)->slots[i]; if (!p) continue;
        different = h->f25C0->modes[0] != h->f25C0->modes[1];
        if (h->fE78 && !h->fE84)
            func_003C4138(&p->opacity, 0.0f, 0.18f);
        else if (!p->destroy) func_003C4138(&p->opacity, 1.0f, 0.3f);
        transition.v = 0;
        if (different && ((State_4E9FB0 *)D_001A4BE0)->fC0C &&
            func_L01_004DFE80(p->modes[1]) != func_L01_004DFE80(((State_4E9FB0 *)D_001A4BE0)->f25C0->modes[1]))
            transition.v = p->modes[0] != p->modes[1];
        p->transition = transition.v;
        active = func_L01_004E9370(g->f25C0->modes[1], &amount);
        if (active || p->active) {
            if (amount != 0.0f) {
                ((Springs_4E9FB0 *)D_L01_002F4540)->f6d4 = 0.072000004f; ((Springs_4E9FB0 *)D_L01_002F4540)->f6d8 = 0.43200004f;
                ((Springs_4E9FB0 *)D_L01_002F4540)->f694 = amount; ((Springs_4E9FB0 *)D_L01_002F4540)->f5e4 = amount;
                ((Springs_4E9FB0 *)D_L01_002F4540)->f624 = 0.072000004f; ((Springs_4E9FB0 *)D_L01_002F4540)->f628 = 0.43200004f;
            }
            if (active && (!p->active || p->modes[1])) {
                if (p->modes[0] == p->modes[1] || p->progress > 0.5f) { p->modes[0] = p->modes[1]; p->ids[0] = p->ids[1]; }
                p->active = 1; p->speed = 0.083333336f; p->progress = 0.0f; p->modes[1] = 0; p->ids[1] = 0;
                p->scale = 1.0f; p->fading = 0;
            }
            if (!active) {
                if (!p->fading) {
                    p->modes[1] = func_L01_004E9358((u8 *)g->f25C0, g->f25C0->modes[1]);
                    p->fading = 1; p->ids[1] = 0; p->progress = 0; p->scale = 0;
                } else {
                    p->progress += 0.120000005f; if (p->progress > 1.0f) p->progress = 1.0f;
                    if (p->progress == 1.0f) p->active = 0;
                }
            } else p->scale = 1.0f;
            { s32 k;
            for (k = 0; k < 2; k++) {
                if (p->modes[k] < 23) { p->flags[k] = 1; p->buffers[k] = D_L01_00257080 + (i * 2 + k) * 0x400; }
                else { p->flags[k] = 0; p->buffers[k] = D_L01_00254080 + (i * 2 + k) * 0x600; }
            }
            }
            func_L01_00439E10((u8 *)g->f25C0, (u8 *)p);
        } else {
            if (!p->transition) for (j = 0; j < 2; j++) {
                if (different && j != 1) continue;
                p->modes[j] = func_L01_004E9358((u8 *)((State_4E9FB0 *)D_001A4BE0)->f25C0, ((State_4E9FB0 *)D_001A4BE0)->f25C0->modes[j]);
            }
            if (p->transition) {
                p->progress += 0.18f;
                if (p->progress >= 1.0f) { p->modes[0] = p->modes[1]; p->ids[0] = p->ids[1]; p->transition = 0; }
            } else {
                if (!different) {
                    p->ids[0] = g->f25C0->ids[0];
                    p->ids[1] = g->f25C0->ids[1];
                    p->progress = g->f25C0->progress;
                } else {
                    p->ids[1] = g->f25C0->ids[1];
                    p->progress = g->f25C0->progress;
                }
            }
            { s32 l;
            for (l = 0; l < 2; l++) {
                if (p->modes[l] < 23) { p->flags[l] = 1; p->buffers[l] = D_L01_00257080 + (i * 2 + l) * 0x400; }
                else { p->flags[l] = 0; p->buffers[l] = D_L01_00254080 + (i * 2 + l) * 0x600; }
            }
            }
            func_L01_00439E10((u8 *)g->f25C0, (u8 *)p);
        }
        }
    }
}
