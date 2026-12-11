/* k9 b8 (2026-12-10, retake): 20 reconfirmed. Allocation order from the -dl/-dg dumps (file context, file line):
 * s0 users, then i (pseudo 142, 9 refs / 52 insns, 0.519) takes $s1 in global's pass 1 (lowest free saved reg);
 * the hero base (320, 8 / 92, 0.261) comes later and gets $s3, the paint-loop pointer giv (846) $s3 too.
 * Retail is consistent with the hero base allocated BEFORE i: it takes $s1, i then conflicts with it (one-insn
 * overlap at the loop start, where the base is copied to $s5) and gets $s3, and the giv reuses $s1. That needs
 * the hero base's priority above i's (factor 2: i live >= 104 insns, or the base at 16+ refs), not reachable by
 * statement order. */
/* k9 a1 (2026-12-10): 295 -> 20 at all 34 places (file line). Changes: (1) the weapon row through an inline
 * accessor row_00381720() (`return D_L01_002C5600 + D_001425C0[0x97];`) at every use: the address now reaches
 * loop.c with the lo_sum set after the mult (life 2, not 3), so the shot loop no longer hoists &D_L01_002C5600
 * (threshold 66 * 1 * 3 >= 146 insns moved it) and the loop is retail's length; (2) func_L01_0040E050 returns s32
 * (as L01_00314158.c / L01_0032B408.c declare it): retail's v0/v1 picks and the bnel with the 0x25C4 reload at the
 * top; (3) the identical-arms `if (level != 0)` after the shot loop (w9c's 37), now with its rac2 precedent cited.
 * Left (20): (a) hero base pseudo (s1 in retail, s3 here) vs the paint loop's i (s3 / s1): global allocates i
 * (refs 9 / span 52) before the hero base (8 / 92) and the list giv, retail the other way; sharing counters
 * between loops, while form, pointer locals: no change; (b) sched2 issues `mov.s $f15, $f13` for the
 * func_L01_004501E8 call by luid before $a2..$t1, retail after $t1 (a local for 1.3962634f: same); (c) in the
 * identical arms retail stores D_L01_001E1E94 before `addiu $a0, -1`. Return types of the other void callees:
 * no gain. */
/* w9c (2026-12-02): 295 honest at level 01 (was 714), 888 insns region; the same draft with an identical-arms `if (level != 0) {...} else {...}` after the shot loop gives 37/36 at all 34 places (retail reads the weapon level there and never uses it; the arms survive to jump2) but identical arms are steering: not used. Fixes: no .extern hints for D_L01_001D6694/673C/1E1E90/1E1E94, D_L01_001D66B0 in .sdata, hero as a struct, a counter per loop, the pos call in each aim arm, prototypes from matched callers, func_L01_00383FB8 through func_L01_00383FB8_00381720, off set after the shots test; removed an uninitialised hero read. */
/* func_L01_00381720 (Claude wave 14 r60, 2026-11-28). First draft kept here. */
#include "common.h"

/* func_L01_00381720 (fresh entry, first draft, written from the PAL asm; no functional draft existed).
 * The held multi-target weapon update, sibling of func_L01_0037EFC8 (same idioms: level from
 * D_001425C0[0x97]'s weapon row, the lock-on tint call func_L01_003F6F20, the light slot in
 * D_L01_001F1B40). Under the file's line: 848 positional differences (p10/check.py, level 01), 887 of
 * retail's 888 instructions, 469 LCS-aligned rows: the block structure and every call with its
 * arguments follow retail, what differs is register allocation (vars in s4 instead of s6, the hero
 * block base not kept in s0/s1/s3/s5), the frame (0x1B0, retail 0x1C0 with spills at 0x12C/0x130:
 * the shot count and m + 0xC0), and scheduling around the first func_L01_004501E8 call. Notes for the
 * next pass: retail reads the $gp-small globals (D_L01_001D6694, D_001D52FC, D_L01_001E1E90...) through
 * $gp only in branch delay slots and lui/lw elsewhere; D_L01_001EAA00's target is at 0x18; the 3-way
 * aim source (camera, D_L01_001E29E0, hero + 0x6F0) appears twice, perhaps an inline helper.
 * w7b (2026-11-30): retail loads the hero base (D_001A4BE0, lui/addiu) into a fresh register in each region
 * (s0, s1, s3 at different places), so each region gets its own pointer variable (hwA, hwB, hwC, hw0..hw5, one
 * per assignment) instead of one reassigned hw: 714 diff, 393 exact / 177 masked aligned rows (was 510/263),
 * and the frame is now retail's 0x1C0. t (the weapon level) as u32 gives retail's sltiu. Left: v in s4 (retail
 * s6), the second 0x25C4 test (retail bnel with the reload in its slot), the loop counter/pointer pair swapped
 * (s1/s3), the gp/lui split of D_L01_001D6694. The variables could become block-scoped once the regions are
 * settled. */

/* localdecomp:start func_L01_00381720 */
#include "vu0.h"
#include "structs/weapon.h"
typedef int Q_00381720 __attribute__((mode(TI)));
typedef struct {
    f32 rate;                  /* 0x00 */
    u8 pad_04[0x10 - 0x04];
    u8 *target;                /* 0x10 */
    u8 pad_14[0x1C - 0x14];
    s16 light;                 /* 0x1C */
    s16 glow;                  /* 0x1E */
    s32 w20;                   /* 0x20 */
    s32 sound;                 /* 0x24 */
    f32 spin;                  /* 0x28 */
} Vars_00381720;
typedef struct {
    f32 f0, f4, f8, fC;
    vu0_v4 pos;
} Slot_00381720;
typedef struct {
    u8 pad_0[0x80];
    vu0_v4 v80;                /* 0x80 */
    u8 pad_90[0xE0 - 0x90];
    vu0_v4 vE0;                /* 0xE0 */
    u8 pad_F0[0x6F0 - 0xF0];
    vu0_v4 v6F0;               /* 0x6F0 */
    u8 pad_700[0xBD8 - 0x700];
    u8 *wBD8;                  /* 0xBD8 */
    u8 pad_BDC[0x1210 - 0xBDC];
    u32 buttons;               /* 0x1210 */
    u8 pad_1214[0x1220 - 0x1214];
    s32 w1220;                 /* 0x1220 */
    u8 pad_1224[0x1430 - 0x1224];
    u8 *w1430;                 /* 0x1430 */
    u8 pad_1434[0x16B0 - 0x1434];
    s32 mode;                  /* 0x16B0 */
    u8 pad_16B4[0x25C0 - 0x16B4];
    u8 *moby;                  /* 0x25C0 */
    s32 state;                 /* 0x25C4 */
    u8 pad_25C8[0x25E9 - 0x25C8];
    u8 b25E9;                  /* 0x25E9 */
    u8 pad_25EA[0x25ED - 0x25EA];
    u8 b25ED;                  /* 0x25ED */
    u8 pad_25EE[0x2874 - 0x25EE];
    s16 h2874;                 /* 0x2874 */
    u8 pad_2876[0x28BC - 0x2876];
    s32 wait;                  /* 0x28BC */
} Hero_00381720;
extern Hero_00381720 D_001A4BE0_00381720;
extern struct WeaponRow D_L01_002C5600[];
extern u8 D_001425C0[];
extern vu0_v4 D_L01_001E29E0;
extern vu0_v4 D_L01_001E29C0_00381720;
extern u8 *D_L01_001EEA80_00381720[];
extern u8 D_L01_002B3B10[];
extern vu0_v4 D_L01_001D66B0_00381720 __attribute__((section(".sdata")));
extern Slot_00381720 D_L01_001F1B40_00381720[];
extern u8 D_L01_001DDCE0_00381720[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DDCE0_00381720, 8");
extern s32 D_L01_001D673C;
extern s32 D_L01_001D6694;
extern s32 D_L01_001E1E90;
extern s32 D_L01_001E1E94_00381720;
extern struct { u8 pad[0x18]; u8 *moby; } D_L01_001EAA00_00381720;

static __inline__ struct WeaponRow *row_00381720(void)
{
    return D_L01_002C5600 + D_001425C0[0x97];
}

void func_L01_00381720(u8 *m) {
    extern s32 func_L01_0040E050(void *);
    extern void func_L01_005003D0(s32, s32);
    extern s32 func_0038CAD0(void *);
    extern void func_0038CB00(void *);
    extern void func_L01_00444F38(void *, s32, s32, s32, s32);
    extern void func_0038CE20(void *, void *, f32);
    extern void func_0038CBA0(void *, s32);
    extern void func_L01_004C84D8(void *);
    extern u8 *func_L01_004501E8(void *, void *, f32, f32, f32, f32, void *, s32, s32, s32, f32, s32, void *, s32, s32, s32);
    extern f32 func_0038CF00(void *, void *);
    extern void func_L01_004CB128(void *, s32, s32);
    extern f32 func_0038DAB8(f32, f32);
    extern void func_L01_003F6F20(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
    extern s32 func_L01_005119E0(s32);
    extern void func_L01_004EA7D8(s32);
    extern s32 func_003D4D00(void *centre, f32 radius, s32 kinds, void *skip, s32 extra);
    extern f32 *func_00382348(s32);
    extern s32 func_003C4B50(s32);
    extern void func_L01_00382890(void *);
    extern void func_003C3A10(void *, s32, s32, s32);
    extern s32 func_L01_003F2058(void *, s32);
    extern void func_0038D000(void *, void *, void *);
    extern void func_L01_004C7D98(void *, void *);
    extern s32 func_003A52A0(s32, s32, void *);
    extern s32 func_L01_004AAC98(s32, s32, void *, s32);
    extern u8 *func_L01_004C83D0(void *, void *, s32, s32 *, s32);
    extern void func_L01_004C81F0(void *, void *, s32);
    extern u8 *func_L01_00383FB8_00381720(void *, void *, void *, void *, f32, f32, f32, f32);
    extern u8 *func_L01_003DCAA0(void *, void *, f32, f32, f32, f32, void *, void *, void *, s32);
    extern s32 func_L01_005118D0(s32, s32);
    extern void func_L01_003F2278(s32, s32);
    extern void func_L01_004EAA80(void);
    extern s32 func_L01_00424CB0(void *, f32, f32, f32, f32, f32);
    extern void func_L01_00424D88(s32);
    extern void func_L01_00404A10(void *, void *);
    extern void func_L01_00382500(u8 *a0);
    vu0_v4 aim;
    vu0_v4 from;
    vu0_v4 at;
    u8 *list[32];
    vu0_v4 pos;
    vu0_v4 dir;
    vu0_v4 muzzle;
    vu0_v4 off;
    vu0_v4 side;
    s32 count;
    s32 best;
    s32 found;
    s32 shots;
    Vars_00381720 *v;
    Hero_00381720 *hwA, *hwB, *hwC;
    Hero_00381720 *hw0, *hw1, *hw2, *hw3, *hw4, *hw5, *hw6, *hw7;
    u8 *tgt;
    u8 *o;
    u8 *r;
    f32 *rec;
    f32 *stats;
    Slot_00381720 *slot;
    s32 ok;
    s32 max;
    s32 n;
    s32 i;
    s32 j;
    s32 k;
    s32 first;
    u32 t;
    f32 range;
    f32 d;
    f32 hp;
    f32 c0, c1, c2;

    v = *(Vars_00381720 **)(m + 0x68);
    if (m[0x20] == 0) {
        v->glow = 0;
        v->light = -1;
        v->target = 0;
        v->w20 = 0;
        m[0x20] = 1;
        v->sound = -1;
    }
    func_L01_0040E050(v);
    if (D_001A4BE0_00381720.state == 1) {
        func_L01_005003D0(0x1D, 1);
    }
    ok = 1;
    if (D_001A4BE0_00381720.state == 0x1D) {
        if (func_0038CAD0(&D_001A4BE0_00381720.wait) == 0) {
            ok = 0;
        }
    } else {
        D_001A4BE0_00381720.wait = 0x21;
    }
    if (D_001A4BE0_00381720.w1430 != 0) {
        D_001A4BE0_00381720.wBD8 = D_001A4BE0_00381720.w1430;
    }
    t = row_00381720()->level;
    if (t == 3) {
        *(s16 *)(m + 0x7C) = 7;
    }
    if (t == 2) {
        *(s16 *)(m + 0x7C) = 6;
    } else if (t == 1) {
        *(s16 *)(m + 0x7C) = 4;
    }
    if (m[0x42] == m[0x43] && (m[0x60] & 2)) {
        func_L01_00444F38(m, 1, 0, 2, 0);
    }
    v->w20 = 0;
    if (D_001A4BE0_00381720.h2874 != 0) {
        func_0038CE20(&aim, m + 0xD0, -1.0f);
    } else if (D_001A4BE0_00381720.mode == 1) {
        *(Q_00381720 *)&aim = *(Q_00381720 *)&D_L01_001E29E0;
    } else {
        *(Q_00381720 *)&aim = *(Q_00381720 *)&D_001A4BE0_00381720.v6F0;
    }
    func_0038CE20(&from, D_001A4BE0_00381720.moby + 0xE0, 0.75f);
    vec_add_ba(&from, &D_001A4BE0_00381720.v80, &from);
    count = 0;
    func_0038CBA0(list, 0x80);
    func_L01_004C84D8(m);
    best = -1;
    range = 48.0f;
    t = row_00381720()->level;
    if (t >= 4) {
        range = 60.0f;
    }
    if (D_L01_001D673C != 0) {
        range = 20.0f;
    }
    max = 8;
    if (t != 0) {
        max = 0x10;
    }
    if (t >= 4) {
        func_L01_004501E8(m + 0x10, &aim, 4.712389f, 1.3962634f, range, 1.3962634f, &count, (s32)list, max, 0, 1.2217305f, 1, &best, 1, -1, 0);
        if (max < count) {
            count = max;
        }
    } else {
        func_L01_004501E8(m + 0x10, &aim, 0.43633232f, 0.43633232f, range, 0.78539819f, &count, (s32)list, max, 0, 0.78539819f, 1, &best, 1, -1, 0);
        if (max < count) {
            count = max;
        }
        for (i = 0; i < count; i++) {
            if (D_001A4BE0_00381720.w1430 == 0) {
                d = func_0038CF00(&D_L01_001E29C0_00381720, list[i] + 0x10) / 150.0f;
                func_L01_004CB128(&at, (s32)list[i], 0);
                if (i == 0) {
                    v->spin = func_0038DAB8(v->spin, 0.034906585f);
                }
                func_L01_003F6F20(0, m, 0xFF0FFF0F, &at, 0x26, -1, 4, fabs_asm(0.9f - d * 0.65f), -v->spin, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
            }
        }
    }
    tgt = 0;
    if (D_L01_001D6694 == 0) {
        if (v->rate != 0.0f && func_L01_005119E0(-1) != 0) {
            goto tail;
        }
        if (D_001A4BE0_00381720.b25ED != 0) {
            goto tail;
        }
        if (m[0x42] >= 2) {
            goto tail;
        }
        if ((D_001D52FC_sda->mask & D_001A4BE0_00381720.buttons) == 0) {
            goto tail;
        }
        if (D_001A4BE0_00381720.w1220 < 0x13) {
            goto tail;
        }
        if (ok == 0) {
            goto tail;
        }
        if (D_001A4BE0_00381720.w1430 != 0) {
            D_001A4BE0_00381720.wBD8 = D_001A4BE0_00381720.w1430;
        }
        if (func_L01_005119E0(-1) != 0) {
            func_L01_004EA7D8(-1);
            func_0038CE20(&pos, m + 0xD0, -1.0f);
            vec_add_ab(&pos, &pos, m + 0x10);
            func_0038CE20(&dir, m + 0xC0, 0.275f);
            vec_add_ab(&pos, &pos, &dir);
            n = func_003D4D00(&pos, 1.0f, 1, D_001A4BE0_00381720.moby, 0);
            if (n != 0) {
                for (j = 0; j < n; j++) {
                    o = D_L01_001EEA80_00381720[j];
                    rec = func_00382348((s32)o);
                    if (o[0x31] == 0 || *(s16 *)(o + 0x32) <= 0 || o == 0 || o[0x20] == 0xFE || o[0x20] == 0xFD || rec == 0) {
                        continue;
                    }
                    if (!(0.0f < rec[0]) && func_003C4B50((s32)o) == 0) {
                        continue;
                    }
                    if (*(u8 **)(o + 0x24) == 0 || (*(u8 **)(o + 0x24))[0x46] != 5) {
                        tgt = D_L01_001EAA00_00381720.moby;
                        v->target = tgt;
                        break;
                    }
                }
            }
            v->glow = 12;
            func_L01_00382890(m);
            hp = 0.0f;
            func_003C3A10(m, 2, 0, 0);
            v->sound = func_L01_003F2058(D_L01_002B3B10, 0);
            shots = 8;
            func_0038D000(&muzzle, D_L01_001DDCE0_00381720, m + 0xC0);
            vec_add_ba(&muzzle, m + 0x10, &muzzle);
            if (row_00381720()->level != 0) {
                shots = 0x10;
            }
            *(Q_00381720 *)&off = *(Q_00381720 *)&D_L01_001D66B0_00381720;
            if (row_00381720()->level >= 4) {
                func_0038CE20(&off, D_001A4BE0_00381720.moby + 0xC0, 10.0f);
                func_L01_004C7D98(&D_001A4BE0_00381720.v80, &side);
                func_0038CE20(&side, &side, 3.0f);
                vec_add_ba(&off, &D_001A4BE0_00381720.vE0, &off);
                vec_add_ab(&off, &off, &side);
            }
            if (row_00381720()->level != 0) {
                func_003A52A0(3, 0, m);
                if (row_00381720()->level >= 4) {
                    func_L01_004AAC98(1, 0, D_001A4BE0_00381720.moby, 500);
                }
            } else {
                func_003A52A0(1, 0, m);
            }
            for (k = 0; k < shots; k++) {
                first = row_00381720()->level >= 4 && k == 0;
                if (tgt == 0) {
                    found = 0;
                    tgt = func_L01_004C83D0(m, list, count, &found, -1);
                    if (tgt != 0) {
                        if (found != 0) {
                            func_L01_004C81F0(m, tgt, 0x11);
                        }
                    } else {
                        tgt = list[0];
                    }
                }
                if (tgt != 0) {
                    stats = func_00382348((s32)tgt);
                    if (stats != 0) {
                        hp = stats[4];
                    }
                }
                if (row_00381720()->level >= 4) {
                    D_001A4BE0_00381720.wBD8 = 0;
                    tgt = 0;
                }
                if (D_001A4BE0_00381720.wBD8 != 0) {
                    if (row_00381720()->level != 0) {
                        r = func_L01_003DCAA0(m, &muzzle, hp, 2.0f, 5.0f, 0.6f, D_001A4BE0_00381720.wBD8, &D_L01_001D66B0_00381720, &off, first);
                    } else {
                        r = func_L01_00383FB8_00381720(m, &muzzle, D_001A4BE0_00381720.wBD8, &D_L01_001D66B0_00381720, hp, 2.0f, 5.0f, 0.6f);
                    }
                } else if (row_00381720()->level != 0) {
                    r = func_L01_003DCAA0(m, &muzzle, hp, 2.0f, 5.0f, 0.6f, tgt, &D_L01_001D66B0_00381720, &off, first);
                } else {
                    r = func_L01_00383FB8_00381720(m, &muzzle, tgt, &D_L01_001D66B0_00381720, hp, 2.0f, 5.0f, 0.6f);
                }
                if (r != 0) {
                    *(u8 **)(r + 0xB8) = m;
                }
                tgt = 0;
            }
            /* Identical arms: retail reads the weapon level here and never uses it, the dead load
               jump2's cross-jump leaves (same construct for the same effect as rac2's matched
               src/pal/levels/shared/L00_002B2230-own.c, record->flag). */
            if (row_00381720()->level != 0) {
                D_L01_001E1E94_00381720 = 8;
                func_L01_005118D0(-1, 1);
                D_L01_001E1E90 = 1;
            } else {
                D_L01_001E1E94_00381720 = 8;
                func_L01_005118D0(-1, 1);
                D_L01_001E1E90 = 1;
            }
        } else if ((*(u32 *)((u8 *)D_001D52FC_sda + 0x1A4) & D_001A4BE0_00381720.buttons) != 0 || D_L01_001E1E90 == 1) {
            func_003A52A0(2, 0, m);
            D_L01_001E1E90 = 0;
        }
        if (((D_001D52FC_sda->mask & D_001A4BE0_00381720.buttons) == 0 || D_001A4BE0_00381720.b25E9 == 0) && v->sound >= 0) {
            func_L01_003F2278(v->sound, 0);
            v->sound = -1;
            func_L01_004EAA80();
        }
        if (row_00381720()->level == 0) {
            v->rate = 1.0f / row_00381720()->shots_per_second;
        } else {
            v->rate = 1.0f / row_00381720()->shots_per_second * 1.3f;
        }
    }
tail:
    if (m[0x42] == m[0x43] && (m[0x60] & 2)) {
        func_L01_00444F38(m, 1, 0, 2, 0);
    }
    if (m[0x42] != 2 && v->glow > 0) {
        if (v->glow > 10) {
            f32 x = (f32)(12 - v->glow);
            c0 = x * 0.5f;
            c2 = x * 0.8f * 0.5f;
            c1 = x * 0.5f * 0.5f;
        } else {
            f32 x = (f32)v->glow;
            c2 = x * 0.8f * 0.1f;
            c0 = x * 0.1f;
            c1 = x * 0.5f * 0.1f;
        }
        if (D_001A4BE0_00381720.h2874 != 0) {
            func_0038CE20(&dir, m + 0xD0, -1.0f);
            func_0038D000(&pos, D_L01_001DDCE0_00381720, m + 0xC0);
            vec_add_ba(&pos, m + 0x10, &pos);
        } else if (D_001A4BE0_00381720.mode == 1) {
            *(Q_00381720 *)&dir = *(Q_00381720 *)&D_L01_001E29E0;
            func_0038D000(&pos, D_L01_001DDCE0_00381720, m + 0xC0);
            vec_add_ba(&pos, m + 0x10, &pos);
        } else {
            *(Q_00381720 *)&dir = *(Q_00381720 *)&D_001A4BE0_00381720.v6F0;
            func_0038D000(&pos, D_L01_001DDCE0_00381720, m + 0xC0);
            vec_add_ba(&pos, m + 0x10, &pos);
        }
        vec_add_ab(&pos, &pos, &dir);
        func_0038CE20(&muzzle, D_001A4BE0_00381720.moby + 0xE0, 0.3f);
        vec_add_ab(&pos, &pos, &muzzle);
        if (v->light == -1) {
            v->light = func_L01_00424CB0(&pos, 8.0f, 0.0f, c0, c2, c1);
        } else {
            slot = &D_L01_001F1B40_00381720[v->light];
            *(Q_00381720 *)&slot->pos = *(Q_00381720 *)&pos;
            slot->pos.w = 8.0f;
            slot->f0 = c0;
            slot->f4 = c2;
            slot->f8 = c1;
        }
        func_0038CB00(&v->glow);
    } else if (v->light != -1) {
        func_L01_00424D88(v->light);
        v->light = -1;
        v->glow = 0;
    }
    if (func_0038CAD0(&D_L01_001E1E94_00381720) == 0) {
        func_L01_00404A10(func_L01_00382500, m);
    }
}
/* localdecomp:end func_L01_00381720 */
