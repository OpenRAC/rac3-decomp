/* NTSC-U counterpart of func_L04_00313DD0 (src/levels/shared/L04_00313DD0.c). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L04_00313AE0 */
extern f32 func_00389380(f32, f32);
extern f32 func_003893C8(f32, f32);
extern f32 func_00389468(f32, f32);
extern f32 func_00388A28(f32, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern f32 func_00388800(void *, void *);
extern f32 func_003887A0(void *);
extern f32 func_00388730(void *, void *);
extern void func_00388830(void *, void *, f32);
extern void func_00388BF0(void *, void *);
extern void func_003888F0(void *, void *, void *);
extern void func_00388468(void *, s32);
extern f32 func_003BE7F0(void *, s32, s32, f32);
extern f32 func_003BEBF8(void *, f32, f32);
extern s32 func_003BF5E0(void *);
extern s32 func_0039FE80(s32, s32, void *);
extern void func_L01_00441FB8(void *, s32, s32);
extern void func_L01_00452F40(void *, s32);
extern void (**func_L01_00438468(s32, s32))();
extern s32 func_L01_0045D358(s32, s32, s32, s32);
extern void func_L01_003E9588(s32, void *, void *, s32, s32, s32);
extern void func_L01_003E9510(s32, void *);
extern void func_L01_003E94A0(s32, void *);
extern void func_L01_003E9730(s32, s32);
extern void func_L01_0049FDB0(void *, void *);
extern void func_L01_00438430(s32);
extern void func_L01_00417F60(s32, s32);
extern f32 func_L01_0040C018(void *, void *);
extern void func_L01_0040BED8(void *, void *, f32);
extern void func_L01_00445168(void *, void *, f32, f32, f32, f32);
extern void func_L01_00445558(void *, f32, s32, f32);
extern void func_L01_0050BB98(s32, s32, f32);
extern s32 func_L02_003E4788(void *, void *, f32);
extern s32 func_L04_00508950_00313AE0(s32, s32);
extern void func_L04_003FB828(s32, f32, f32);
extern void func_L04_004AF8A0(void *, s32, void *, s32, void *);

typedef struct {
    u8 pad0000[0x80];
    f32 position[4];
    u8 pad0090[0x8];
    f32 yaw;
    u8 pad009C[0x54];
    u8 motionState[0xA0];
    u8 pad0190[0x10];
    f32 targetYaw;
    u8 pad01A4[0x14];
    s32 modeTimer;
    u8 pad01BC[0xC08 - 0x1BC];
    s32 animFlags;
    s32 animBusy;
    u8 pad0C10[0x1200 - 0xC10];
    s32 canInteract;
    u8 pad1204[0x121A - 0x1204];
    u8 interactBusy;
    u8 pad121B[0x1228 - 0x121B];
    s32 groundState;
    u8 pad122C[0x2260 - 0x122C];
    f32 stickY;
    f32 stickX;
    u8 pad2268[0x25C0 - 0x2268];
    u8 *moby;
    s32 moveState;
    u8 pad25C8[0x25E4 - 0x25C8];
    u8 disabled;
} CrankPlayer;
extern CrankPlayer D_001A4BE0;
extern u8 D_001A4C78[];
extern u8 D_001A7E18[];
extern u8 D_001BBE90[];
extern u8 D_001BBC40[];
extern s32 D_001D545C;
extern s32 D_001D4C38;
extern u8 D_001D5469;
extern f32 D_L04_001DC590;
extern u8 *D_L04_001DFE20;
extern u8 *D_L04_001DFF00;
extern s32 D_L04_001E2910[];
extern u8 D_L04_001E28C0[];
extern u8 *D_L04_0021D460[];
extern u8 D_L04_002357F0[];
typedef struct { u8 pad[0x464]; u8 collected[0]; } CrankLevelState;
extern CrankLevelState D_L04_00236400;
__asm__(".extern D_L04_001DC590, 4");

/* The bolt crank's update (shared by levels 04, 16, 18, 22 and 29): rac2's matched
 * bolt_crank_update_pal (rac2 src/pal/levels/06_notak/L06_0041DED0-sw.c) is the same code, with rac3's
 * extra states 0, 6 and 7, the hero state at its rac3 offsets and the crank's variables 0x40 further on.
 * Case 3's player-motion step is per-instruction VU0 asm; its hero-position copy goes through a 128-bit
 * local. */
void func_L04_00313AE0(u8 *m) {
    u8 *pv = (*(u8 **)(m + 0x68));

    if (pv == 0) {
        *(f32 *)(m + 0xF8) = func_00389380(*(f32 *)(m + 0xF8), 0.104719765f);
        return;
    }
    {
        u8 *h = (u8 *)&D_001A4BE0;
        if (*(s32 *)(h + 0x25C4) != 0x37 && m[0x20] == 3) {
            func_L01_00441FB8(m, 1, -1);
            if (D_L04_001E2910[0] != 0) {
                func_L01_003E9730(0, 4);
            }
            return;
        }
    }
    switch (m[0x20]) {
    case 0:
        func_L01_00452F40(m, 0);
        if (*(s32 *)(pv + 0x30) > 0) {
            void (**vt)() = func_L01_00438468(0x19E1, 0x6C);
            *(s32 *)(pv + 0x30) = -1;
            pv[0x3E] = 8;
            (*vt[0])(m);
            return;
        }
        *(f32 *)(pv + 0x7C) = *(f32 *)(m + 0x18);
        qzero(pv + 0x80);
        func_L01_00441FB8(m, 1, -1);
        if (*(f32 *)(pv + 0x40) == 1.0f) {
            *(f32 *)(m + 0x18) = *(f32 *)(pv + 0x7C) - 0.5f;
            func_L01_00441FB8(m, 5, -1);
            if (*(s32 *)(pv + 0x30) != 0) {
                func_L01_00438468(0x19E1, 0x6C)[2](m, 1);
            } else {
                func_L01_00452F40(m, 1);
            }
            return;
        }
        *(f32 *)(pv + 0x40) = 0.0f;
        break;
    case 1:
        if (m < D_L04_001DFE20 && *(s32 *)(pv + 0x30) == 0) {
            u16 id = *(u16 *)(m + 0xB2);
            if (D_L04_00236400.collected[(s16)id] != 0) {
                goto open;
            }
            {
                s32 b = D_001BBE90[((s16)id >> 1) + (D_001D545C << 10)];
                if (id & 1) {
                    if ((b >> 4) & 7) {
                        goto open;
                    }
                } else if (b & 7) {
                open:
                    *(f32 *)(m + 0x18) = *(f32 *)(m + 0x18) - 0.5f;
                    func_L01_00441FB8(m, 5, -1);
                    *(f32 *)(pv + 0x40) = 1.0f;
                    if (*(s32 *)(pv + 0x30) != 0) {
                        func_L01_00438468(0x19E1, 0x6C)[2](m, 1);
                    } else {
                        func_L01_00452F40(m, 1);
                    }
                    return;
                }
            }
        }
        {
            if (func_00388800(m + 0x10, D_001A4BE0.position) < 3.0f && !D_001A4BE0.interactBusy && !D_001A4BE0.disabled &&
                func_00389468(D_001A4BE0.yaw, func_00388A28(*(f32 *)(m + 0x10) - D_001A4BE0.position[0], *(f32 *)(m + 0x14) - D_001A4BE0.position[1])) < 19.198622f &&
                fabs_asm(D_001A4BE0.position[2] - 0.3f - *(f32 *)(m + 0x18)) < 0.2f && D_001A4BE0.groundState == 9 && D_001A4BE0.canInteract != 0 &&
                func_L01_0045D358(0x80, 12, 0, 0) != 0 && *(u32 *)(pv + 0x54) >= 31 && *(f32 *)(m + 0x18) == *(f32 *)(pv + 0x7C) &&
                *(f32 *)(pv + 0x40) < 1.0f) {
                s32 ok = 1;
                s32 i;
                u8 *o;
                *(u32 *)(pv + 0x54) = 0;
                D_L04_001DC590 = 0.0f;
                i = 0;
                o = D_L04_0021D460[0];
                while (o != 0) {
                    if (func_003BF5E0(o) == 0) {
                        if ((*(u8 **)(o + 0x24)) == 0 || (*(u8 **)(o + 0x24))[0x46] != 0x16) {
                            if (func_L02_003E4788(m + 0x10, o + 0x10, 4.5f) != 0) {
                                ok = 0;
                                break;
                            }
                        }
                    }
                    i++;
                    o = D_L04_0021D460[i];
                }
                if (ok) {
                    func_L04_00508950_00313AE0(0x37, 1);
                    func_L01_003E9588(0, D_L04_001E28C0, D_L04_001E28C0 + 0x10, 3, 180, 0);
                    func_L01_003E9510(0, D_L04_001DFF00 + (*(s32 *)(pv + 0x60) << 7) + 0x70);
                    func_L01_003E94A0(0, D_L04_001DFF00 + (*(s32 *)(pv + 0x60) << 7) + 0x30);
                    func_L04_003FB828(0, *(f32 *)(pv + 0x68), *(f32 *)(pv + 0x6C));
                    func_L01_00441FB8(m, 3, -1);
                    *(f32 *)(pv + 0x64) = 0.0f;
                    *(f32 *)(pv + 0x58) = *(f32 *)(pv + 0x40) * (*(f32 *)(pv + 0x70) * 6.2831855f);
                    return;
                }
            } else if (*(f32 *)(pv + 0x40) < 1.0f) {
                (*(u32 *)(pv + 0x54))++;
                func_003BEBF8(pv + 0x40, 0.0f, 0.0166666675f);
                if (0.0f < *(f32 *)(pv + 0x40)) {
                    *(f32 *)(m + 0xF8) = func_003893C8(*(f32 *)(m + 0xF8), *(f32 *)(pv + 0x70) * 6.2831855f / 60.0f);
                }
                *(f32 *)(m + 0x18) = *(f32 *)(m + 0x18) + 0.00833333377f;
                if (*(f32 *)(pv + 0x7C) <= *(f32 *)(m + 0x18)) {
                    *(f32 *)(m + 0x18) = *(f32 *)(pv + 0x7C);
                }
            } else if (*(s32 *)(pv + 0x78) != 0) {
                if (m < D_L04_001DFE20 && *(s32 *)(pv + 0x30) == 0 && *(s32 *)(pv + 0x74) != -1 &&
                    !(D_001BBC40[m[0xB0] + D_001D545C * 16] & 0x80)) {
                    func_L04_004AF8A0(pv + 0x40, 4, m, 2, D_L04_002357F0);
                    func_L01_00438430(m[0xB0]);
                    if (*(s32 *)(pv + 0x74) != -1) {
                        u8 *c = D_L04_001DFF00 + (*(s32 *)(pv + 0x74) << 7);
                        func_L01_0049FDB0(c + 0x30, c + 0x70);
                    }
                }
                *(f32 *)(m + 0x18) = *(f32 *)(m + 0x18) - 0.00833333377f;
                if (*(f32 *)(m + 0x18) <= *(f32 *)(pv + 0x7C) - 0.5f) {
                    *(f32 *)(m + 0x18) = *(f32 *)(pv + 0x7C) - 0.5f;
                }
            }
            {
            u8 *g = D_001A7E18;
            if (*(u16 *)(g + 0x8A84) == 0 && func_L01_0040C018(m + 0x10, D_001A4BE0.position) < 9.0f) {
                u32 t = D_001D4C38;
                u32 cur = *(u32 *)(g + 0x22C);
                if (t - cur >= 1081 || cur == 0) {
                    func_L01_00417F60(0xB8B, 0x2E);
                    return;
                }
                if (cur < t) {
                    *(u32 *)(g + 0x22C) = t;
                }
            }
            }
        }
        break;
    case 3: {
        u8 *hero = (u8 *)&D_001A4BE0;
        f32 mat[16] __attribute__((aligned(16)));
        vu0_v4 v40, v50, v60, v70, v80, v90, vA0;
        vu0_q vB0;
        f32 ang, ang2, z, d, t, groundHeight;

        *(vu0_q *)&v80 = 0;
        {
            u8 *c = D_L04_001E28C0;
            v80.z = *(f32 *)(c + 0x18);
        }
        *(vu0_q *)&v70 = *(vu0_q *)&v80;
        ang = func_00388A28(*(f32 *)(hero + 0x80) - *(f32 *)(m + 0x10), *(f32 *)(hero + 0x84) - *(f32 *)(m + 0x14));
        if ((func_L01_0045D358(0x80, 7, 0, 0) != 0 && *(s32 *)(hero + 0x1B8) >= 61) || *(f32 *)(pv + 0x40) == 1.0f) {
            func_L04_00508950_00313AE0(0, 1);
            if (*(s32 *)(pv + 0x78) != 0) {
                func_L01_00441FB8(m, 1, -1);
            } else if (*(f32 *)(pv + 0x40) == 1.0f) {
                {
                    u8 *g = D_001A7E18;
                    if (*(u16 *)(g + 0x8A84) == 0) {
                        *(u16 *)(g + 0x8A84) = 1;
                    }
                }
                if (m < D_L04_001DFE20 && *(s32 *)(pv + 0x30) == 0) {
                    u16 id;
                    func_L04_004AF8A0(pv + 0x40, 4, m, 2, D_L04_002357F0);
                    func_L01_00441FB8(m, 4, -1);
                    id = *(u16 *)(m + 0xB2);
                    if (id & 1) {
                        u8 *p = &D_001BBE90[((s16)id >> 1) + (D_001D545C << 10)];
                        if (((*p >> 4) & 7) != 7) {
                            *p += 0x10;
                        }
                    } else {
                        u8 *p = &D_001BBE90[((s16)id >> 1) + (D_001D545C << 10)];
                        if ((*p & 7) != 7) {
                            *p += 1;
                        }
                    }
                    func_0039FE80(0, 0, m);
                    if (*(s32 *)(pv + 0x74) != -1 && !(D_001BBC40[m[0xB0] + D_001D545C * 16] & 0x80)) {
                        func_L04_004AF8A0(pv + 0x40, 4, m, 2, D_L04_002357F0);
                        func_L01_00438430(m[0xB0]);
                        if (*(s32 *)(pv + 0x74) != -1) {
                            u8 *c = D_L04_001DFF00 + (*(s32 *)(pv + 0x74) << 7);
                            func_L01_0049FDB0(c + 0x30, c + 0x70);
                        }
                    }
                } else {
                    func_L01_00441FB8(m, 4, -1);
                    func_0039FE80(0, 0, m);
                }
            }
            if (*(s32 *)(pv + 0x90) != -1) {
                func_L01_003E9730(0, 4);
                func_L01_003E9588(0, D_L04_001E28C0, D_L04_001E28C0 + 0x10, 2, 180, 0);
                func_L01_003E9510(0, D_L04_001DFF00 + (*(s32 *)(pv + 0x90) << 7) + 0x70);
                func_L01_003E94A0(0, D_L04_001DFF00 + (*(s32 *)(pv + 0x90) << 7) + 0x30);
                return;
            }
            func_L01_003E9730(0, 4);
            return;
        }
        qzero(&v40);
        v40.x = -*(f32 *)(hero + 0x2260);
        v40.y = -*(f32 *)(hero + 0x2264);
        t = func_003887A0(&v40);
        if (1.0f < t) {
            func_L01_0040BED8(&v40, &v40, t);
        }
        func_00388BF0(mat, &v70);
        func_003888F0(&v40, &v40, mat);
        v60.x = func_00388960(*(f32 *)(((*(u8 **)(hero + 0x25C0))) + 0xF8));
        v60.y = func_00388978(*(f32 *)(((*(u8 **)(hero + 0x25C0))) + 0xF8));
        v60.z = 0.0f;
        d = func_00388730(pv + 0x80, &v40) - *(f32 *)(pv + 0x5C);
        if (d > 0.00152777787f) {
            d = 0.00152777787f;
        }
        if (d < -0.00152777787f) {
            d = -0.00152777787f;
        }
        *(vu0_q *)(pv + 0x80) = *(vu0_q *)&v40;
        *(f32 *)(pv + 0x5C) = *(f32 *)(pv + 0x5C) + d;
        if (*(f32 *)(pv + 0x5C) > 0.0616666712f) {
            *(f32 *)(pv + 0x5C) = 0.0616666712f;
        }
        if (*(f32 *)(pv + 0x5C) < 0.0f) {
            *(f32 *)(pv + 0x5C) = 0.0f;
        }
        if (fabs_asm(*(f32 *)(pv + 0x5C)) < 0.000381944468f) {
            *(f32 *)(pv + 0x5C) = 0.0f;
        }
        func_00388830(&v50, &v60, *(f32 *)(pv + 0x5C));
        if ((*(s32 *)(hero + 0xC08) & 2) && (*(u8 **)(hero + 0x25C0))[0x43] == 0x3F) {
            func_L01_0050BB98(0x3A, 0, 7.0f);
        }
        if ((*(u8 **)(hero + 0x25C0))[0x43] != 0x3F) {
            u8 *h1 = (u8 *)&D_001A4BE0;
            if (*(s32 *)(h1 + 0xC0C) == 0) {
                if ((*(u8 **)(h1 + 0x25C0))[0x42] == 0x3B && fabs_asm(*(f32 *)(pv + 0x5C)) == 0.0f) {
                    func_L01_0050BB98(0x3A, 0, 14.0f);
                } else {
                    u8 *h2 = (u8 *)&D_001A4BE0;
                    if ((*(u8 **)(h2 + 0x25C0))[0x42] == 0x3A) {
                        if (*(f32 *)(pv + 0x5C) > 0.0f) {
                            func_L01_0050BB98(0x3B, 0, 14.0f);
                        }
                    } else {
                        u8 *h2b = (u8 *)&D_001A4BE0;
                        if ((*(u8 **)(h2b + 0x25C0))[0x42] == 0x3B && *(f32 *)(pv + 0x5C) > 0.0370000042f) {
                            func_L01_0050BB98(0x3C, 0, 14.0f);
                        } else {
                            u8 *h3 = (u8 *)&D_001A4BE0;
                            if ((*(u8 **)(h3 + 0x25C0))[0x42] == 0x3C && *(f32 *)(pv + 0x5C) < 0.0246666688f) {
                                func_L01_0050BB98(0x3B, 0, 16.0f);
                            }
                        }
                    }
                }
            }
        }
        z = D_001A4BE0.position[2];
        vec_add_ba(D_001A4BE0.position, D_001A4BE0.position, &v50);
        ang2 = func_00388A28(D_001A4BE0.position[0] - *(f32 *)(m + 0x10), D_001A4BE0.position[1] - *(f32 *)(m + 0x14));
        v50.x = func_00388960(ang2) * 1.05f;
        v50.y = func_00388978(ang2) * 1.05f;
        *(s32 *)&v50.z = 0;
        {
            vu0_q c, x, y;
            __asm__("lqc2 %0, %1" : "=j"(c) : "m"(*(vu0_q *)D_001A4BE0.position));
            __asm__("sqc2 %1, %0" : "=m"(vB0) : "j"(c));
            __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(vu0_q *)(m + 0x10)));
            __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(vu0_q *)&v50));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
            __asm__("sqc2 %1, %0" : "=m"(v80) : "j"(x));
            __asm__("lqc2 %0, %1" : "=j"(c) : "m"(v80));
            __asm__("lqc2 %0, %1" : "=j"(x) : "m"(vB0));
            __asm__("vsub.xyz %0, %1, %2" : "=j"(c) : "j"(c), "j"(x));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_q *)&v90) : "j"(c));
        }
        *(s32 *)&v90.z = 0;
        vA0.x = -func_003887A0(&v90);
        func_L01_00445168(&vA0, &D_L04_001DC590, 0.0f, 0.0149999997f, 0.300000012f, 0.116666675f);
        func_00388830(&v90, &v90, D_L04_001DC590);
        vec_add_ab(D_001A4BE0.position, D_001A4BE0.position, &v90);
        D_001A4BE0.position[2] = z;
        if (D_001D5469) {
            D_001A4BE0.targetYaw = func_00389380(-1.5707964f, ang2);
        } else {
            D_001A4BE0.targetYaw = func_00389380(1.5707964f, ang2);
        }
        {
        f32 *playerYaw = (f32 *)D_001A4C78;
        CrankPlayer *player = (CrankPlayer *)((u8 *)playerYaw - 0x98);
        func_L01_00445558(playerYaw, player->targetYaw, 0, 0.104719765f);
        *(f32 *)(pv + 0x64) = *(f32 *)(pv + 0x64) + 0.00272222236f;
        player->position[2] -= *(f32 *)(pv + 0x64) - 2.0f;
        groundHeight = func_003BE7F0(player->position, 0, 0, 0.5f);
        player->position[2] -= 2.0f;
        if (player->position[2] < groundHeight) {
            player->position[2] = groundHeight;
            *(s32 *)(pv + 0x64) = 0;
        }
        if (player->moby[0x43] != 0x3F) {
            f32 a = func_00389380(0.2617994f, ang2);
            func_L01_00445558(m + 0xF8, a, 0, 0.0523598827f);
            if (func_003893C8(*(f32 *)(m + 0xF8), a) > 1.0471976f) {
                *(f32 *)(m + 0xF8) = func_003893C8(*(f32 *)(m + 0xF8), 1.0471976f);
            } else if (func_003893C8(*(f32 *)(m + 0xF8), a) < -1.0471976f) {
                *(f32 *)(m + 0xF8) = func_00389380(*(f32 *)(m + 0xF8), 1.0471976f);
            }
        }
        }
        *(f32 *)(pv + 0x58) = *(f32 *)(pv + 0x58) + func_00389468(ang2, ang);
        *(f32 *)(pv + 0x40) = *(f32 *)(pv + 0x58) / (*(f32 *)(pv + 0x70) * 6.2831855f);
        if (1.0f < *(f32 *)(pv + 0x40)) {
            *(f32 *)(pv + 0x40) = 1.0f;
        }
        if (*(f32 *)(pv + 0x40) < 0.0f) {
            *(f32 *)(pv + 0x40) = 0.0f;
        }
        func_00388468(D_001A4BE0.motionState, 0xA0);
        return;
    }
    case 4:
        *(f32 *)(m + 0x18) = *(f32 *)(m + 0x18) - 0.00833333377f;
        if (*(f32 *)(m + 0x18) <= *(f32 *)(pv + 0x7C) - 0.5f) {
            if (*(s32 *)(pv + 0x90) != -1) {
                func_L01_003E9730(0, 4);
            }
            *(f32 *)(m + 0x18) = *(f32 *)(pv + 0x7C) - 0.5f;
            func_L01_00441FB8(m, 5, -1);
            *(f32 *)(pv + 0x40) = 1.0f;
            if (*(s32 *)(pv + 0x30) != 0) {
                func_L01_00438468(0x19E1, 0x6C)[2](m, 1);
            } else {
                func_L01_00452F40(m, 1);
            }
            return;
        }
        break;
    case 5:
        *(f32 *)(pv + 0x40) = 1.0f;
        if (*(s32 *)(pv + 0x30) != 0) {
            func_L01_00438468(0x19E1, 0x6C)[2](m, 1);
        } else {
            func_L01_00452F40(m, 1);
        }
        return;
    case 6:
        *(f32 *)(pv + 0x40) = 0.0f;
        if (*(s32 *)(pv + 0x30) != 0) {
            func_L01_00438468(0x19E1, 0x6C)[2](m, 0);
        } else {
            func_L01_00452F40(m, 0);
        }
        *(f32 *)(m + 0x18) = *(f32 *)(pv + 0x7C) - 0.5f;
        break;
    case 7:
        if (*(f32 *)(m + 0x18) == *(f32 *)(pv + 0x7C) - 0.5f) {
            func_0039FE80(0, 0, m);
        }
        *(f32 *)(m + 0x18) = *(f32 *)(m + 0x18) + 0.00833333377f;
        if (*(f32 *)(pv + 0x7C) <= *(f32 *)(m + 0x18)) {
            *(f32 *)(m + 0x18) = *(f32 *)(pv + 0x7C);
            func_L01_00441FB8(m, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L04_00313AE0 */
