#include "common.h"

/* NTSC-U counterpart of func_L01_004E1638 (src/levels/shared/L01_004DF428.c).
 * Stats use unscaled frame counts and the hint timers run at 60 Hz. */
/* localdecomp:start func_L01_004DD928 */
#include "vu0.h"
extern u8 D_001425C0[], D_00142CA0[];
extern s32 D_001D4C38;
extern s32 D_001D52FC;
extern s32 D_L01_001DBFE4;
__asm__(".extern D_L01_001DBFE4, 4");
extern s32 D_L01_001DFBC0_004DD928;
extern s32 D_001D545C;
extern s32 D_00142668[];

/* one stat record: u16 count (saturating), u32 time (frame counter), u32 mask of levels */
typedef struct {
    u16 count;
    u16 pad;
    u32 time;
    u32 mask;
} Stat_004DD928;
extern Stat_004DD928 D_001A7C10[], D_001A7E18[];
typedef struct {
    u8 p0[0x1BC];
    s32 f1BC;
    u8 p1C0[0x220 - 0x1C0];
    s16 f220;
    u8 p222[0x710 - 0x222];
    s32 f710, f714, f718, f71C;
    u8 p720[0x1434 - 0x720];
    s16 f1434;
    u8 p1436[0x16B0 - 0x1436];
    s32 f16B0;
    u8 p16B4[0x25C4 - 0x16B4];
    s32 f25C4;
    u8 p25C8[4];
    s32 f25CC;
} Hero_004DD928;
extern Hero_004DD928 D_001A4BE0;
typedef struct {
    u8 p0[0x85];
    u8 f85;
    u8 p86[0xD6 - 0x86];
    u8 fD6;
    u8 pD7[0xDF - 0xD7];
    u8 fDF;
} Prog_004DD928;
extern Prog_004DD928 D_001426E0;
typedef struct {
    u8 p0[8];
    s32 f8;
    u8 pC[0xF0 - 0xC];
} Gun_004DD928;
extern Gun_004DD928 D_L01_002C5640_004DD928[];

void func_L01_004DD928(void)
{
    extern s32 func_L01_00417F60(s32, s32);
    extern s32 func_L01_00417EA0(void);
    extern s32 func_L01_00416968(s32);
    extern void func_L01_004197F8(void);
    extern s32 func_L01_0050FF18(void);
    extern s32 func_L01_0045D358(s32, s32, s32, s32);
    extern void fe_func_0039EF28(void);
    s32 st, neg, n, cnt, i, v;
    f32 ax;
    vu0_v4 stick;

    st = D_001A4BE0.f25C4;
    if (D_L01_001DBFE4 != st) {
        if (st == 0xD || st == 0xF) {
            {
                Stat_004DD928 *q;
                s32 x;
                q = D_001A7C10;
                if (q[5].count <= 0xFFFE)
                    q[5].count++;
                x = D_001D4C38;
                if (q[5].time < x)
                    q[5].time = x;
                q[5].mask = q[5].mask | (1 << D_001D545C) | 0x80000000;
            }
        } else if (st == 0xA || st == 0x10) {
            {
                Stat_004DD928 *q;
                s32 x;
                q = D_001A7C10;
                if (q[4].count <= 0xFFFE)
                    q[4].count++;
                x = D_001D4C38;
                if (q[4].time < x)
                    q[4].time = x;
                q[4].mask = q[4].mask | (1 << D_001D545C) | 0x80000000;
            }
        } else if (st == 8) {
            {
                Stat_004DD928 *q;
                s32 x;
                q = D_001A7C10;
                if (q[2].count <= 0xFFFE)
                    q[2].count++;
                x = D_001D4C38;
                if (q[2].time < x)
                    q[2].time = x;
                q[2].mask = q[2].mask | (1 << D_001D545C) | 0x80000000;
            }
        }
        D_L01_001DBFE4 = D_001A4BE0.f25C4;
    }
    if (D_001A7E18[29].count == 0 && D_001D545C < 5) {
        if (D_001A7C10[39].count == 0 && D_001A4BE0.f25C4 != 1 && D_001A4BE0.f25C4 != 0x1D) {
            qzero(&stick);
            stick.x = *(f32 *)((u8 *)D_001D52FC + 0x100);
            stick.y = *(f32 *)((u8 *)D_001D52FC + 0x104);
            ax = fabs_asm(stick.x);
            neg = stick.x < 0.0f;
            switch (D_001A4BE0.f710) {
            case 0:
                if (0.8f < ax) {
                    D_001A4BE0.f714 = neg;
                    D_001A4BE0.f710 = 1;
                    D_001A4BE0.f718 = 0;
                    D_001A4BE0.f71C = 0;
                }
                break;
            case 1:
                n = D_001A4BE0.f718 + 1;
                D_001A4BE0.f718 = n;
                if (ax < 0.2f) {
                    if (n > 10) {
                        D_001A4BE0.f71C = 0;
                        D_001A4BE0.f710 = 2;
                    } else {
                        D_001A4BE0.f710 = 0;
                    }
                } else if (D_001A4BE0.f714 != neg) {
                    if (n > 10) {
                        D_001A4BE0.f71C = 0;
                        D_001A4BE0.f710 = 3;
                    } else {
                        D_001A4BE0.f710 = 0;
                    }
                }
                break;
            case 2:
                D_001A4BE0.f71C++;
                if (0.8f < ax && neg != D_001A4BE0.f714) {
                    D_001A4BE0.f71C = 0;
                    D_001A4BE0.f710 = 3;
                } else if (D_001A4BE0.f71C > 120) {
                    D_001A4BE0.f710 = 0;
                }
                break;
            case 3:
                n = D_001A4BE0.f71C + 1;
                D_001A4BE0.f71C = n;
                if (n > 0x28 && D_001A4BE0.f718 + 0x14 < n) {
                    {
                        Stat_004DD928 *q;
                        s32 x;
                        q = D_001A7C10;
                        if (q[40].count <= 0xFFFE)
                            q[40].count++;
                        x = D_001D4C38;
                        if (q[40].time < x)
                            q[40].time = x;
                        q[40].mask = q[40].mask | (1 << D_001D545C) | 0x80000000;
                    }
                    if (D_001A7C10[40].count > 1)
                        func_L01_00417F60(0xB7A, 0x1D);
                    D_001A4BE0.f710 = 0;
                } else if (ax < 0.2f || neg == D_001A4BE0.f714) {
                    D_001A4BE0.f710 = 0;
                }
                break;
            }
        }
    }
    if (D_L01_001DFBC0_004DD928 < 0x78) {
        if (D_001D545C == 2 || D_001D545C == 4 || D_001D545C == 7) {
            v = D_001D4C38;
            if ((u32)(v - D_001A7C10[20].time) > 216000 && (u32)(v - D_001A7E18[60].time) > 216000 &&
                !(D_001A7E18[60].mask & 0x80000000)) {
                func_L01_00417F60(0xB99, 0x3C);
            }
        }
    }
    if (D_L01_001DFBC0_004DD928 > 0 && (D_L01_001DFBC0_004DD928 & 0x7F) == 0) {
        if (D_001426E0.fDF < 7) {
            cnt = 0;
            for (i = 0; i < 0x9C; i++) {
                if ((D_L01_002C5640_004DD928 + D_001425C0[i])->f8 == 0 && i != 9 && D_00142CA0[i] != 0) {
                    if (func_L01_00416968(i))
                        cnt++;
                }
                if (D_001426E0.f85 == 0 && (i == 0xB || i == 0x14)) {
                    if (D_00142CA0[i])
                        cnt--;
                }
                if (D_001426E0.fD6 != 0 && D_001426E0.fD6 == i) {
                    if (D_00142CA0[i])
                        cnt--;
                }
            }
            if (D_001A7C10[21].count == 0) {
                if (cnt >= 9 && D_001A7E18[19].count == 0) {
                    if (func_L01_00417F60(0xB3E, 0x13)) {
                        D_001426E0.fDF |= 1;
                        fe_func_0039EF28();
                    }
                } else if (cnt > 0x10 && !(D_001426E0.fDF & 2)) {
                    if (func_L01_00417F60(0xB3E, 0x13)) {
                        D_001426E0.fDF |= 2;
                        fe_func_0039EF28();
                    }
                }
            }
            if (cnt >= 9 && !(D_001426E0.fDF & 4)) {
                if (func_L01_0050FF18()) {
                    if (func_L01_00417F60(0x14FC, 0x11F)) {
                        D_001426E0.fDF |= 4;
                        fe_func_0039EF28();
                    }
                } else {
                    if (func_L01_00417F60(0x14FB, 0x11E)) {
                        D_001426E0.fDF |= 4;
                        fe_func_0039EF28();
                    }
                }
            }
        }
        /* rac2's voice line 0xa23 (rac2 src/pal/levels/shared/L00_002A6688-mode.c: f229c == 17 && f1bc > 250
         * && its history record 0x7a unseen), here help 0x14 between 0x13 and 0x15. Retail keeps only the first
         * two tests' lw/bne/lw/slti: the arm is a dead store (st is not read again), so flow deletes it, flow2's
         * one-pass tidy drops the third test's jump but not the slti's (its block still has two successors),
         * and jump2 deletes that jump once its arm is empty, leaving the compare. No live form exists: a live
         * arm emits code retail lacks, and an arm cse or jump can delete (empty, constant, fresh local) takes
         * the whole test with it (114) or leaves only lw/li (104). Precedent: rac2 src/pal/game/00335118-g8.c
         * (`if (missing > 0) played = vars->item + 1;`: flow deletes the arm and jump2 the emptied test). */
        if (D_001A4BE0.f25CC == 0x11 && D_001A4BE0.f1BC > 300 && D_001A7E18[20].count == 0)
            st = D_001A4BE0.f25C4;
        if (D_001A7E18[21].count == 0) {
            if (func_L01_00417EA0()) {
                if (D_00142668[0] == 200)
                    func_L01_00417F60(0xB40, 0x15);
            } else {
                if (D_00142668[0] == 100)
                    func_L01_00417F60(0xB40, 0x15);
            }
        }
    }
    if (D_001A4BE0.f1434 == 0 && (D_001A4BE0.f16B0 != 1 || func_L01_0045D358(0x28, 2, 0, 0) == 0)) {
        D_001A4BE0.f220 = 0;
    } else if (D_001A4BE0.f25C4 != 0) {
        D_001A4BE0.f220++;
    }
    if (D_001A4BE0.f220 > 0x3C) {
        {
            Stat_004DD928 *q;
            s32 x;
            q = D_001A7C10;
            if (q[37].count <= 0xFFFE)
                q[37].count++;
            x = D_001D4C38;
            if (q[37].time < x)
                q[37].time = x;
            q[37].mask = q[37].mask | (1 << D_001D545C) | 0x80000000;
        }
    }
    func_L01_004197F8();
}
/* localdecomp:end func_L01_004DD928 */
