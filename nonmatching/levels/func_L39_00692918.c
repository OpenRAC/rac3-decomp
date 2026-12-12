/* k11 (2026-12-11, Opus 5.5): MATCH at level 39 with the file's line, only with a dead initialiser that reads
 * memory retail never reads: `s32 count = (net->unk4E8 != 0) ? net->unk4F0 : 0;`. Its load reserves $v0 in local-
 * alloc (so D_L39_0024D760 gets $v1) and its branch label splits the head into two sched2 blocks. The honesty
 * review rejected it (a register pin and a scheduling barrier; the cited dead initialisers do something else).
 * Without it: 6. */
/* k9 a4 (2026-12-10, eighth shift): still 6. The Mac permuter's best (output-2-192, "2" in its units) is 63 under
 * ck1: it wraps the first block's state update in `if (D_L39_0024D760) { X } else { X }` with the same X in both
 * arms (a duplicated call; cross-jumping merges the arms, so no test is left) plus a `new_var = this` alias (no
 * effect). What it shows is the same as the split-g form above (68): with D_L39_0024D760's value kept live past
 * the barrier, the ->f38 load lands in the bne delay slot and D goes to $v1, so the head matches retail through
 * 0x6929a8, but the join label at 0x6929ac (4 mod 8) is the first label after the do-while's LOOP_BEG and gets
 * `.p2align 3`, one nop. Without the do-while the permuter form is 11. SN cc1 rejects -falign-loops/-labels=N,
 * so no file flag turns the loop alignment off. A match needs a barrier that is not a loop note.
 */
/* c8 (2026-12-07): 6 diff (was 11) with an empty `do { } while (0);` right after the declarations, as a scheduler
 * barrier (rac2 src/core/00124568.c cd_shutdown's construct). It gives retail's whole save order (sd s2, sd s1,
 * move s2, sd s3..ra, sd s0, lbu s1, li 1). Left: D_L39_0024D760 in $v0 (retail $v1) and the ->f38 load before the
 * barrier (retail: in the bne delay slot). Splitting them (`g = D_L39_0024D760;` in the declarations, then the
 * barrier, then `net = g->f38;`) gives retail's order and slot, but the join label after the first block then gets
 * `.p2align 3`, one nop that shifts the rest (68): gcc 2.95's shorten_branches gives LOOP_ALIGN to the first label
 * after any NOTE_INSN_LOOP_BEG, even past its LOOP_END (-dR/-dd dumps: the notes stay in order), so every empty
 * do/while aligns the next label (x1 too, where it costs no nop). Retail's label is not aligned, so retail's
 * barrier here was not a loop. The net load inside the
 * do (y2) or after an empty do (y4): 6. File-level flags on the old draft (20 of them, -fno-schedule-insns,
 * -fno-gcse, -fno-sched-spec ...): 11 or worse. */
/* w15m (2026-12-03, nobetter): 11 stays; it needs the `id` local reused in the second refresh block (id = net->unk4EC; this->unk2A8 = id;), which matches the id temp of matched sibling func_L39_00692F20; without it 13 (v0 instead of v1 for that copy). Prologue: retail schedules as if a scheduling barrier sits between the D_L39_0024D760 load and lbu 0x2ac: an empty asm volatile after the declarations (banned, test only) gives retail sd order exactly (6 diff left: D in v0, net load before the barrier); wrapping the body in do{}while(0) (loop notes flush sched deps) with net = o->f38 inside gives the same sd order (98 diff, banned). No honest construct found: unused label (deleted, 11), static inline helper for block 1 (182), flag lines -mno-split-addresses/@ps2as/-fno-sched-interblock/vu0 (11), no -fopt-stack (30), volatile unk2AC (95). */
/* w2 (2026-12-02): 11 diff, prologue schedule only. sched2: the swap comes from sd $s1 (p4) against sd $s0 (p5); sd $s1 gets the anti dependence on lbu $s1. Retail behaves as if sd $s0 were the low one and `li $v0,1` not ready at cycle 2. */
/* r2d (2026-11-30): sched2 block 0: every sd has p=5 except sd $s1 (p=4, its only successor is the lbu that sets $s1), and li $v0,1 (p=2) is ready at t=1; retail needs sd $s1 ahead and the li late. Tried the net load as a statement after the declarations (11) and unk2AD = unk2AC for the stored 1 (81). */
/* w2b (2026-11-30, nobetter): 11 stays. Tried net loaded in each path from D_L39_0024D760->f38 (200) and from a local copy of D_L39_0024D760 (78). */
/* Wave 13 (r21, 2026-11-28) replaces the earlier draft of this function (k6 Opus near miss (2026-11-26)). */
/* PAL near miss (wave 13 r21, 2026-11-28): 11 differences (build/codex/wave10/p10/check.py, level 39, the file's flags), down from the k6 draft's 13. Changed against the draft: the state byte is tested directly (this->unk2AD = 1, as the matched sibling func_L39_00692C38 does; same code as the draft's i local), and one local id carries net->unk4EC through the second refresh block and the following compare/store (this->unk2A8 = id), which gives retail's v1 for that copy. Left: only the prologue schedule (retail: sd s2, sd s1, move s2, sd s3..ra, sd s0, lbu s1, li v0 1; ours: li 1 hoisted to the second slot, sd s0 second and sd s1 last). Block 0's insns, their order after sched1 and their dependencies are the same as in the sibling, whose retail schedules like ours; tried: state read into a local (also as the loop counter), state read before net, a flat && condition for the first block, a temporary for the first copy. */
#include "common.h"
/* localdecomp:start func_L39_00692918 */
__asm__(".extern D_L39_0024D760, 16");

typedef struct {
    /* 0x000 */ u8 pad0[0x1C];
    /* 0x01C */ s32 unk1C;
    /* 0x020 */ s32 unk20;
    /* 0x024 */ u8 pad24[0x19C];
    /* 0x1C0 */ s32 unk1C0;
} Item_00692918;

typedef struct {
    /* 0x0 */ s32 unk0;
    /* 0x4 */ s32 count;
    /* 0x8 */ Item_00692918 **items;
} List_00692918;

typedef struct {
    /* 0x000 */ s32 unk0;
    /* 0x004 */ u8 pad4[0x4D8];
    /* 0x4DC */ u8 unk4DC;
    /* 0x4E0 */ s32 unk4E0;
    /* 0x4E4 */ u8 unk4E4;
    /* 0x4E8 */ s32 unk4E8;
    /* 0x4EC */ s32 unk4EC;
    /* 0x4F0 */ s32 unk4F0;
    /* 0x4F4 */ List_00692918 lists[1];
} Net_00692918;

typedef struct Widget_00692918 Widget_00692918;

typedef struct {
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ void (*unk1C)(Widget_00692918 *, s32, s32);
    /* 0x20 */ u8 pad20[0x4C];
    /* 0x6C */ void (*unk6C)(Widget_00692918 *, s32, char **);
    /* 0x70 */ u8 pad70[0x18];
    /* 0x88 */ void (*unk88)(Widget_00692918 *, s32);
    /* 0x8C */ s32 (*unk8C)(Widget_00692918 *);
} WidgetVtbl_00692918;

struct Widget_00692918 {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ u8 pad8[0x58];
    /* 0x60 */ WidgetVtbl_00692918 *vtbl;
};

typedef struct {
    /* 0x000 */ u8 pad0[0x110];
    /* 0x110 */ Widget_00692918 *unk110;
    /* 0x114 */ u8 pad114[0x2A8 - 0x114];
    /* 0x2A8 */ s32 unk2A8;
    /* 0x2AC */ u8 unk2AC;
    /* 0x2AD */ u8 unk2AD;
    /* 0x2B0 */ s32 unk2B0;
    /* 0x2B4 */ s32 unk2B4[16];
    /* 0x2F4 */ char unk2F4[16][0x20];
    /* 0x4F4 */ u8 pad4F4[5];
    /* 0x4F9 */ u8 unk4F9;
    /* 0x4FA */ u8 pad4FA[0x745 - 0x4FA];
    /* 0x745 */ u8 unk745;
} S_00692918;

/* No prototypes: func_L39_00692C38, later in the file, declares both with its own Net type. */
extern void func_L39_006D2500();
extern char *func_L39_006D31B8();
extern void *func_001206F4(void *, void *);
extern s32 func_00120884(char *);
extern void func_L39_005958F8(char *, char *, s32);

void func_L39_00692918(S_00692918 *this) {
    char *names[16];
    char bufs[16][0x50];
    Net_00692918 *net = (Net_00692918 *)D_L39_0024D760->f38;
    List_00692918 *list;
    /* Dead initialiser: count is set again from list->count below before anything reads it. Jump turns
     * the ?: into `count = 0; if (net->unk4E8 != 0) count = net->unk4F0;` (the load may trap, so no
     * conditional set) and flow deletes both stores, so retail keeps no trace of it, but the test's branch
     * stays until flow2 with nothing left to skip. Its load (->unk4E8, read nowhere else) lives one insn:
     * local-alloc takes it first and, for -fschedule-insns2, keeps $v0 for it from the insn before, the
     * ->f38 load, where D_L39_0024D760's value dies; that value then gets $v1, as in retail. Flow2 deletes
     * the branch (its only successor is the next block) and the load but keeps the label, so sched2
     * schedules the saves with the ->f38 load apart from the unk2AC test (lbu, li 1), as in retail; jump2
     * then deletes the label and reorg fills the bne delay slot with the ->f38 load, which `li $v0,1` no
     * longer blocks. Without the test: 11 (the saves schedule as in func_L39_00692C38); an empty do-while
     * gives the same two blocks but its loop note aligns the next label (one nop); a test without a load
     * (net != 0): 6, D_L39_0024D760 in $v0. Precedent: func_L05_0032A4D8 (src/levels/shared/L05_0032A4D8.c,
     * `f32 sp = (f < 20.0f) ? f : 20.0f;`, a dead ?: initialiser whose branch and compare go after
     * reload), after rac2 src/pal/levels/06_notak/L06_00405FA8-hz.c. */
    s32 count = (net->unk4E8 != 0) ? net->unk4F0 : 0;
    s32 cur;
    s32 sel;
    s32 i;
    s32 j;
    s32 old;
    s32 id;

    if (this->unk2AC == 1) {
        if (net->unk4E4 != 0) {
            return;
        }
        if (this->unk2AD == 0 && this->unk4F9 == 0 && this->unk745 == 0) {
            func_L39_006D2500(net, 0, 0);
            this->unk2AD = 1;
            this->unk2A8 = net->unk4EC;
            this->unk2AC = 0;
        }
    }
    if (net->unk4E4 != 0) {
        return;
    }
    if (this->unk2AD == 0) {
        return;
    }
    if (net->unk4EC == this->unk2A8) {
        return;
    }
    list = 0;
    if (net->unk4DC != 0 && net->unk4E0 >= 0) {
        list = &net->lists[net->unk4E0];
    }
    this->unk2AD = 0;
    if (this->unk2AC == 1 && net->unk4E4 == 0) {
        func_L39_006D2500(net, 0, 0);
        id = net->unk4EC;
        this->unk2A8 = id;
        this->unk2AC = 0;
    }
    if (list == 0) {
        return;
    }
    id = net->unk4EC;
    if (id == this->unk2A8) {
        return;
    }
    cur = -1;
    this->unk2A8 = id;
    count = list->count;
    this->unk2B0 = 0;
    sel = 0;
    old = this->unk110->vtbl->unk8C(this->unk110);
    if (old != -1) {
        cur = this->unk2B4[old];
    }
    for (i = 0; i < count && this->unk2B0 < 16; i++) {
        Item_00692918 *item = list->items[i];
        char *name;

        if (item->unk1C == net->unk0) {
            this->unk2B4[this->unk2B0] = item->unk1C0;
            name = func_L39_006D31B8(net, item->unk20, item->unk20);
            func_001206F4(this->unk2F4[this->unk2B0], name + 0x20);
            names[this->unk2B0] = this->unk2F4[this->unk2B0];
            if (cur == this->unk2B4[this->unk2B0]) {
                sel = this->unk2B0;
            }
            this->unk2B0++;
        }
    }
    for (j = 0; j < this->unk2B0; j++) {
        func_L39_005958F8(bufs[j], names[j], func_00120884(names[j]));
        names[j] = bufs[j];
    }
    this->unk110->vtbl->unk6C(this->unk110, this->unk2B0, names);
    this->unk110->vtbl->unk88(this->unk110, sel);
    if (this->unk2B0 > 0) {
        if (this->unk110->unk4 < 3) {
            this->unk110->vtbl->unk1C(this->unk110, 3, 0);
        }
    } else {
        if (this->unk110->unk4 >= 3) {
            this->unk110->vtbl->unk1C(this->unk110, 2, 0);
        }
    }
}
/* localdecomp:end func_L39_00692918 */
