/* k11 (2026-12-11, Opus 5.5): 116 differences at all 15 places (270 before) with the file's line. Two do { } while
 * (0) in loop 2 (precedent rac2 src/game/0034CEA0-menu-g8.c), the `.extern D_L39_00242A50, 16` hint and .sdata on
 * D_L39_0024BD48. In the file it must come before func_L39_006068A0's block, which declares func_L39_0061BF38 and
 * D_L39_0024BD48 with other types. Left: 56 spill-slot rows from gcse's hash table size (max_cuid 630 here;
 * retail's slot order fits about 704, so about 72 more insns at gcse time) and about 60 others. */
/* k9 b12 retake4 (2026-12-10): 282 -> 270 (level 39; 173 -> 164 rows of a macro-normalised difflib alignment).
 * Change: loop 2's flag test written directly, `if (id > 0 && D_L39_0049C890[id].b8 != 0)` (no `f` local), with the
 * h1E test re-reading (*D_L39_0024BD48[pl])[k].id as retail does after the call. Measured all 64 combinations of six
 * loop-2 spellings (slot pointer, id local, pp local, f local, re-read id in the h1E test, rac2's
 * `prev = k; prev--; if (prev < 0) prev = 7;`): this is the only one below 282; the rac2 prev form is retail's exact
 * code there but costs 30-60 positional rows in every combination.
 * Allocation numbers (-dl/-dg): pl = reg 117, 14 refs / 465 insns -> 3*14/465 = 0.090; p = reg 118, 7 / 200 -> 0.070,
 * with loop.c's two hoisted loop-2 constants (regs 518 0.085, 420 0.084) in between. Retail gives p $s6 and pl $s7,
 * i.e. p first: p needs one more ref (8 -> 0.12) or pl <= 10 refs. Retail's loop 2 has no hoisted constants (0x1C,
 * 0x3C, 0xD1, D_L39_0049C890 rebuilt in the loop; k+1 computed at the top; (slotWord >> 24) spilled at 0x74), which
 * also removes regs 518/420 from global's list; so the loop.c threshold for loop 2 (a bigger body at loop time, cf.
 * the gcse table note below) is the first thing to move. */
/* k9 b2 retake3 (2026-12-10): still 282 (all 15 places, file line). Pass research, for the next holder:
 *  - rac2's twin func_0034CEA0 (src/game/0034CEA0-menu-g8.c, UpdateItemStatusHud) only matches with eleven
 *    per-unit compiler rules (rac2 docs/build/compiler-notes.md "Eleven rules of func_0034CEA0"), among them
 *    fitted PRE hash offsets/table size (-frac2-gcse-hash-fp-54/-parm-85/-415) and
 *    -frac2-equiv-const-keep-length (update_equiv_regs not doubling a constant pseudo's live length), and is a
 *    FAKEMATCH unit. The spill-slot rows here are the same PRE bucket-order symptom, so stock SN cc1 may not
 *    reach retail's order from any C: treat item 1 below as possibly toolchain work, not spelling.
 *  - Dead-insn probe (diagnostic only, never commit): +20..+48 loop-carried dead pairs in loop 1 move the
 *    table from 313 towards retail's ~352 buckets but only take 282 -> 262 (slot rows 92 -> 72); in loop 2 or
 *    the colour loop they perturb loop.c and give 333-370. So the table size alone does not decide it.
 *  - Retail's loop 2 looks untouched by loop.c: 0x1C/0x3C reloaded in the loop, k*0x1C by mult each time,
 *    0xFFFFFF and (slotWord >> 24) << 24 computed in the loop's last block and reused after it, only
 *    &D_L39_0024BD48[pl] ($fp) outside (PRE can hoist that one; constants are not gcse expressions). Here
 *    loop.c pass 1 moves five invariants (regs 420/429/450/512/518; the loop is 187 real insns and the
 *    threshold test passes with T >= 5), so retail's loop 2 was not a loop.c loop at all (multiple entry
 *    points, or not a syntactic loop). Written as `k = 0; loop2: ... if (++k < 8) goto loop2;` (experiment
 *    only; a goto loop has no precedent) the loop-2 code takes retail's shape (constants and srl in the
 *    loop, 0x74 spill) but the whole function goes to 344. -fno-thread-jumps and -fno-gcse on the line
 *    leave 282 unchanged; -fno-rerun-loop-opt 318, -fno-strength-reduce 339 (diagnostics only).
 */
/* func_L39_00605EF8 -- k9 a3 redraft (2026-12-10): 282 diff at all 15 places under the file's line
 * (-O2 -G8 -fopt-stack -mno-check-zero-division @ps2as); the w6c draft it replaces was 501.
 * Shape is rac2's UpdateItemStatusHud (rac2 src/game/0034CEA0-menu-g8.c, without its FAKEMATCH sites):
 * H_00605EF8 is the HUD object, slots[] at 0x664 (0x30), slotColors[] at 0x2BC (0x3C), hide[] at 0x7E8 (0x88).
 * What closed diffs (501 -> 282):
 *  - struct HUD with array members (`&self->slots[i]`): retail's `mult; addiu 0x664; addu self` order.
 *  - a separate counter per loop (i, j, k): with one shared `i`, loop.c strength-reduces loop 1, retail does not.
 *  - the decode helpers take `Enc *` (`u8 *q = &e->key`), as matched func_L39_005DAEB8: retail's
 *    `lbu; bnel; lbu` reload of the key and the zero path laid out first; no outer `if (*q)` test.
 *  - the clamp is `if (v >= 4) v = 3;` (slti/movz), `sel` reuses the 0x478 variable (movz $s0).
 *  - a block-local `s32 *c` per colour update (retail uses $v0 directly, no `move $a2, $v0`).
 *  - `hi`/`col` declared in a block after loop 1: retail's spill slots 0x28 (&D[pl]), 0x2C (hi), 0x30 (col)
 *    are in pseudo order, so both are block-scoped variables created after loop 1's temporaries.
 *  - loop 2's `if (k == 0) prev = 7;` keeps a jump in the loop at loop.c time, so `(hi >> 24)` is no longer
 *    hoisted (retail computes it in the loop and spills it at 0x74). Retail's own code tests prev
 *    (`slt -1, prev; movz prev, 7`); `if (prev < 0) prev = 7;` gives that exact code but 333 diff.
 * Still different:
 *  1. gcse's hash table is bigger in retail: the order of the obj+N spill slots (0x34..0x6C) fits a table of
 *     351-353 buckets for retail, 313-314 here (brute-forced over (C + N) mod S). gcse sizes it from max_cuid,
 *     so retail's function has roughly 70-150 more RTL insns at gcse time than this draft, with the same final
 *     code. Find that source (dead or later-merged code, a bigger helper) and most slot rows follow.
 *  2. loop 2: loop.c still hoists 0x1C, 0x3C, D_L39_0049C890 (+0x1E folded into the h1E load) out of loop 2,
 *     retail hoists only &D_L39_0024BD48[pl] ($fp). Consistent with (1): a bigger loop body at loop.c time.
 *  3. pl in $s6 and p in $s7 (retail the reverse): pl's priority (14 refs over 465 insns) beats p's (7/200);
 *     one more use of p would flip it.
 *  4. Colour loop: retail `sll $s3; move $s4, $s3`, here `sll $s4; move $s3, $s4` (alpha2 vs the loop copy).
 * Contract for landing: this block comes before func_L39_006068A0's, which declares func_L39_0061BF38 as
 * returning P_006068A0 * and D_L39_0024BD48 as R_006068A0 **[]; hoist one set of those declarations.
 * Check: ~/RACSwarm/k9/ck1.sh with this file as the snippet. */
#include "common.h"
typedef struct { s32 w0; u8 pad4[0x14]; s32 id; } R_00605EF8;
typedef struct { u8 key; } Enc_00605EF8;
typedef struct { u8 pad[0x478]; s32 w478; u8 pad47C[0x1A41 - 0x47C]; Enc_00605EF8 h1A41; u8 pad1A42[0x10]; Enc_00605EF8 h1A52[0x10]; Enc_00605EF8 h1A62[0x10]; u8 pad1A72[0x2544 - 0x1A72]; s32 idx; } P_00605EF8;
/* D_L39_0049C890's 0x80-byte record: the f32 at 0x34 is the siblings' (Ent_00522328, Tab_0051F740,
 * Ent_0051E370), so the record is 4-aligned; expr.c then keeps the h1E offset in the load
 * (`lh 0x1e(reg)` as retail) instead of folding it into the table address (-0x3752). */
typedef struct { u8 pad0[8]; u8 b8; u8 pad9[0x15]; s16 h1E; u8 pad20[1]; s8 b21; u8 pad22[0x34 - 0x22]; f32 f34; u8 pad38[0x80 - 0x38]; } E_00605EF8;
typedef union { u8 b[8]; u32 w[2]; u16 h[4]; } Buf_00605EF8;
typedef struct { u8 d[0x30]; } W30_00605EF8;
typedef struct { u8 d[0x3C]; } W3C_00605EF8;
typedef struct { u8 d[0x88]; } W88_00605EF8;
typedef struct {
    u8 limit[0xD0];
    u8 ammoIcon[0x40];
    u8 selectedIcon[0x134];
    u8 background[0x3C];
    u8 alphaSource[0x3C];
    W3C_00605EF8 slotColors[8];
    u8 pad49C[0x5C8 - 0x49C];
    W30_00605EF8 w5C8;
    W30_00605EF8 w5F8;
    u8 prompt[0x3C];
    W30_00605EF8 slots[8];
    u8 pad7E4[4];
    W88_00605EF8 hide[6];
    u8 padB18[0xB38 - 0xB18];
    s32 hideTimer;
    s32 hidden;
    u8 selectionMode;
    u8 padB41[3];
    s32 selected;
} H_00605EF8;
extern P_00605EF8 *func_L39_0061BF38(s32);
extern R_00605EF8 **D_L39_0024BD48[] __attribute__((section(".sdata")));
extern E_00605EF8 D_L39_0049C890[];
typedef struct { u8 pad[0xA4]; u8 bA4[4]; } G_00605EF8;
extern G_00605EF8 D_001A5810;
extern u8 D_L39_0049C340[];
extern u8 D_L39_00483A00[];
extern u8 *D_L39_00242A50;
__asm__(".extern D_L39_00242A50, 16");
extern s32 *func_L39_006010E0(void *);
extern void func_L39_00602258(s32, s32, u32 *, u32 *, u32 *);
extern s32 func_L39_00648AE0(P_00605EF8 *, s32);
extern void func_003AAF00(void *, s32);
extern void func_003AB988(void *, s32, s32);
extern void func_003AB530(void *, s32, s32);
extern void func_003ABBE0(void *, s32);
extern void func_003ABBE8(void *, s32);
extern void func_L01_004CF3A0(void *);
extern void func_003AD590(void *, s32);
extern void func_L01_004CF498(void *, s32);
extern u8 *func_L01_004D25D0(u8 *, s32);

static __inline__ s16 DecB_00605EF8(Enc_00605EF8 *e) {
    Buf_00605EF8 buf;
    u8 *q = &e->key;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 24; i += 3) {
        s32 j = m + ((k + i) & 7) * 129;
        *d++ = D_L39_0049C340[j];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.h[2];
}

static __inline__ s16 Dec2_00605EF8(Enc_00605EF8 *e) {
    Buf_00605EF8 buf;
    u8 *q = &e->key;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 24; i += 3) {
        s32 j = ((k + i) & 7) * 209 + m;
        *d++ = D_L39_00483A00[j];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.h[2];
}

void func_L39_00605EF8(H_00605EF8 *self, s32 pl) {
    P_00605EF8 *p;
    s32 i;
    s32 prev;
    u32 c0, c1, c2;
    u32 w;
    u32 limit;
    u32 slotAlpha;
    s32 sel;
    E_00605EF8 *e;
    W3C_00605EF8 *widget;

    p = func_L39_0061BF38(pl);
    if (D_L39_0024BD48[pl] != 0 && p != 0) {
        if (D_001A5810.bA4[p->idx] == 0) {
            func_003AAF00(&self->w5C8, 1);
            func_003AAF00(&self->w5F8, 0);
        } else {
            func_003AAF00(&self->w5C8, 0);
            func_003AAF00(&self->w5F8, 1);
        }
        for (i = 0; i < 8; i++) {
            if ((*D_L39_0024BD48[pl])[i].w0 == 0) {
                func_003AAF00(&self->slots[i], 0);
            } else {
                func_003AAF00(&self->slots[i], 1);
                func_003AB988(&self->slots[i], (*D_L39_0024BD48[pl])[i].w0, 0);
            }
            func_003AAF00((W3C_00605EF8 *)func_L01_004D25D0(D_L39_00242A50 + 0x1FCA8, pl) + i, 0);
            if ((*D_L39_0024BD48[pl])[i].id > 0) {
                u32 x = 0, y = 0, color = 0;
                func_L39_00602258(pl, (*D_L39_0024BD48[pl])[i].id, &x, &y, &color);
                {
                    s32 *c = func_L39_006010E0(&self->slots[i]);
                    *c = (*c & 0xFF000000) | (color & 0xFFFFFF);
                }
                widget = (W3C_00605EF8 *)func_L01_004D25D0(D_L39_00242A50 + 0x1FCA8, pl) + i;
                func_003AAF00(widget, 1);
                func_003AB530(widget, x, y);
                func_003ABBE0(widget, 100);
                func_003ABBE8(widget, 100);
                if (D_L39_0049C890[(*D_L39_0024BD48[pl])[i].id].b8 != 0) {
                    s16 v;
                    func_003ABBE0(widget, 5);
                    v = DecB_00605EF8(&p->h1A62[(*D_L39_0024BD48[pl])[i].id]);
                    if (v >= 4) {
                        v = 3;
                    }
                    func_003ABBE8(widget, v);
                }
            }
        }
    }
    sel = p->w478;
    if (func_L39_00648AE0(p, sel) != 0) {
        e = &D_L39_0049C890[D_L39_0049C890[sel].b21];
    } else {
        e = &D_L39_0049C890[sel];
    }
    if (e->h1E == 0) {
        sel = 0;
    }
    if (self->selectionMode != 0) {
        sel = self->selected;
    }
    c0 = 0;
    c1 = 0;
    c2 = 0;
    func_L39_00602258(pl, sel, &c0, &c1, &c2);
    *func_L39_006010E0(self->selectedIcon) = c2;
    func_L01_004CF498(&self->hide[0], 1);
    func_L01_004CF498(&self->hide[1], 1);
    func_L01_004CF498(&self->hide[2], 1);
    func_L01_004CF498(&self->hide[3], 1);
    func_L01_004CF498(&self->hide[4], 1);
    w = *func_L39_006010E0(&self->slots[0]);
    slotAlpha = (w >> 24) << 24;
    {
    s32 j;
    for (j = 1; j < 8; j++) {
        {
            s32 *c = func_L39_006010E0(&self->slots[j]);
            *c = (*c & 0xFFFFFF) | slotAlpha;
        }
    }
    }
    {
    u32 slotWord;
    u32 col;

    {
        s32 *c = func_L39_006010E0(&self->w5C8);
        *c = (*c & 0xFFFFFF) | slotAlpha;
    }
    col = 0x331465B7;
    {
        s32 *c = func_L39_006010E0(&self->w5F8);
        *c = (*c & 0xFFFFFF) | slotAlpha;
    }
    func_L01_004CF498(&self->hide[5], 1);
    slotWord = *func_L39_006010E0(&self->slotColors[0]) & 0xFF000000;
    {
    s32 k;
    for (k = 0; k < 8; k++) {
        /* FAKEMATCH: do { } while (0) adds loop notes, so flow counts k's and prev's refs one loop level
         * deeper (k: 13 -> 14 weighted refs, global priority 0.1875 -> 0.2039); global then takes k before
         * the colour loop's copy of slotAlpha (precedent: rac2's twin src/game/0034CEA0-menu-g8.c, same
         * loop, same pass). 188 -> 149 together with the do-while below. k11: still needed with the
         * colour loop reading slotAlpha (prev 16 -> 20 refs; global orders loop 1's temporaries as retail),
         * without it 161 instead of 116. */
        do {
            prev = k - 1;
            if (prev < 0) {
                prev = 7;
            }
        } while (0);
        if (D_L39_0024BD48[pl] != 0 && (*D_L39_0024BD48[pl])[k].w0 != 0) {
            P_00605EF8 *pp;
            s32 id;
            s32 f;
            /* FAKEMATCH: do { } while (0) adds loop notes, so flow counts the id read's use of
             * &D_L39_0024BD48[pl] one loop level deeper (7 -> 8 weighted refs, global priority 0.083 -> 0.143);
             * global then gives it a callee-saved register before loop.c's hoisted 0x3C, which reload
             * rematerialises as retail does (precedent: rac2's twin src/game/0034CEA0-menu-g8.c). 351 -> 188.
             * k11: without it 317 instead of 116. */
            do {
                pp = func_L39_0061BF38(pl);
                f = 0;
                id = (*D_L39_0024BD48[pl])[k].id;
            } while (0);
            if (id > 0 && D_L39_0049C890[id].b8 != 0) {
                f = 1;
            }
            if (f) {
                if (Dec2_00605EF8(&pp->h1A52[id]) == 0 && D_L39_0049C890[(*D_L39_0024BD48[pl])[k].id].h1E != 0) {
                    *func_L39_006010E0(&self->slotColors[prev]) = 0x70202080;
                } else {
                    *func_L39_006010E0(&self->slotColors[prev]) = col;
                }
                Dec2_00605EF8(&pp->h1A41);
            } else {
                *func_L39_006010E0(&self->slotColors[prev]) = col;
            }
        }
        {
            s32 *c = func_L39_006010E0(&self->slotColors[prev]);
            *c = (*c & 0xFFFFFF) | ((slotWord >> 24) << 24);
        }
    }
    }
    {
        s32 *c = func_L39_006010E0(self->background);
        *c = (*c & 0xFFFFFF) | ((slotWord >> 24) << 24);
    }
    {
        u32 promptAlpha = *func_L39_006010E0(self->alphaSource) & 0xFF000000;
        {
            s32 *c = func_L39_006010E0(self->prompt);
            *c = (*c & 0xFFFFFF) | promptAlpha;
        }
    }
    {
        u32 alpha, alpha2;
        alpha = *func_L39_006010E0(self->ammoIcon) & 0xFF000000;
        alpha2 = *func_L39_006010E0(self->selectedIcon) & 0xFF000000;
        limit = *func_L39_006010E0(self) & 0xFF000000;
        if (limit < alpha) {
            alpha = limit;
        }
        {
            s32 *c = func_L39_006010E0(self->ammoIcon);
            if (limit < alpha2) {
                alpha2 = limit;
            }
            *c = (*c & 0xFFFFFF) | alpha;
        }
        {
            s32 *c = func_L39_006010E0(self->selectedIcon);
            *c = (*c & 0xFFFFFF) | alpha2;
        }
    }
    if (self->hideTimer != 0 && --self->hideTimer == 0 && self->hidden != 1) {
        self->hidden = 1;
        func_003AAF00(self->prompt, 0);
        func_003AD590(&self->hide[0], -1);
        func_003AD590(&self->hide[1], -1);
        func_003AD590(&self->hide[2], -1);
        func_003AD590(&self->hide[3], -1);
        func_003AD590(&self->hide[4], -1);
        func_003AD590(&self->hide[5], -1);
        func_L01_004CF3A0(&self->hide[0]);
        func_L01_004CF3A0(&self->hide[1]);
        func_L01_004CF3A0(&self->hide[2]);
        func_L01_004CF3A0(&self->hide[3]);
        func_L01_004CF3A0(&self->hide[4]);
        func_L01_004CF3A0(&self->hide[5]);
    }
    }
}
