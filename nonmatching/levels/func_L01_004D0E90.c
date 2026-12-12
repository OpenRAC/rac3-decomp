/* k11 (2026-12-11, Opus 5.5): 201 differences at every place (247 before) with the file's line and the divs_nops
 * row `func_L01_004D0E90 2`. One do { } while (0) around loop 3's colour store gives that loop's constants
 * retail's registers (precedent rac2 src/pal/game/0034F068-menu-g8.c). Left: retail needs loop 3 to have at least
 * 66 insns when loop.c runs again (ours 59/60), together with the mult+addu form of the record address; no
 * plausible C found for both. */
/* k9/a5 retake3 (2026-12-10): 247 positional at all 34 places (was 250), file line, no divs row needed (retail's two
 * divs nops still want 'func_L01_004D0E90 2' once the rest lines up). Change: loop 1's row block without the `rec`
 * local (ITEM_004D0E90(w)->active/level/max re-taken each time), the same spelling b5 used for loop 3.
 * Findings (RTL dumps, -dG; no match):
 * (1) gcse bucket fit, made exact. For (plus reg K) PRE hashes (13258 + regno + K) % N; stack addresses at gcse
 *     time are on the soft frame pointer (reg 1), not sp (29); ASHIFT adds 12, LSHIFTRT 15. PRE reaching pseudos
 *     are numbered in bucket order and spill slots follow pseudo order. Retail's slot order fits only N = 281 in
 *     201..399 (self = r116). Ours is 261 with every spelling tried (inline ITEM, inline set-alpha helper, chained
 *     zeroing, ternary selected, e5 temp-word, C++ via -x c++: 261, regnos +1). Flags: -fno-cse-skip-blocks +6
 *     buckets, with -fno-cse-follow-jumps +8, the rest 0 (diagnostic only; the file line stays).
 * (2) The slot-word byte (retail slot 0x70) is the PRE pseudo for (lshiftrt X 24). It sorts after the 0x280
 *     bucket (245) only when X's regno is 156..190 or 437..471 (mod 281); block-scoped slot_word gives X = 399,
 *     top-level 372. Probe pz55 (55 dummy locals before a block-scoped slot_word + 20 dead pairs in loop 3, not
 *     committable) puts it at 0x70 and drops the normalized diff to 59 rows. So retail made ~40-70 more pseudos
 *     before slot_word's declaration (more verbose or inlined code), or slot_word is a top-level local after 38+
 *     others. `present` (slot 0x24) has a regno after loop 1's 0x10000 temp, so it is block-scoped.
 * (3) loop.c: the invariant threshold here is 61 (savings 1, life 1 moves when insn_count <= 61; loops are done
 *     last-first, the rerun after delete_trivially_dead_insns). Retail keeps pages + idx*4 inside loop 3, so its
 *     loop 3 had >= 62 insns at the rerun. Measured reruns: this draft 60; rac2-shaped loop 3 (below) 61; with
 *     inline ITEM 61; one dead probe 62 (stops the hoist).
 * (4) Loop 3 in rac2's shape (Slot *slot = &pages[idx]->slots[i]; rec = ITEM(item); test rec->active &&
 *     !D_001427F0[item] && rec->x84; colour written through a `w = &self->slotColors[previous]` local) gives
 *     retail's mult+addu instead of mtlo+madd: normalized 80 rows against 90, but 364 positional, so not kept.
 *     madd comes from combine's *mul_acc_si_r5900 when the addend is a rematerialised REG_EQUIV constant.
 * (5) Left under the pz55 probe: prologue order of the idx spill and swc1 $f20; entry order of the sp+C/10/14
 *     hoists; loop 1 x/y/colour store/load scheduling (sched1 treats insns after loop notes as depending on all
 *     before), bnel, the 0x20 reload; loop 2's alignment nop; loop 3 constant registers (retail 0x3C s2,
 *     0x331465B7 s3, 0x70202080 s6); the two divs nops.
 * Tried, no gain: do { } while (0) around loop 1's x/y/colour (nested loop, loop 1 grows to 153); rac2's
 * do { } while (0) on the 0x70202080 store (no effect); purge_addressof's `x = 0` (+6 insns, not where needed).
 */
/* k9/b5 retake2 (2026-12-10): 250 positional at all 34 places (was 367), file line, no divs row needed (same count
 * with it). Change: loop 3 without the `rec` local, `ITEM_004D0E90(item)->active ... ITEM_004D0E90(item)->x84`
 * (the x84 arm recomputes the ITEM address after the D_001427F0 branch, a cross-block recomputation for gcse).
 * Measured as 32 combinations of loop 3's spellings (slot local / rec local / w local / color locals) x the final
 * block's `r = ITEM(selected)` local: only rec matters with the color locals kept (250); dropping the color locals
 * gives 489-495; slot, w and r locals change nothing. Caveat: op-aligned this is 86 (full 199) where the 367 draft
 * is 75 (full 183), so the positional gain is partly layout; and b6's dead-pair probe (20 pairs at the end of loop 3,
 * 181 positional) still leaves 142 full-aligned rows, mostly first-loop scheduling and register picks
 * (sp+0x10/0x14 address stores, lui $a1/$a2, the 0x20($sp) spill of 0x1FCA8), so the gcse table is not the only
 * open issue. The probe on top of this draft gives 334-489 (it also adds two early pseudos). */
/* func_L01_004D0E90 (k9 b6, 2026-12-10): 367 diffs at all 34 places (was 378 without the divs row), file line.
 * Change: loop 3 indexes a local `pages = D_L01_001DFD68` (declared with the other locals). With &D already in a
 * pseudo the plus (idx*4 + pages) is a lone savings-1 movable that loop.c finds "not desirable", so it stays in
 * the loop as retail's lw 0x58 / lui+addiu / addu (the &D constant rematerialises there).
 * Findings (diagnostic probes only, NOT committable): (1) the gcse hash theory below is confirmed. Adding
 * ~40 dead loop-carried insns (`d1 = d2 + k; d2 = d1 ^ i;` x20, which survive to gcse and die in flow) at the end
 * of loop 3's body gives the 281-bucket table, and then every PRE spill slot from 0x24 to 0x74 lands where
 * retail has it (`selected` moves to $fp, the selection block matches retail's beqz/nop/b/lw $fp). Only the
 * slot_word byte stays at 0x68 (retail 0x70). That probe + pages = 181 diffs (aligned ~165). The same probe in
 * loop 1 gives 182-244 and in loop 2 375, so the missing source sits in or after loop 3, or is position-neutral.
 * (2) Not the extra insns: ITEM as an inline function, a set-alpha inline helper (copies die in cse1, table
 * stays 261), -x c++ -g -fno-exceptions (261), rac2's do { } while (0) on 0x70202080 (worse under the probe),
 * slot_word as bytes[3] (worse). gcse runs one PRE pass (the second SET table is the final cprop), so the
 * extra ~40 insns must exist before PRE pass 1 and be gone by the end: cross-block redundancy PRE removes,
 * copies cprop kills, or code behind a flag only gcse's final cprop folds. Not found.
 * Earlier header (w12h) follows.
 */
/* func_L01_004D0E90 (w12h, 2026-12-02): 380 diffs at all 34 places (was 498), file line, divs row 'func_L01_004D0E90 2'.
 * Rewritten after rac2's same HUD function (src/pal/game/0034F068-menu-g8.c update_item_status_hud_pal): Hud struct
 * fields, ITEM() macro, separate block-scoped loop counters (loop 1 i spilled, loop 3 i in s1 as retail), rac2's
 * enabled/capacity test, rows re-taken with rec = ITEM(w) (keeps the table base in s7: no madd), alpha as
 * bytes[3] (gives retail's s4 -> s3 copy before the reversed loop), rac2 float clamps in retail's compare order.
 * Frame 0xE0 and float tail now match. Left: (1) gcse expression table: retail's spill-slot order fits
 * (13258 + regno + off) % 281 exactly (obj = r116), this draft has 261, so retail had ~40 more real insns at gcse
 * time (max_cuid 560-563 vs 520-523): the original source is more verbose somewhere; not found. (2) loop 3: loop.c
 * hoists &D_L01_001DFD68[idx] (plus) and, in the rerun, 0x1C so i*0x1C is strength-reduced; retail keeps both in
 * the loop (likely the same missing RTL: rerun N must exceed the threshold ~63-65, here 60). The hoisted plus takes
 * fp, so `selected` spills (retail: fp). Tried: rac2's do { } while (0) on 0x70202080 (383, loop is phony),
 * ITEM inline function (same), list/slot spellings, prev spellings, shared i (all 380), slot_word as byte (433). */
#include "common.h"

/* localdecomp:start func_L01_004D0E90 */
typedef union { u32 word; u8 bytes[4]; } Color_004D0E90;
typedef struct { s32 name; u8 pad4[0x14]; s32 weapon; } Slot_004D0E90;
typedef struct { Slot_004D0E90 *slots; } List_004D0E90;
typedef struct {
    u8 active;
    u8 level;
    u8 pad2[0x66];
    s32 max;
    u8 pad6C[0x18];
    u16 x84;
    u8 pad86[0x6A];
} Weapon_004D0E90;
typedef struct { u8 data[0x3C]; } W3C_004D0E90;
typedef struct { u8 data[0x30]; } W30_004D0E90;
typedef struct { u8 data[0x88]; } W88_004D0E90;
typedef struct {
    u8 pad0[0x78];
    u8 ammoBar[0x58];
    u8 ammoIcon[0x40];
    u8 selectedIcon[0x134];
    u8 background[0x3C];
    u8 alphaSource[0x3C];
    W3C_004D0E90 slotColors[8];
    u8 pad49C[0x12C];
    W30_004D0E90 left;
    W30_004D0E90 right;
    u8 prompt[0x3C];
    W30_004D0E90 slots[8];
    u8 pad7E4[4];
    W88_004D0E90 hideWidgets[6];
    u8 padB18[0x20];
    s32 hideTimer;
    s32 hidden;
    u8 selectionMode;
    u8 padB41[3];
    s32 selected;
    u8 padB48[4];
    s32 alternateBolts;
} Hud_004D0E90;
extern List_004D0E90 *D_L01_001DFD68[];
extern u8 D_001439F4[];
extern u8 *D_L01_001D67C8[];
extern Weapon_004D0E90 D_L01_002C5600[];
extern u8 D_001425C0[];
extern s32 D_00142DE0[];
extern s32 D_001427F0[];
extern f32 D_L01_001DB718;
__asm__(".extern D_L01_001DB718, 4");
#define ITEM_004D0E90(n) (&D_L01_002C5600[D_001425C0[n]])

void func_L01_004D0E90(Hud_004D0E90 *self, s32 idx) {
    extern s32 func_L01_004526F8(void);
    extern void func_003AAF00(void *, s32);
    extern Color_004D0E90 *func_L01_004CC758(void *);
    extern void func_003AB988(void *, s32, s32);
    extern u8 *func_L01_004D25D0(u8 *, s32);
    extern void func_L01_004CD880(s32, s32 *, s32 *, s32 *);
    extern void func_003AB530(void *, s32, s32);
    extern void func_003ABBE0(void *, s32);
    extern void func_003ABBE8(void *, s32);
    extern s32 func_L01_00418DE0(s32, s32);
    extern s32 func_00396690(void);
    extern void func_L01_004CF498(void *, s32);
    extern void func_003AD590(void *, s32);
    extern void func_L01_004CF3A0(void *);
    extern f32 *func_003AB390(void *);
    s32 x, y, color;
    s32 sel_x, sel_y, sel_color;
    s32 previous, item;
    u32 limit;
    W3C_004D0E90 *widget;
    f32 scale, width;
    u32 slot_word;
    List_004D0E90 **pages = D_L01_001DFD68;

    self->alternateBolts = func_L01_004526F8();
    if (D_L01_001DFD68[0]) {
        int i;
        if (!D_001439F4[0]) {
            func_003AAF00(&self->left, 1);
            func_003AAF00(&self->right, 0);
        } else {
            func_003AAF00(&self->left, 0);
            func_003AAF00(&self->right, 1);
        }
        for (i = 0; i < 8; i++) {
            if (!D_L01_001DFD68[0]->slots[i].name)
                func_003AAF00(&self->slots[i], 0);
            else {
                func_003AAF00(&self->slots[i], 1);
                func_003AB988(&self->slots[i], D_L01_001DFD68[0]->slots[i].name, 0);
            }
            widget = (W3C_004D0E90 *)func_L01_004D25D0(D_L01_001D67C8[0] + 0x1FCA8, 0) + i;
            func_003AAF00(widget, 0);
            x = 0; y = 0; color = 0;
            func_L01_004CD880(D_L01_001DFD68[0]->slots[i].weapon, &x, &y, &color);
            widget = (W3C_004D0E90 *)func_L01_004D25D0(D_L01_001D67C8[0] + 0x1FCA8, 0) + i;
            func_003AAF00(widget, 1);
            func_003AB530(widget, x, y);
            func_003ABBE0(widget, 100);
            func_003ABBE8(widget, 100);
            {
                s32 w = D_L01_001DFD68[0]->slots[i].weapon;
                if (ITEM_004D0E90(w)->active) {
                    s32 level = ITEM_004D0E90(w)->level;
                    s32 enabled = level != 0;
                    s32 capacity = ITEM_004D0E90(w)->max;
                    if (capacity || enabled) {
                        s32 saved = 0;
                        if (level) {
                            func_L01_00418DE0(w, level - 1);
                            saved = ITEM_004D0E90(w)->max;
                            func_L01_00418DE0(w, level);
                        }
                        func_003ABBE0(widget, ITEM_004D0E90(w)->max - saved);
                        if (ITEM_004D0E90(w)->max > 0)
                            func_003ABBE8(widget, (D_00142DE0[w] >> 5) - saved);
                    }
                }
            }
        }
    }
    {
    s32 selected, present;
    if (self->selectionMode) selected = self->selected;
    else selected = func_00396690();
    sel_x = 0; sel_y = 0; sel_color = 0;
    present = ITEM_004D0E90(selected)->active;
    func_L01_004CD880(selected, &sel_x, &sel_y, &sel_color);
    func_L01_004CC758(self->selectedIcon)->word = sel_color;
    func_L01_004CF498(&self->hideWidgets[0], 1);
    func_L01_004CF498(&self->hideWidgets[1], 1);
    func_L01_004CF498(&self->hideWidgets[2], 1);
    func_L01_004CF498(&self->hideWidgets[3], 1);
    func_L01_004CF498(&self->hideWidgets[4], 1);
    {
        u32 w = func_L01_004CC758(&self->slots[0])->bytes[3];
        {
            int i;
            for (i = 1; i < 8; i++) {
                Color_004D0E90 *c = func_L01_004CC758(&self->slots[i]);
                c->word = (c->word & 0xFFFFFF) | (w << 24);
            }
        }
        {
            Color_004D0E90 *c = func_L01_004CC758(&self->left);
            c->word = (c->word & 0xFFFFFF) | (w << 24);
        }
        {
            Color_004D0E90 *c = func_L01_004CC758(&self->right);
            c->word = (c->word & 0xFFFFFF) | (w << 24);
        }
    }
    func_L01_004CF498(&self->hideWidgets[5], 1);
    slot_word = func_L01_004CC758(&self->slotColors[0])->word;
    {
        int i;
        for (i = 0; i < 8; i++) {
            previous = i - 1;
            if (previous < 0) previous = 7;
            if (pages[idx] && pages[idx]->slots[i].name) {
                item = pages[idx]->slots[i].weapon;
                if (ITEM_004D0E90(item)->active && !D_001427F0[item] && ITEM_004D0E90(item)->x84) {
                    u32 color = 0x70202080;
                    func_L01_004CC758(&self->slotColors[previous])->word = color;
                } else {
                    /* do { } while (0) group as rac2 src/pal/game/0034F068-menu-g8.c: register order of the colour constants */
                    do { u32 color = 0x331465B7;
                    func_L01_004CC758(&self->slotColors[previous])->word = color; } while (0);
                }
            }
            {
                Color_004D0E90 *c = func_L01_004CC758(&self->slotColors[previous]);
                c->word = (c->word & 0xFFFFFF) | ((slot_word >> 24) << 24);
            }
        }
    }
    {
        Color_004D0E90 *c = func_L01_004CC758(self->background);
        c->word = (c->word & 0xFFFFFF) | ((slot_word >> 24) << 24);
    }
    {
        u32 prompt_alpha = func_L01_004CC758(self->alphaSource)->word & 0xFF000000;
        {
            Color_004D0E90 *c = func_L01_004CC758(self->prompt);
            c->word = (c->word & 0xFFFFFF) | prompt_alpha;
        }
    }
    {
        u32 alpha, alpha_2;
        alpha = func_L01_004CC758(self->ammoIcon)->word & 0xFF000000;
        alpha_2 = func_L01_004CC758(self->selectedIcon)->word & 0xFF000000;
        limit = func_L01_004CC758(self)->word & 0xFF000000;
        if (limit < alpha) alpha = limit;
        {
            Color_004D0E90 *c = func_L01_004CC758(self->ammoIcon);
            if (limit < alpha_2) alpha_2 = limit;
            c->word = (c->word & 0xFFFFFF) | alpha;
        }
        {
            Color_004D0E90 *c = func_L01_004CC758(self->selectedIcon);
            c->word = (c->word & 0xFFFFFF) | alpha_2;
        }
    }
    if (self->hideTimer && --self->hideTimer == 0 && self->hidden != 1) {
        self->hidden = 1;
        func_003AAF00(self->prompt, 0);
        func_003AD590(&self->hideWidgets[0], -1);
        func_003AD590(&self->hideWidgets[1], -1);
        func_003AD590(&self->hideWidgets[2], -1);
        func_003AD590(&self->hideWidgets[3], -1);
        func_003AD590(&self->hideWidgets[4], -1);
        func_003AD590(&self->hideWidgets[5], -1);
        func_L01_004CF3A0(&self->hideWidgets[0]);
        func_L01_004CF3A0(&self->hideWidgets[1]);
        func_L01_004CF3A0(&self->hideWidgets[2]);
        func_L01_004CF3A0(&self->hideWidgets[3]);
        func_L01_004CF3A0(&self->hideWidgets[4]);
        func_L01_004CF3A0(&self->hideWidgets[5]);
    }
    if (selected && present) {
        if (ITEM_004D0E90(selected)->max > 0) {
            width = (f32)(D_00142DE0[selected] >> 5) / (f32)ITEM_004D0E90(selected)->max;
            scale = D_L01_001DB718 * (0.5f - width * 0.5f);
            width *= 30.0f;
            scale = scale < 1.0f ? 1.0f : scale;
            width *= scale;
            width = width > 30.0f ? 30.0f : width;
        } else width = 30.0f;
        *func_003AB390(self->ammoBar) = width;
    }
    }
}
/* localdecomp:end func_L01_004D0E90 */
