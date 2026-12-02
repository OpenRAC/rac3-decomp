/* func_L01_004E1638 w12b (2026-12-02): 114 diff at all 34 places (was 558); aligned, the ONLY difference is
 * 7 missing instructions (plus the 2 branch offsets over them): retail evaluates
 * `hero.f25CC == 0x11 && hero.f1BC < 0xFB` (US: < 0x12D) just before the help-21 block and never uses it
 * (lw/bne/lw/slti, result dead). Everything else is retail's code.
 * What closed 558 -> 114: typed struct fields instead of raw offsets (hero via (*(Hero_004E1638 *)&D_001A4BE0),
 * stat/help records as Stat_004E1638 arrays D_001A7C10[]/D_001A7E18[], the record numbers = help ids);
 * each stat update written in place in its own block with `q = D_001A7C10; x = D_001D4C38; x = (x*5+2)/6;`
 * exactly as matched func_L01_004B8ED0 (src/levels/shared/L01_004B8EC8.c) does (no shared helper: retail keeps
 * the base in $a2 and the offsets per site); the hero-mode tracker as a switch (binary tree as retail);
 * C1's second arm `if (n > 8) {...3} else 0`; C0 stores 714, 710, 718, 71C; the gun row read
 * `(D_L01_002C5600_004E1638 + D_001425C0[i])->f8` (per-function alias, typed 0xF0 row) so +8 stays off the symbol.
 * The dead test: an empty `if`, a dead local (`hard = c1 && c2`), a helper taking the flag, a self-assignment in
 * the arm: all deleted (cse/flow or jump2's delete_computation). Only jump2 cross-jumping of IDENTICAL arms keeps
 * it: `if (cond) seen = D_001A7E18[21].count; else seen = D_001A7E18[21].count; if (seen == 0) ...` gives 2 diff
 * (lhu into $v0, retail $v1); identical arms holding the whole help-21 block merge only partly (111).
 * Identical arms are steering (rejected), so not used. Same pattern as func_L01_00381720's dead weapon-level read. */
#include "common.h"

/* localdecomp:start func_L01_004E1638 */
#include "vu0.h"
extern s32 D_001D4C38;
extern s32 D_001D52FC;
extern s32 D_L01_001DBFA4;
__asm__(".extern D_L01_001DBFA4, 4");
extern s32 D_L01_001DFB40;
extern s32 D_001D545C;
extern s32 D_00142668[];

/* one stat record: u16 count (saturating), u32 time (rescaled frame counter), u32 mask of levels */
typedef struct { u16 count; u16 pad; u32 time; u32 mask; } Stat_004E1638;
extern Stat_004E1638 D_001A7C10[], D_001A7E18[];
typedef struct {
    u8 p0[0x1BC]; s32 f1BC;
    u8 p1C0[0x220 - 0x1C0]; s16 f220;
    u8 p222[0x710 - 0x222]; s32 f710, f714, f718, f71C;
    u8 p720[0x1434 - 0x720]; s16 f1434;
    u8 p1436[0x16B0 - 0x1436]; s32 f16B0;
    u8 p16B4[0x25C4 - 0x16B4]; s32 f25C4;
    u8 p25C8[4]; s32 f25CC;
} Hero_004E1638;
typedef struct { u8 p0[0x85]; u8 f85; u8 p86[0xD6 - 0x86]; u8 fD6; u8 pD7[0xDF - 0xD7]; u8 fDF; } Prog_004E1638;
extern Prog_004E1638 D_001426E0;
typedef struct { u8 p0[8]; s32 f8; u8 pC[0xF0 - 0xC]; } Gun_004E1638;
extern Gun_004E1638 D_L01_002C5600_004E1638[];

void func_L01_004E1638(void) {
    extern s32 func_L01_0041A5B0(s32, s32);
    extern s32 func_L01_0041A4F0(void);
    extern s32 func_L01_00418FB8(s32);
    extern void func_L01_0041BF08(void);
    extern s32 func_L01_00513EF0(void);
    extern s32 func_L01_004606E8(s32, s32, s32, s32);
    extern void func_0039EF28(void);
    s32 st, neg, n, cnt, i, v;
    f32 ax;
    vu0_v4 stick;

    st = (*(Hero_004E1638 *)&D_001A4BE0).f25C4;
    if (D_L01_001DBFA4 != st) {
        if (st == 0xD || st == 0xF) {
            {
                Stat_004E1638 *q;
                s32 x;
                q = D_001A7C10;
                if (q[5].count <= 0xFFFE) q[5].count++;
                x = D_001D4C38;
                x = (x * 5 + 2) / 6;
                if (q[5].time < x) q[5].time = x;
                q[5].mask = q[5].mask | (1 << D_001D545C) | 0x80000000;
            }
        } else if (st == 0xA || st == 0x10) {
            {
                Stat_004E1638 *q;
                s32 x;
                q = D_001A7C10;
                if (q[4].count <= 0xFFFE) q[4].count++;
                x = D_001D4C38;
                x = (x * 5 + 2) / 6;
                if (q[4].time < x) q[4].time = x;
                q[4].mask = q[4].mask | (1 << D_001D545C) | 0x80000000;
            }
        } else if (st == 8) {
            {
                Stat_004E1638 *q;
                s32 x;
                q = D_001A7C10;
                if (q[2].count <= 0xFFFE) q[2].count++;
                x = D_001D4C38;
                x = (x * 5 + 2) / 6;
                if (q[2].time < x) q[2].time = x;
                q[2].mask = q[2].mask | (1 << D_001D545C) | 0x80000000;
            }
        }
        D_L01_001DBFA4 = (*(Hero_004E1638 *)&D_001A4BE0).f25C4;
    }
    if (D_001A7E18[29].count == 0 && D_001D545C < 5) {
        if (D_001A7C10[39].count == 0 && (*(Hero_004E1638 *)&D_001A4BE0).f25C4 != 1 && (*(Hero_004E1638 *)&D_001A4BE0).f25C4 != 0x1D) {
            qzero(&stick);
            stick.x = *(f32 *)((u8 *)D_001D52FC + 0x100);
            stick.y = *(f32 *)((u8 *)D_001D52FC + 0x104);
            ax = fabs_asm(stick.x);
            neg = stick.x < 0.0f;
            switch ((*(Hero_004E1638 *)&D_001A4BE0).f710) {
            case 0:
                if (0.8f < ax) {
                    (*(Hero_004E1638 *)&D_001A4BE0).f714 = neg;
                    (*(Hero_004E1638 *)&D_001A4BE0).f710 = 1;
                    (*(Hero_004E1638 *)&D_001A4BE0).f718 = 0;
                    (*(Hero_004E1638 *)&D_001A4BE0).f71C = 0;
                }
                break;
            case 1:
                n = (*(Hero_004E1638 *)&D_001A4BE0).f718 + 1;
                (*(Hero_004E1638 *)&D_001A4BE0).f718 = n;
                if (ax < 0.2f) {
                    if (n > 8) {
                        (*(Hero_004E1638 *)&D_001A4BE0).f71C = 0;
                        (*(Hero_004E1638 *)&D_001A4BE0).f710 = 2;
                    } else {
                        (*(Hero_004E1638 *)&D_001A4BE0).f710 = 0;
                    }
                } else if ((*(Hero_004E1638 *)&D_001A4BE0).f714 != neg) {
                    if (n > 8) {
                        (*(Hero_004E1638 *)&D_001A4BE0).f71C = 0;
                        (*(Hero_004E1638 *)&D_001A4BE0).f710 = 3;
                    } else {
                        (*(Hero_004E1638 *)&D_001A4BE0).f710 = 0;
                    }
                }
                break;
            case 2:
                (*(Hero_004E1638 *)&D_001A4BE0).f71C++;
                if (0.8f < ax && neg != (*(Hero_004E1638 *)&D_001A4BE0).f714) {
                    (*(Hero_004E1638 *)&D_001A4BE0).f71C = 0;
                    (*(Hero_004E1638 *)&D_001A4BE0).f710 = 3;
                } else if ((*(Hero_004E1638 *)&D_001A4BE0).f71C > 100) {
                    (*(Hero_004E1638 *)&D_001A4BE0).f710 = 0;
                }
                break;
            case 3:
                n = (*(Hero_004E1638 *)&D_001A4BE0).f71C + 1;
                (*(Hero_004E1638 *)&D_001A4BE0).f71C = n;
                if (n > 0x21 && (*(Hero_004E1638 *)&D_001A4BE0).f718 + 0x11 < n) {
                    {
                        Stat_004E1638 *q;
                        s32 x;
                        q = D_001A7C10;
                        if (q[40].count <= 0xFFFE) q[40].count++;
                        x = D_001D4C38;
                        x = (x * 5 + 2) / 6;
                        if (q[40].time < x) q[40].time = x;
                        q[40].mask = q[40].mask | (1 << D_001D545C) | 0x80000000;
                    }
                    if (D_001A7C10[40].count > 1) func_L01_0041A5B0(0xB7A, 0x1D);
                    (*(Hero_004E1638 *)&D_001A4BE0).f710 = 0;
                } else if (ax < 0.2f || neg == (*(Hero_004E1638 *)&D_001A4BE0).f714) {
                    (*(Hero_004E1638 *)&D_001A4BE0).f710 = 0;
                }
                break;
            }
        }
    }
    if (D_L01_001DFB40 < 0x78) {
        if (D_001D545C == 2 || D_001D545C == 4 || D_001D545C == 7) {
            v = (D_001D4C38 * 5 + 2) / 6;
            if ((u32)(v - D_001A7C10[20].time) > 180000 && (u32)(v - D_001A7E18[60].time) > 180000 &&
                !(D_001A7E18[60].mask & 0x80000000)) {
                func_L01_0041A5B0(0xB99, 0x3C);
            }
        }
    }
    if (D_L01_001DFB40 > 0 && (D_L01_001DFB40 & 0x7F) == 0) {
        if (D_001426E0.fDF < 7) {
            cnt = 0;
            for (i = 0; i < 0x9C; i++) {
                if ((D_L01_002C5600_004E1638 + D_001425C0[i])->f8 == 0 && i != 9 && ((u8 *)D_00142CA0)[i] != 0) {
                    if (func_L01_00418FB8(i)) cnt++;
                }
                if (D_001426E0.f85 == 0 && (i == 0xB || i == 0x14)) {
                    if (((u8 *)D_00142CA0)[i]) cnt--;
                }
                if (D_001426E0.fD6 != 0 && D_001426E0.fD6 == i) {
                    if (((u8 *)D_00142CA0)[i]) cnt--;
                }
            }
            if (D_001A7C10[21].count == 0) {
                if (cnt >= 9 && D_001A7E18[19].count == 0) {
                    if (func_L01_0041A5B0(0xB3E, 0x13)) {
                        D_001426E0.fDF |= 1;
                        func_0039EF28();
                    }
                } else if (cnt > 0x10 && !(D_001426E0.fDF & 2)) {
                    if (func_L01_0041A5B0(0xB3E, 0x13)) {
                        D_001426E0.fDF |= 2;
                        func_0039EF28();
                    }
                }
            }
            if (cnt >= 9 && !(D_001426E0.fDF & 4)) {
                if (func_L01_00513EF0()) {
                    if (func_L01_0041A5B0(0x14FC, 0x11F)) {
                        D_001426E0.fDF |= 4;
                        func_0039EF28();
                    }
                } else {
                    if (func_L01_0041A5B0(0x14FB, 0x11E)) {
                        D_001426E0.fDF |= 4;
                        func_0039EF28();
                    }
                }
            }
        }
        if (D_001A7E18[21].count == 0) {
            if (func_L01_0041A4F0()) {
                if (D_00142668[0] == 200) func_L01_0041A5B0(0xB40, 0x15);
            } else {
                if (D_00142668[0] == 100) func_L01_0041A5B0(0xB40, 0x15);
            }
        }
    }
    if ((*(Hero_004E1638 *)&D_001A4BE0).f1434 == 0 && ((*(Hero_004E1638 *)&D_001A4BE0).f16B0 != 1 || func_L01_004606E8(0x28, 2, 0, 0) == 0)) {
        (*(Hero_004E1638 *)&D_001A4BE0).f220 = 0;
    } else if ((*(Hero_004E1638 *)&D_001A4BE0).f25C4 != 0) {
        (*(Hero_004E1638 *)&D_001A4BE0).f220++;
    }
    if ((*(Hero_004E1638 *)&D_001A4BE0).f220 > 0x32) {
        {
            Stat_004E1638 *q;
            s32 x;
            q = D_001A7C10;
            if (q[37].count <= 0xFFFE) q[37].count++;
            x = D_001D4C38;
            x = (x * 5 + 2) / 6;
            if (q[37].time < x) q[37].time = x;
            q[37].mask = q[37].mask | (1 << D_001D545C) | 0x80000000;
        }
    }
    func_L01_0041BF08();
}
/* localdecomp:end func_L01_004E1638 */
