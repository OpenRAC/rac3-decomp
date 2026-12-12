/* k11 (2026-12-11, Opus 5.5): 6 differences at every place (16 before) with the cut 0x304C48..0x3057A0 and the
 * line `-O2 -G8 -fopt-stack -mno-check-zero-division @ps2as -mvu0-use-vf0-vf2` (func_L01_003057A0 keeps the file's
 * line). Plain C: three inline helpers named after the function, plus the earlier .extern hint and .sdata
 * attributes. Left: in sched1's block 2 retail stores `sw $a0,0xe8($sp)` after the +0.785 constant and ours before
 * it (the four loop-hoisted high/lo_sum pairs outrank the float constants in rank_for_schedule), and one register
 * choice. */
/* k9/a2 retake4, past the limit (2026-12-10): still 16 at all 34 (b14's draft below, with its header's
 * "void * / s32 / u8 *" fixed: the old spelling closed the comment and broke the compile). Checked with the
 * cut's line `-O2 -G8 -fopt-stack -mno-check-zero-division @ps2as -mvu0-use-vf0-vf2` on L01_00304C48.c.
 * New this round, from the matched rac2 twin (rac2 src/levels/shared/L00_00412928-shots-g8.c,
 * lava_gun_update_blobs: same loop, per-arm `nextIndex = index - 1;`, `index = nextIndex; if (nextIndex < 0)
 * index = 0x22;`, a per-iteration `hero` pointer for the 0x2290 compare, `target = 0;` closing the k-loop body):
 *  - Explicit per-arm nx = idx - 1 (rac2's shape; retail has the lw 0xE4 / addiu -1 copy in every arm): gcse
 *    already makes the same copies from the single join statement, so the code is the same as the PRE form:
 *    18 with the do-while(0), 31 without (both join spellings, nx before or after i++).
 *  - A hero pointer for D_001A4BE0 (loop top, before the loop, before the target test; x25C0 and shift
 *    through it or not): 24-378. Retail's la + 0x25c0 form already comes out of the direct struct access.
 *  - rac2's k-loop shape, the table entry in a local (`tg = D_L01_001EEA80[k];` with `!=` or `continue`), with or
 *    without its closing `tg = 0;`: 224-236 (with/without the do-while). Holding the entry in a variable changes the
 *    k loop's giv/biv set (retail counts n down in $s1 and steps the table pointer in $s6), so the draft's direct
 *    D_L01_001EEA80[k] reads stay.
 */
/* k9 b14 retake4 (2026-12-10): still 16 (same draft as a4's f2f24358/e39f5d32). loop.c research on the 8 preheader rows:
 * - Threshold measured exactly: T0 = 66 (n_non_fixed_regs 65, loop with calls), -3 per moved insn (forced ones too);
 *   moved iff T*savings*life >= insn_count (pass 1: 690, pass 2: 615). Bounds: insn 609 moves at T0-27 (T0 >= 65.3),
 *   the floats (life 12) stay at T0-9 when mat is not moved (T0 <= 66).
 * - life/savings in pass 1 come from REGNO_FIRST/LAST_UID of the reg_scan run BEFORE gcse (toplev: reg_scan after
 *   purge_addressof, gcse does not rerun it), and luids count every insn and non-line note, but deleted insns are gone.
 * - Retail's order (0x10, 0x80, 0x40 at reload; reload regs round-robin a0, a1, v0) needs sp+0x80 (reg 258, st==3 arm)
 *   moved in PASS 1 and mat (0x40) moved only in PASS 2. Probe confirming it: three copies of the 446978 call (258 life
 *   18) + mat assigned after v30.z plus two stores (life 12: 57*12 < 690 in pass 1, 54*12 >= 622 in pass 2) gives
 *   retail's addiu order and spill-store order (only `sw $a0, 0xe8` still before the f22 constant).
 * - Why no source found: 258's span is the st==3 arm itself (510..548 = 12 luids, savings 1) and it must stay in its
 *   block (maybe_never + reg_in_basic_block_p). Before 510 pass 1 always moves 120/121 (EAA00+0x20 hi/lo), 130 (0x10)
 *   and 273/274, 277/278, 280 (D_001425C0, D_L01_002C5600, 0xf0, combined over ~7 copies): T at 510 = 42, so 258 needs
 *   savings*life >= 17. Either 5 more real insns in the arm at loop time that vanish later, a second set-once sp+0x80
 *   movable in the arm (combines: S=2), or 120/121 and 273..280 not moving before 510 (then 57*12 = 684 needs
 *   insn_count <= 684). Tried: pointer h = &d80 at 6 places (264-700: h set before the arm is used by the C arm or
 *   stops being movable), h = &d80 copy after the first call (cse1 folds it into 258: 16, same numbers), switch on st[0xE]
 *   (16, same), a do { } while (0) between the condition and the st==3 test (LOOP_END ends cse1's block, the arm reloads
 *   the row constants: 258 life 19 and moves in pass 1, but the extra movables reshuffle allocation: 676), mat assigned
 *   after v30.x/.y (16, mat life 13-15 moves in pass 1 after the floats), after v30.z (696, mat never moves).
 * - k-loop 0038CF68(&db0, &db0, 1.0f) rows: sched2 ready list at that cycle is 1204 (f12) < 1200 (a0) < 1202 (a1); a1
 *   wins on priority (output dep into the D_001425C0 reload that reuses $a1), a0 then beats f12 on luid. Retail needs
 *   f12 ranked above a0. Callee return type f32: 16 (same); void * / s32 / u8 *: 27.
 * - One root cause would explain two residues at once: if retail's pass 1 did NOT hoist the row constants
 *   (273/274 D_001425C0, 277/278 D_L01_002C5600, 280 0xf0 and their ~7 matched copies), then (a) T at 510 stays >= 57
 *   and 258 (life 12) can move in pass 1 if insn_count <= 684 or 120/121 do not move, and (b) the copies in the C arm
 *   and k loop stay as local HIGH/LO_SUM/li insns at sched1 (reload rematerializes the hoisted ones after sched1, same
 *   final code), lengthening the &db0 PRE pseudo's doubled live range: i beats &db0 for $s7 once ~13 such insns sit in
 *   &db0's range (116/(572+k) > 76/(358+2k) for k > 12.5), without the do-while(0). The constants can only stay unmoved
 *   if cse1 carries the after-matrix check's regs out of their block (maybe_never + !reg_in_basic_block_p with the
 *   pre-gcse REGNO_LAST_UID); 66-3k never drops below 43 before 273, so "not desirable" is impossible. Next: find the
 *   source shape of the after-matrix effect block (same code as the %22 arm's, likely one helper) that lets cse1's
 *   path reach the next row test.
 */
/* k9/a4 retake3 (2026-12-10): 16 diff at all 34 places (was 31), same line and cut as below.
 * The i vs &db0 priority race is settled by a do { } while (0) around the %11 arm's i++ (rac2
 * src/pal/game/0034F068-menu-g8.c is the precedent: loop notes make flow weight the ref one loop
 * level deeper). i's refs go 29 -> 31: 4*31/572 = 0.2168 beats the &db0 PRE pseudo's 4*19/358 = 0.2123,
 * so i takes $s7 and &db0 $fp as in retail. A sweep of the same do-while at every statement boundary
 * of every i++ arm (29 spots) gives 16 only in the %11 arm; 26 before the k loop; 39-694 elsewhere.
 * Left (16):
 *  - %11 arm (4 rows, caused by the do-while): its LOOP_END note makes the rand call a sched1 barrier
 *    (haifa sched_analyze_insn: reg_pending_sets_all), so the PRE copy idx-1 (r641) can no longer issue
 *    beside the call; it ties with the 0xb pseudo after it and loses on priority, so reload takes a0 for
 *    idx instead of v1. do { i++; r = rand(); } while (0): 35; do-while after the if: 43.
 *  - preheader (8 rows): retail hoists sp+0x80 (&d80, the st==3 arm's pseudo, life 12, savings 1) before
 *    sp+0x40 (m40/mat). The spill slots (0x40 -> 0xEC, 0x80 -> 0xF0) follow regno order and match; the
 *    a1/v0 reload regs follow the preheader order, so retail moved 0x80 in loop pass 1 and 0x40 in pass 2.
 *    loop.c move_movables: threshold = 1 + n_non_fixed_regs (~66, call loop), -3 per moved insn
 *    (forced ones too), moved iff threshold*savings*lifetime >= insn_count (690 in pass 1, 615 in pass 2).
 *    Ours: 0x40 moves in pass 1 (life 27), 0x80 only in pass 2 (at T ~39: 39*12 < 690). For retail's order
 *    0x80 needs savings*life >= ~17 at pass 1 (or <= 2 moves before it), and 0x40 life 10-12 (pass 2 only;
 *    mat assigned after the v30 calls gives life 10 = never hoisted, 697). A scoped pointer to d80 set
 *    early is cprop'd away by gcse (694). No source form found that combines the 0x80 movable.
 *  - k-loop preheader (2 rows): the D_001A4BE0 high (local qty, life 1-2) takes v0 before the
 *    D_L01_001EEA80 high (life 18, born first, lo_sum = biv init at the end), which gets a0; retail v0.
 *    Swapping the k-loop comparison operands moves 1A4BE0 first but the overlap stays (17).
 *  - k-loop func_0038CF68(&db0, &db0, 1.0f) (2 rows): sched2 issues a1, a0 then f12, retail a1, f12, a0
 *    (a0 into the jal slot). Same in the 31 draft.
 */
/* func_L01_00304C48 (2900 B, 34 places): NOT matched. w11b (2026-12-02): 31 diff at all 34 places (was 608), 725 vs 725 insns.
 * Line: needs a FILE CUT at 0x304C48..0x3057A0 with "-O2 -G8 -fopt-stack -mno-check-zero-division @ps2as -mvu0-use-vf0-vf2"
 * (S mode; N mode with vf0-vf2 is 652). func_L01_003057A0 is 49 diff under that line: keep it on the N line in its own
 * file (0x3057A0 is 8-aligned).
 * What fixed what (608 -> 31):
 *  - for (i = 0; i < s->w44; ) instead of i = 0 + early return + do/while: combine folds the pre-test and drops the REG_EQUAL
 *    note on i = 0, so update_equiv_regs no longer doubles i's live length (1144 -> 572).
 *  - join: nx = idx - 1; if (nx < 0) nx = 0x22; idx = nx;  (idx refs 23 -> 21; retail slt -1/movn/sw 0xE4). idx spilled like retail.
 *  - k loop reads D_L01_001EEA80[k] directly and uses `if (... != x25C0) {}` like func_L01_003041A0.
 *  - db0 stores in func_L01_003041A0's order (w20 before b18/b19): one shared constant 1 like retail.
 *  - matrix pointer as a scoped local declared after &v10's first use: m40's address is loop-hoisted and its spill slot
 *    lands between &v10 and &d80 (0xE8/0xEC/0xF0 like retail).
 *  - e typed as Ent_00304C48 (pos/vel/q20/w34/w38): same code, kept for readability.
 * Left (31): i (refs 29, live 572 -> 0.2028) loses to the &db0 PRE pseudo (refs 19, live 179 doubled to 358 by its
 *  REG_EQUIV -> 0.2123), so &db0 takes $s7 and i $fp; retail has i in $s7, &db0 and the 0x1A hi pseudo in $fp.
 *  A diagnostic empty asm use of i (refs 31 -> 0.2164) gives 19 diff (not honest, not kept). i needs refs >= 31, or ~26
 *  fewer RTL insns in the loop outside bbs where &db0 lives (big arm + k loop), or ~13 more inside them.
 *  Also left: preheader order of the hoisted sp+0x80/sp+0x40 (retail RTL order 0x10, 0x80, 0x40), one k-loop jal delay slot
 *  (mov.s vs move $a0,$s4), and `lui $a0, 0` vs 0x1a in the k-loop bne slot (an unpaired %hi(D_001A4BE0) copied by reorg;
 *  our .s has the same insn there).
 * Tried, no better: helper with pointer params for the per-target code (716 insns); i++ after the k loop (i+1 hoisted);
 *  pm before the loop (slot order); no pointer at all (m40 not hoisted); alert as inline helper (same RTL); other join forms;
 *  4006C8 as one call with a ?: table arg (i live -4, arg order differs: 47); scale inline written out (435); &db0 as a
 *  pd pointer in the big arm (715 insns); i++ at other places in the big arm (66-283); loop header forms (while, comma
 *  init, if + do/while: same or doubled i); do { } while (0) around one i++ arm DOES flip i above &db0 (refs 31) but breaks
 *  that arm's branch delay slot (142-512), so retail has no such loop there; -fno-gcse (721).
 */
#include "common.h"
#include "vu0.h"

typedef int s128 __attribute__((mode(TI)));

typedef struct {
    u8 b0;
    u8 b1;
    u8 p2[0x6A];
    f32 f6C;
    f32 f70;
    u8 p74[0x7C];
} Row_00304C48;

typedef struct {
    u8 p0[0x18];
    u8 *w18;
    u8 p1C[4];
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;
} Hit_00304C48;

typedef struct {
    u8 p0[0x25C0];
    u8 *x25C0;
    u8 p25C4[0x28C8 - 0x25C4];
    u8 shift;
} Game_00304C48;

typedef struct {
    u8 p0[0x44];
    s32 w44;
    s32 w48;
    u8 p4C[4];
    f32 f50;
    u8 p54[0x14];
    s32 w68;
} State_00304C48;

typedef struct {
    vu0_q v0;
    s32 w10;
    s32 flags;
    u8 b18;
    u8 b19;
    u16 h1A;
    f32 f1C;
    s32 w20;
    f32 f24;
    s32 w28;
} Src_00304C48;

typedef struct {
    u8 p0[0x44];
    s32 w44;
} Xp_00304C48;

typedef struct {
    vu0_q pos;
    vu0_q vel;
    vu0_q q20;
    u8 p30[4];
    s32 w34;
    s32 w38;
    u8 p3C[4];
} Ent_00304C48;
extern Ent_00304C48 *D_L01_001DC5C4;
__asm__(".extern D_L01_001DC5C4, 4");
extern Hit_00304C48 D_L01_001EAA00;
extern u8 *D_L01_001EEA80[];
extern Row_00304C48 D_L01_002C5600[];
extern u8 D_001425C0[];
extern Game_00304C48 D_001A4BE0;
extern s32 D_00142660[];
extern Xp_00304C48 D_00142DE0;
extern s32 D_001D545C;
extern u8 D_001BBE90[];
extern u8 D_L01_001D60E0[] __attribute__((section(".sdata")));
extern u8 D_L01_001D60D8[] __attribute__((section(".sdata")));
extern u8 D_0014275B[];
extern f32 D_L01_001DAA34;
extern f32 D_L01_002F1600[];

extern s32 func_0013D3E0(void);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern u8 *func_00382348(void *);
extern s32 func_003C4B50(void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_003D4D00(void *, s32, void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038D328(void *, void *);
extern void func_0038D028(void *, void *, void *);
extern void func_L01_004CAB30(void *, void *);
extern void func_L01_004C8668(s32);
extern void func_L01_004C8688(s32, void *, void *);
extern void func_L01_004C7D40(void *, void *, f32);
extern void func_L01_004739D8(void *, void *, s32, f32, s32, s16, s32);
extern void func_L01_00466F50(void *, void *, s32, f32, f32);
extern void func_L01_00446748(void *, void *, s32, f32);
extern void func_L01_00446760(void *, void *, s32, void *, f32);
extern void func_L01_00446978(void *, void *);
extern s32 func_L01_004AAC98(s32, s32, void *, s32);
extern void func_L01_00315900(void *, s32, void *);
extern void func_L01_003E31A8(void *);
extern void func_L01_003DE198(void);
extern s32 func_L01_004006C8(u8 *, s32, s32);
extern s32 func_L01_0041A4F0(void);
extern void func_L01_00305970(void *, void *, void *);
extern void func_L01_00306628(s32, f32 *, void *, void *);

static __inline__ s32 scale_00304C48(s32 n) {
    return (f32)n * ((D_001D545C == 7 && D_0014275B[0]) ? D_L01_001DAA34 : D_L01_002F1600[D_001D545C]);
}

static __inline__ s32 slot_00304C48(s32 w) {
    return D_001425C0[w];
}

static __inline__ Row_00304C48 *row_00304C48(s32 w) {
    return D_L01_002C5600 + slot_00304C48(w);
}

static __inline__ void xyzero_00304C48(vu0_v4 *v) {
    v->x = 0;
    v->y = 0;
    v->z = 0;
}

static __inline__ void hitdesc_00304C48(void *h, void *self, void *d, f32 dmg) {
    if (row_00304C48(0x11)->b1 >= 4) {
        func_L01_00446760(h, self, 0x11010000, d, dmg);
    } else {
        func_L01_00446760(h, self, 0x1110000, d, dmg);
    }
}

void func_L01_00304C48(u8 *self) {
    State_00304C48 *s;
    s32 idx;
    s32 i;
    Ent_00304C48 *e;
    vu0_v4 v0;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 m40[4];
    u8 *t;
    u8 *st;
    u8 *m;
    s32 n;
    s32 k;
    s32 nx;

    if (D_L01_001DC5C4 == 0) {
        return;
    }
    s = *(State_00304C48 **)(self + 0x68);
    idx = s->w48;
    for (i = 0; i < s->w44; i++) {
        e = &D_L01_001DC5C4[idx];
        if (i != 0) {
            func_L01_004CAB30(e, e);
        }
        if (e->w38 >= 0) {
            func_L01_004C8688(e->w38, &e->vel, e);
        }
        vec_add_ab(&v0, e, &e->vel);
        if (e->w34 == 0) {
            if (func_003D3CB0(e, &v0, 0x10, self, 0) != 0) {
                e->pos = *(vu0_q *)&D_L01_001EAA00.v20;
                qzero(&e->vel);
                func_0038CF68(&v10, &D_L01_001EAA00.v40, 0.1f);
                vec_add_ba(e, e, &v10);
                e->w34 = 1;
                func_L01_004C8668(e->w38);
                e->w38 = -1;
                e->q20 = *(vu0_q *)&v10;
                func_0038CF68(&v20, &v10, 0.01f);
                v30.x = func_003824E0(-0.7853982f, 0.7853982f);
                v30.y = func_003824E0(-0.7853982f, 0.7853982f);
                v30.z = func_003824E0(-0.7853982f, 0.7853982f);
                func_0038D328(m40, &v30);
                xyzero_00304C48(&m40[3]);
                func_0038D028(&v20, &v20, m40);
                if (row_00304C48(0x11)->b1 >= 4) {
                    if ((func_0013D3E0() & 1) != 0) {
                        func_L01_004739D8(e, &v20, (func_00382498(0x40, 0x64) << 16) | 0x64004040, func_003824E0(0.1f, 0.2f) * 210000.0f, 0xFF0A0A, (func_00382498(0x14, 0x50) * 5 + 2) / 6, 0);
                    }
                } else {
                    func_L01_00466F50(e, &v20, 0, -1.0f, 0.0f);
                }
                qzero(&v30);
                t = D_L01_001EAA00.w18;
                if (t != 0 && t != D_001A4BE0.x25C0 && ((*(u16 *)(t + 0x34) & 0x1000) != 0 || (*(u8 **)(t + 0x24))[0x46] == 5)) {
                    st = func_00382348(t);
                    if (st != 0 && *(f32 *)st <= row_00304C48(0x11)->f6C && row_00304C48(0x11)->b1 >= 4 && func_003C4B50(D_L01_001EAA00.w18) == 0) {
                        if (st[0xE] == 3) {
                            Src_00304C48 hit;
                            func_L01_00446748(&hit, D_L01_001EAA00.w18, 0x10010000, row_00304C48(0x11)->f6C);
                            hit.b18 = 9;
                            func_L01_00446978(D_L01_001EAA00.w18, &hit);
                            nx = idx - 1;
                        } else {
                            s32 bonus;
                            s32 bits;
                            s32 id;
                            s32 reward;
                            m = D_L01_001EAA00.w18;
                            func_L01_004AAC98(1, 0, self, 0xC59);
                            func_L01_00315900(m, 5, func_L01_003DE198);
                            func_L01_003E31A8(m);
                            bonus = (D_00142660[14] + 49) / 50;
                            id = *(u16 *)(m + 0xB2);
                            bits = D_001BBE90[((s16)id >> 1) + (D_001D545C << 10)];
                            if (((id & 1) ? bits >> 4 : bits) & 8) {
                                reward = func_L01_004006C8(D_L01_001D60E0, *(u16 *)(m + 0xB6), *(s16 *)(m + 0xB2));
                            } else {
                                reward = func_L01_004006C8(D_L01_001D60D8, *(u16 *)(m + 0xB6), *(s16 *)(m + 0xB2));
                            }
                            reward <<= D_001A4BE0.shift;
                            if (func_L01_0041A4F0()) {
                                reward = scale_00304C48(reward);
                            }
                            D_00142DE0.w44 += reward + bonus;
                            nx = idx - 1;
                        }
                    } else {
                        vu0_v4 dir;
                        Src_00304C48 hit;
                        vec_sub_ba(&dir, D_L01_001EAA00.w18 + 0x10, self + 0x10);
                        func_0038CF68(&dir, &dir, 1.0f);
                        func_0038CF68(&hit, &hit, 1.0f);
                        hitdesc_00304C48(&hit, self, &dir, row_00304C48(0x11)->f6C);
                        hit.v0 = *(vu0_q *)&dir;
                        ((f32 *)&hit.v0)[3] = 5627.925f;
                        hit.w20 = 1;
                        hit.b18 = 9;
                        hit.b19 = 1;
                        hit.h1A = *(u16 *)(D_L01_001EAA00.w18 + 0xAA);
                        func_L01_00446978(D_L01_001EAA00.w18, &hit);
                        if (s->w68 == 0) {
                            if (row_00304C48(0x11)->b1 >= 4) {
                                s->w68 = 7;
                                func_L01_004AAC98(1, 0, self, 0xC59);
                            } else {
                                s->w68 = 7;
                                func_L01_004AAC98(1, 0, self, 0x5C9);
                            }
                        }
                        n = func_003D4D00(D_L01_001EAA00.w18 + 0x10, 0x10, self, 0, 1.5f);
                        if (s->w68 == 0) {
                            if (row_00304C48(0x11)->b1 >= 4) {
                                s->w68 = 7;
                                func_L01_004AAC98(1, 0, self, 0xC59);
                            } else {
                                s->w68 = 7;
                                func_L01_004AAC98(1, 0, self, 0x5C9);
                            }
                        }
                        nx = idx - 1;
                        for (k = 0; k < n; k++) {
                            if (D_L01_001EEA80[k] != D_001A4BE0.x25C0) {
                                vec_sub_ab(&dir, D_L01_001EEA80[k] + 0x10, self + 0x10);
                                func_0038CF68(&dir, &dir, 1.0f);
                                func_0038CF68(&hit, &hit, 1.0f);
                                hitdesc_00304C48(&hit, self, &dir, row_00304C48(0x11)->f70);
                                hit.v0 = *(vu0_q *)&dir;
                                ((f32 *)&hit.v0)[3] = 5627.925f;
                                hit.w20 = 1;
                                hit.b18 = 9;
                                hit.b19 = 1;
                                hit.h1A = *(u16 *)(D_L01_001EEA80[k] + 0xAA);
                                func_L01_00446978(D_L01_001EEA80[k], &hit);
                                if (s->w68 == 0) {
                                    if (row_00304C48(0x11)->b1 >= 4) {
                                        s->w68 = 7;
                                        func_L01_004AAC98(1, 0, self, 0xC59);
                                    } else {
                                        s->w68 = 7;
                                        func_L01_004AAC98(1, 0, self, 0x5C9);
                                    }
                                }
                            }
                        }
                    }
                } else {
                    nx = idx - 1;
                    if (func_0013D3E0() % 11 == 0) {
                        func_L01_00306628((s32)self, &D_L01_001EAA00.v20.x, &v10, &v30);
                    }
                }
            } else {
                func_L01_004C7D40(e, &e->vel, 0.006f);
                nx = idx - 1;
            }
        } else {
            nx = idx - 1;
        }
        vec_add_ab(e, e, &e->vel);
        idx = nx;
        if (nx < 0) idx = 0x22;
        if (func_0013D3E0() % 7 == 0) {
            func_0038CF68(&v10, &e->vel, 0.05f);
            func_L01_00305970(self, e, &e->vel);
        }
        if (func_0013D3E0() % 22 == 0) {
            func_0038CF68(&v10, &e->vel, 0.05f);
            if (row_00304C48(0x11)->b1 >= 4) {
                if ((func_0013D3E0() & 1) != 0) {
                    func_L01_004739D8(e, &v10, (func_00382498(0x40, 0x64) << 16) | 0x64004040, func_003824E0(0.1f, 0.2f) * 210000.0f, 0xFF0A0A, (func_00382498(0x14, 0x50) * 5 + 2) / 6, 0);
                }
            } else {
                func_L01_00466F50(e, &v10, 0, -1.0f, 0.0f);
            }
        }
    }
}
