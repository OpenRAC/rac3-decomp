#include "common.h"
#include "vu0.h"

typedef struct T_0034F950 {
    u8 pad_00[0xD4];
    s32 f_D4;
    s32 f_D8;
    s32 f_DC;
} T_0034F950;
typedef struct U_0034F950 {
    u8 pad_00[0x68];
    T_0034F950 *f_68;
} U_0034F950;

/* localdecomp:start func_L36_0034E8C0 */
__asm__(".extern D_L36_001DD3C4, 4");
__asm__(".extern D_L36_001DD360, 4");
__asm__(".extern D_L36_001DD35C, 4");
__asm__(".extern D_L36_001DD3C0, 4");
__asm__(".extern D_L36_001DD3BC, 4");
__asm__(".extern D_L36_001DD3C8, 4");
__asm__(".extern D_L36_001DD364, 4");
__asm__(".extern D_L36_001DD358, 4");
__asm__(".extern D_L36_001DD3DC, 4");
__asm__(".extern D_L36_001DD424, 4");
__asm__(".extern D_L36_001DD41C, 4");
__asm__(".extern D_L36_001DD434, 4");
__asm__(".extern D_L36_001DD42C, 4");
__asm__(".extern D_L36_001DD438, 4");
__asm__(".extern D_L36_001DD430, 4");
__asm__(".extern D_L36_001DD428, 4");
__asm__(".extern D_L36_001DD37C, 4");
__asm__(".extern D_L36_001DD380, 4");
__asm__(".extern D_L36_001DD3E0, 4");
__asm__(".extern D_L36_001DD3E4, 4");
__asm__(".extern D_L36_001DD3E8, 4");
__asm__(".extern D_L36_001DD3EC, 4");
__asm__(".extern D_L36_001DD3F0, 4");
__asm__(".extern D_L36_001DD3F4, 4");
__asm__(".extern D_L36_001DD3F8, 4");
__asm__(".extern D_L36_001DD3FC, 4");
__asm__(".extern D_L36_001DD400, 4");
__asm__(".extern D_L36_001DD404, 4");
__asm__(".extern D_L36_001DD408, 4");
__asm__(".extern D_L36_001DD3D8, 4");
extern s32 D_L36_001DD3C4;
extern s32 D_L36_001DD360;
extern s32 D_L36_001DD35C;
extern f32 D_L36_001DD3C0;
extern f32 D_L36_001DD3BC;
extern s32 D_L36_001DD3C8;
extern f32 D_L36_001DD364;
extern f32 D_L36_001DD358;
extern f32 D_L36_001DD3DC;
extern f32 D_L36_001DD424;
extern f32 D_L36_001DD41C;
extern s32 D_L36_001DD434;
extern f32 D_L36_001DD42C;
extern f32 D_L36_001DD438;
extern f32 D_L36_001DD430;
extern s32 D_L36_001DD428;
extern f32 D_L36_001DD37C;
extern f32 D_L36_001DD380;
extern s32 D_L36_001DD3E0;
extern s32 D_L36_001DD3E4;
extern s32 D_L36_001DD3E8;
extern s32 D_L36_001DD3EC;
extern s32 D_L36_001DD3F0;
extern s32 D_L36_001DD3F4;
extern s32 D_L36_001DD3F8;
extern s32 D_L36_001DD3FC;
extern s32 D_L36_001DD400;
extern s32 D_L36_001DD404;
extern s32 D_L36_001DD408;
extern s32 D_L36_001DD3D8;
extern f32 D_L36_001E1870;
extern f32 D_L36_001E1874;
extern f32 D_L36_001E1878;
extern f32 D_L36_001E187C;
extern f32 D_L36_001E1880;
extern f32 D_L36_001E1884;
extern s32 D_L36_001DEEAC;
extern u8 *D_L36_001DFB28;
extern u8 *D_L36_001DFB1C;
extern u8 *D_L36_001DFC00;
extern s32 D_L36_001DF6C0;
typedef struct S_0034E8C0 {
    s32 v[4];
} S_0034E8C0;
extern S_0034E8C0 D_L36_001DD440;
typedef struct E_0034E8C0 {
    vu0_v4 f00;
    u8 pad_10[0x5C - 0x10];
    s32 f5C;
} E_0034E8C0;
typedef struct P_0034E8C0 {
    f32 f00;
    s16 f04;
    u8 pad_06[0x84 - 0x06];
    s32 f84[2];
} P_0034E8C0;
typedef struct A_0034E8C0 {
    u8 pad_00[0xC];
    f32 f0C;
    u8 pad_10[0x10];
} A_0034E8C0;
typedef struct R_0034E8C0 {
    u8 pad_00[0x40];
    A_0034E8C0 f40[1];
} R_0034E8C0;
typedef struct Q_0034E8C0 {
    u8 pad_00[0x60];
    vu0_v4 f60;
    u8 pad_70[0x78 - 0x70];
    s32 f78;
    s32 f7C;
} Q_0034E8C0;
typedef struct V_0034E8C0 {
    u8 pad_00[0x34];
    s16 f34;
    u8 pad_36[0xB0 - 0x36];
    vu0_v4 fB0;
    vu0_v4 fC0;
    s32 fD0;
    s32 fD4;
    s32 fD8;
    s32 fDC;
    u8 pad_E0[4];
    s32 fE4;
    u8 pad_E8[4];
    s32 fEC;
    s32 fF0;
    u8 pad_F4[4];
    s32 fF8;
    u8 pad_FC[4];
    u8 *f100;
    s32 f104;
    s32 f108;
    u8 pad_10C[4];
    u8 *f110;
    f32 f114;
    f32 f118;
    f32 f11C;
    f32 f120;
    u8 pad_124[4];
    u8 *f128;
    u8 pad_12C[4];
    u8 *f130;
    u8 *f134[4];
    s32 f144[4];
    s32 f154[4];
} V_0034E8C0;
extern u8 D_00142732[];
extern u8 D_001A4BE0[];
extern vu0_v4 D_001A4C60;
extern f32 D_001A4C64[];
extern s32 func_L01_004561B8(u8 *);
extern void func_L01_00456230(void *, s32);
extern void func_003A52A0(s32, s32, void *);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_003303B8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_004AA7E8(u8 *a0, s32 a1);
extern void func_L36_00350330(u8 *);
extern void func_003C3A10(void *, s32, s32, s32);
extern f32 func_0038DB48(f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_003C4088(f32, f32, f32);
extern s32 func_0038CAD0(void *);
extern void func_003C2F58(void *, s32, void *);
extern f32 func_0038CF00(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L31_003478E8(void *, void *, void *, f32, f32, f32, f32, f32, f32, f32, s32);
extern void func_003C41A0(void *, void *, f32, f32, f32, f32);
extern void func_L36_00354B28(u8 *);
extern void func_L36_00355388(u8 *, void *);
extern u8 *func_L36_00355330(u8 *, s32);
extern s32 func_L31_003494B0(void *, s32);
extern void func_L36_0034F950(U_0034F950 *);
extern void func_L36_0034FA10(u8 *, s32);
extern void func_L36_0034FB20(u8 *);
extern void func_L36_0034FE78(u8 *);
extern s32 func_00382380(void *, s32, s32);

/* Update of the vid-comic boss. It waits for the hero, flies into its robot body and lets it
   fight; each time the body is destroyed, either a second moby takes a turn before the boss
   climbs back in or, after enough rounds, the boss hovers over the arena choosing its own
   attacks until it dies. */
void func_L36_0034E8C0(u8 *moby) {
    V_0034E8C0 *pvars;
    u8 *other;
    u8 *hero;
    f32 phase;
    f32 distance;
    s32 i;
    s32 k;
    vu0_v4 accel;

    pvars = *(V_0034E8C0 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0x42:
        if (func_L01_004561B8(moby)) {
            func_003A52A0(3, 0, moby);
            D_00142732[0] = 1;
            for (other = D_L36_001DFB28; other != 0; other = *(u8 **)(other + 0x28)) {
                if (*(s16 *)(other + 0xAA) == 0x1644 && (*(s32 *)(*(u8 **)(other + 0x68) + 0xA0) & 2)) {
                    func_L01_004450F0(other, 0x42, -1);
                }
            }
            func_L01_003303B8(moby + 0x10, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 0.9f, 0.0f, 0.0f, 2.0f,
                              1, 1, 0, 0, 1, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & ~0x1000;
            func_L01_004AA7E8(moby, 1);
        }
        break;
    case 0:
        func_L36_00350330(moby);
        func_L01_004450F0(moby, 5, -1);
        break;
    case 1:
        if (func_L01_004561B8(moby)) {
            pvars->fD0 = D_L36_001DD3C4;
            moby[0xBC] = 0;
            if (moby[0x43] != 1) {
                func_003C3A10(moby, 1, 0, D_L36_001DD360);
            }
            moby[0x31] = 1;
            *(u16 *)(moby + 0x34) &= ~1;
        }
        if (moby[0xBC] == 0) {
            moby[0x23] = (1.0f - (f32)pvars->fD0 / (f32)D_L36_001DD3C4) * 128.0f;
            phase = func_0038DB48((f32)(pvars->fD0 % D_L36_001DD35C) * 6.2831855f / (f32)D_L36_001DD35C);
            pvars->fB0.x = func_003C4088(pvars->f114, pvars->f118,
                                               D_L36_001DD3BC + D_L36_001DD3C0 * func_0038D098(phase));
            hero = D_001A4BE0;
            pvars->fB0.y = *(f32 *)(hero + 0x84);
            pvars->fB0.z = func_003C4088(pvars->f11C, pvars->f120,
                                               D_L36_001DD3BC + D_L36_001DD3C0 * func_0038D0B0(phase));
            if (func_0038CAD0(&pvars->fD0)) {
                pvars->fB0.x = func_003C4088(pvars->f114, pvars->f118, 0.5f);
                pvars->fB0.y = *(f32 *)(hero + 0x84);
                pvars->fB0.z = func_003C4088(pvars->f11C, pvars->f120, 0.5f);
                pvars->fD0 = D_L36_001DD3C8;
                moby[0xBC] = 1;
            }
        } else if (moby[0xBC] == 1) {
            if (func_0038CAD0(&pvars->fD0)) {
                if (moby[0x43] != 3) {
                    func_003C3A10(moby, 3, 0, D_L36_001DD360);
                }
                func_003C2F58(pvars->f128, 2, &pvars->fB0);
                pvars->fB0.y = D_001A4C64[0];
                moby[0xBC] = 2;
            }
        } else {
            {
            vu0_v4 v;

            v.x = func_003C4088(pvars->f114, pvars->f118, 0.5f);
            v.y = D_001A4C64[0];
            v.z = func_003C4088(pvars->f11C, pvars->f120, 0.5f);
            distance = func_0038CF00(moby + 0x10, &pvars->fB0);
            moby[0x23] = distance * 128.0f / func_0038CF00(&v, &pvars->fB0);
            }
            if (func_0038CF00(moby + 0x10, &pvars->fB0) < D_L36_001DD364) {
                f32 h;
                f32 t;

                *(s32 *)(moby + 0x98) = 0;
                *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & ~0x1000;
                func_L01_004AA7E8(moby, 1);
                h = pvars->f34;
                t = (*(P_0034E8C0 **)(pvars->f128 + 0x68))->f04;
                D_L36_001E1884 = h;
                D_L36_001E1880 = h;
                D_L36_001E1874 = t;
                D_L36_001E1870 = t;
                D_L36_001E187C = t;
                D_L36_001E1878 = t;
                func_L01_004450F0(moby, 3, -1);
            }
        }
        vec_sub_ba(&accel, &pvars->fB0, moby + 0x10);
        func_0038CF68(&accel, &accel, D_L36_001DD358);
        vec_add_ab(&pvars->fC0, &pvars->fC0, &accel);
        func_L31_003478E8(moby, moby + 0x10, &pvars->fC0, 0.0f,
                          D_L36_001DD3DC * *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24),
                          D_L36_001DD424, D_L36_001DD424, D_L36_001DD424, D_L36_001DD41C, 0.0f, 0);
        break;
    case 2:
        if (func_L01_004561B8(moby)) {
            *(u16 *)(moby + 0x34) &= ~0x41;
            *(u16 *)(moby + 0x34) |= *(u16 *)(*(u8 **)(moby + 0x24) + 0x44) & 0x1000;
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
            *(u16 *)(pvars->f130 + 0x34) &= ~0x41;
            *(u16 *)(pvars->f130 + 0x34) |= *(u16 *)(*(u8 **)(pvars->f130 + 0x24) + 0x44) & 0x1000;
            *(s32 *)(pvars->f130 + 0x98) = *(s32 *)(*(u8 **)(pvars->f130 + 0x24) + 0x10);
            qzero(&pvars->fC0);
            moby[0x23] = 0x80;
            pvars->fD4 = 1;
            pvars->fDC = -1;
            pvars->fD8 = 3;
        }
        if (pvars->fD8 == 2) {
            for (i = 0; i < 4; i++) {
                u8 *e = pvars->f134[i];

                if (e != 0 && (*(E_0034E8C0 **)(e + 0x68))->f5C == 1) {
                    vu0_v4 v;
                    vu0_v4 w2;

                    v = *(vu0_v4 *)(e + 0x10);
                    v.z = *(f32 *)(pvars->f110 + 0x38) + D_L36_001DD42C;
                    v.z = v.z + D_L36_001DD438 * func_0038D098((f32)(D_L36_001DF6C0 % D_L36_001DD434) * 6.2831855f /
                                                               (f32)D_L36_001DD434);
                    func_003C41A0(pvars->f134[i] + 0x18, &pvars->f144[i], v.z, 0.006f, 0.006f,
                                  0.10000001f);
                    if (func_0038CF00(&v, pvars->f134[i] + 0x10) < D_L36_001DD430 &&
                        func_0038CAD0(&pvars->f154[i])) {
                        func_L36_00354B28(pvars->f134[i]);
                        vec_sub_ab(&w2, &D_001A4C60, &(*(E_0034E8C0 **)(pvars->f134[i] + 0x68))->f00);
                        func_0038CF68(&w2, &w2, 0.20000002f);
                        func_L36_00355388(pvars->f134[i], &w2);
                        pvars->f134[i] = 0;
                    }
                }
            }
        } else {
            for (k = 0; k < 4; k++) {
                if (pvars->f134[k] != 0) {
                    (*(E_0034E8C0 **)(pvars->f134[k] + 0x68))->f5C = 0;
                }
                pvars->f134[k] = 0;
                pvars->f144[k] = 0;
                pvars->f154[k] = D_L36_001DD428;
            }
        }
        /* Attack: 0 idle, 1 summon enemies, 2 throw body pieces, 3 command the second moby, 4
           recoil from a hit. */
        switch (pvars->fD8) {
        case 0:
            if (pvars->fD4) {
                pvars->fD4 = 0;
                if (moby[0x43] != 1) {
                    func_003C3A10(moby, 1, 0, D_L36_001DD360);
                }
                pvars->fD0 = D_L36_001DD3E0;
            }
            pvars->fB0 = D_001A4C60;
            if (func_0038CAD0(&pvars->fD0)) {
                func_L36_0034F950((U_0034F950 *)moby);
            }
            break;
        case 3:
            if (pvars->fD4) {
                pvars->fD4 = 0;
                pvars->fE4 = 0;
                if (moby[0x43] != 2) {
                    func_003C3A10(moby, 2, 0, D_L36_001DD360);
                }
                func_L36_0034FA10(moby, 5);
                func_L01_00456230(pvars->f130, 1);
                (*(Q_0034E8C0 **)(pvars->f130 + 0x68))->f78 = D_L36_001DD404;
                pvars->fD0 = 5;
            }
            if (pvars->fE4) {
                if (func_0038CAD0(&pvars->fD0)) {
                    func_L36_0034F950((U_0034F950 *)moby);
                }
            } else if (func_0038CAD0(&pvars->fD0) && (pvars->f130)[0x20] == 0x42) {
                pvars->fE4 = pvars->fE4 + 1;
                pvars->fD0 = D_L36_001DD400;
                if (moby[0x43] != 1) {
                    func_003C3A10(moby, 1, 0, D_L36_001DD360);
                }
            }
            break;
        case 1:
            if (pvars->fD4) {
                pvars->fD4 = 0;
                pvars->fE4 = 0;
                if (moby[0x43] != 3) {
                    func_003C3A10(moby, 3, 0, D_L36_001DD360);
                }
                func_L36_0034FA10(moby, 7);
                pvars->fD0 = D_L36_001DD3F8;
            }
            if (func_0038CAD0(&pvars->fD0)) {
                if (pvars->fE4 < D_L36_001DD3F4) {
                    func_L31_003494B0(D_L36_001DFC00 +
                                          ((*(P_0034E8C0 **)(pvars->f128 + 0x68))->f84[pvars->fE4 % 2]
                                           << 7) +
                                          0x30,
                                      -1);
                    if (++pvars->fE4 == D_L36_001DD3F4) {
                        if (moby[0x43] != 1) {
                            func_003C3A10(moby, 1, 0, D_L36_001DD360);
                        }
                        pvars->fD0 = D_L36_001DD3F0;
                    } else {
                        pvars->fD0 = D_L36_001DD3F8;
                    }
                } else {
                    func_L36_0034F950((U_0034F950 *)moby);
                }
            }
            break;
        case 2:
            if (pvars->fD4) {
                pvars->fD4 = 0;
                pvars->fD0 = D_L36_001DD3EC;
                pvars->fE4 = 0;
                if (moby[0x43] != 3) {
                    func_003C3A10(moby, 3, 0, D_L36_001DD360);
                }
                func_L36_0034FA10(moby, 7);
            }
            if (func_0038CAD0(&pvars->fD0) && pvars->fE4 < D_L36_001DD3E8) {
                if (pvars->f134[pvars->fE4] == 0) {
                    S_0034E8C0 tbl = D_L36_001DD440;

                    pvars->f134[pvars->fE4] =
                        func_L36_00355330(pvars->f128, tbl.v[pvars->fE4]);
                }
                if (++pvars->fE4 == D_L36_001DD3E8) {
                    if (moby[0x43] != 1) {
                        func_003C3A10(moby, 1, 0, D_L36_001DD360);
                    }
                    pvars->fD0 = D_L36_001DD3E4;
                } else {
                    pvars->fD0 = D_L36_001DD3EC;
                }
            }
            if (pvars->fD0 == 0 && pvars->f134[0] == 0 && pvars->f134[1] == 0 &&
                pvars->f134[2] == 0 && pvars->f134[3] == 0) {
                func_L36_0034F950((U_0034F950 *)moby);
            }
            break;
        case 4:
            if (pvars->fD4) {
                pvars->fD4 = 0;
                func_003A52A0(4, 0, moby);
                if (moby[0x43] != 4) {
                    func_003C3A10(moby, 4, 0, D_L36_001DD360);
                }
                if (pvars->fDC == 3) {
                    (*(Q_0034E8C0 **)(pvars->f130 + 0x68))->f78 = 0;
                }
                func_L36_0034FA10(moby, 7);
            }
            if (moby[0x60] & 2) {
                if (pvars->fDC == 0 || pvars->fDC == 2) {
                    pvars->fD8 = pvars->fDC;
                    func_L36_0034F950((U_0034F950 *)moby);
                } else {
                    if (moby[0x43] != 3) {
                        func_003C3A10(moby, 3, 0, D_L36_001DD360);
                    }
                    pvars->fD8 = pvars->fDC;
                    pvars->fDC = 4;
                }
            }
            break;
        }
        if (func_003C4088(pvars->f114, pvars->f118, 1.0f - D_L36_001DD37C) < pvars->fB0.x) {
            pvars->fB0.x = func_003C4088(pvars->f114, pvars->f118, 1.0f - D_L36_001DD37C);
        } else if (pvars->fB0.x < func_003C4088(pvars->f114, pvars->f118, D_L36_001DD37C)) {
            pvars->fB0.x = func_003C4088(pvars->f114, pvars->f118, D_L36_001DD37C);
        }
        if (func_003C4088(pvars->f11C, pvars->f120, 1.0f - D_L36_001DD380) < pvars->fB0.z) {
            pvars->fB0.z = func_003C4088(pvars->f11C, pvars->f120, 1.0f - D_L36_001DD380);
        } else if (pvars->fB0.z < func_003C4088(pvars->f11C, pvars->f120, D_L36_001DD380)) {
            pvars->fB0.z = func_003C4088(pvars->f11C, pvars->f120, D_L36_001DD380);
        }
        func_L36_0034FB20(moby);
        break;
    /* The body moby is fighting; mirrors its health into the on-screen bar. */
    case 3:
        if (func_L01_004561B8(moby)) {
            P_0034E8C0 *m = *(P_0034E8C0 **)(pvars->f128 + 0x68);

            m->f00 = m->f04;
            func_L01_00456230(pvars->f128, 1);
        } else if ((pvars->f128)[0x20] == 0x42) {
            pvars->fEC = pvars->fEC + 1;
            func_003C2F58(pvars->f128, 0, pvars->f130 + 0x10);
            *(f32 *)(pvars->f130 + 0x14) = D_001A4C64[0];
            func_003C2F58(pvars->f128, 4, moby + 0x10);
            if (pvars->fEC >= D_L36_001DD3D8) {
                func_L01_004450F0(moby, 2, -1);
            } else {
                func_L01_004450F0(moby, 4, -1);
            }
        }
        if ((pvars->f128)[0x20] != 0x42) {
            if (pvars->fEC == 0) {
                D_L36_001E1870 = (*(P_0034E8C0 **)(pvars->f128 + 0x68))->f00 < 0.0f ? 0.0f : (*(P_0034E8C0 **)(pvars->f128 + 0x68))->f00;
            } else {
                D_L36_001E1878 = (*(P_0034E8C0 **)(pvars->f128 + 0x68))->f00 < 0.0f ? 0.0f : (*(P_0034E8C0 **)(pvars->f128 + 0x68))->f00;
            }
        } else if (pvars->fEC == 1) {
            D_L36_001E1870 = 0.0f;
        } else {
            D_L36_001E1878 = 0.0f;
        }
        if ((pvars->f128)[0x20] == 5) {
            Q_0034E8C0 *q = *(Q_0034E8C0 **)(pvars->f130 + 0x68);

            (pvars->f130)[0x20] = 5;
            q->f7C = 1;
            q->f60 = *(vu0_v4 *)(pvars->f128 + 0x10);
        }
        if ((pvars->f128)[0x20] == 6) {
            *(u16 *)(pvars->f130 + 0x34) |= 0x41;
            *(u16 *)(pvars->f130 + 0x34) &= ~0x1000;
            *(s32 *)(pvars->f130 + 0x98) = 0;
            func_L01_004AA7E8(pvars->f130, 1);
        }
        break;
    case 4:
        if (func_L01_004561B8(moby)) {
            *(u16 *)(pvars->f130 + 0x34) &= ~0x41;
            *(u16 *)(pvars->f130 + 0x34) |= *(u16 *)(*(u8 **)(pvars->f130 + 0x24) + 0x44) & 0x1000;
            *(s32 *)(pvars->f130 + 0x98) = *(s32 *)(*(u8 **)(pvars->f130 + 0x24) + 0x10);
            func_L01_00456230(pvars->f130, 1);
            (*(Q_0034E8C0 **)(pvars->f130 + 0x68))->f78 = D_L36_001DD3FC;
        } else if ((pvars->f130)[0x20] == 0x42) {
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    case 5:
        if (func_L01_004561B8(moby)) {
            moby[0x31] = 0;
            *(u16 *)(moby + 0x34) |= 1;
        }
        if (func_00382380(&D_001A4C60, pvars->fF0, 0)) {
            func_L01_004450F0(moby, 6, -1);
        }
        break;
    case 6:
        if (func_L01_004561B8(moby)) {
            (*(R_0034E8C0 **)(pvars->f100 + 0x68))->f40[pvars->f108].f0C = 1.0f;
            (*(R_0034E8C0 **)(pvars->f100 + 0x68))->f40[pvars->f104].f0C = 0.0f;
            D_L36_001DEEAC = 0;
            func_L01_00456230(D_L36_001DFB1C + pvars->fF8 * 0x100, 1);
            pvars->fD0 = D_L36_001DD408;
        }
        if (func_0038CAD0(&pvars->fD0)) {
            moby[0x23] = 0x80;
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    }
    func_L36_0034FE78(moby);
}
/* localdecomp:end func_L36_0034E8C0 */

/* localdecomp:start func_L36_0034F950 */
/* Ps2EeAs only uses $gp for this if it knows the size before the use. */
__asm__(".extern D_L36_001DD3A8, 8");
extern f32 func_003824E0(f32, f32);
extern f32 D_L36_001DD3A8[2];

/* Picks the boss's next attack at random by the weights in D_L36_001DD3A8, never repeating the
   previous one, and marks it as new. */
void func_L36_0034F950(U_0034F950 *moby) {
    T_0034F950 *pvars;
    s32 i;
    s32 last_attack;
    f32 roll;
    f32 total_weight;

    i = 0;
    pvars = moby->f_68;
    pvars->f_D4 = 1;
    last_attack = pvars->f_D8;
    pvars->f_DC = last_attack;
    total_weight = 1.0f;
    if (last_attack != 4) {
        total_weight = total_weight - D_L36_001DD3A8[last_attack];
    }
    roll = func_003824E0(0.0f, total_weight);
    if (0.0f <= roll) {
        do {
            if (i != pvars->f_DC) {
                roll = roll - D_L36_001DD3A8[i];
            }
            i++;
        } while (0.0f <= roll);
    }
    pvars->f_D8 = i - 1;
}
/* localdecomp:end func_L36_0034F950 */

/* localdecomp:start func_L36_0034FA10 */
__asm__(".extern D_L36_001DD388, 8");
__asm__(".extern D_L36_001DD398, 8");
extern f32 func_003824E0(f32, f32);
extern f32 func_003C4088(f32, f32, f32);
extern f32 D_L36_001DD388[2];
extern f32 D_L36_001DD398[2];
extern f32 D_001A4C64[];
/* Picks one of three hover spots in the arena at random and makes it the boss's target. The mask
   says whether spot 1 (bit 1) and spot 2 (bit 2) are allowed; spot 0 always is. */
void func_L36_0034FA10(u8 *moby, s32 allowed_mask) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 spot = 0;
    f32 best_roll;
    f32 roll;
    best_roll = func_003824E0(0.0f, 1.0f);
    roll = func_003824E0(0.0f, 1.0f);
    if (best_roll < roll) {
        if (allowed_mask & 2) {
            best_roll = roll;
            spot = 1;
        }
    }
    roll = func_003824E0(0.0f, 1.0f);
    if (best_roll < roll) {
        if (allowed_mask & 4) {
            best_roll = roll;
            spot = 2;
        }
    }
    *(f32 *)(pvars + 0xB0) = func_003C4088(*(f32 *)(pvars + 0x114), *(f32 *)(pvars + 0x118), D_L36_001DD388[spot]);
    *(f32 *)(pvars + 0xB4) = D_001A4C64[0];
    *(f32 *)(pvars + 0xB8) = func_003C4088(*(f32 *)(pvars + 0x11C), *(f32 *)(pvars + 0x120), D_L36_001DD398[spot]);
}
/* localdecomp:end func_L36_0034FA10 */

/* localdecomp:start func_L36_0034FB20 */
__asm__(".extern D_L36_001DD35C, 4");
__asm__(".extern D_L36_001DD350, 4");
__asm__(".extern D_L36_001DD354, 4");
__asm__(".extern D_L36_001DD378, 4");
__asm__(".extern D_L36_001DD420, 4");
__asm__(".extern D_L36_001DD374, 4");
__asm__(".extern D_L36_001DD3D0, 4");
__asm__(".extern D_L36_001DD3DC, 4");
__asm__(".extern D_L36_001DD3B8, 4");
__asm__(".extern D_L36_001DD41C, 4");
extern s32 D_L36_001DF6C0;
extern s32 D_L36_001DD35C;
extern f32 D_L36_001DD350;
extern f32 D_L36_001DD354;
extern s32 D_L36_001DD378;
extern f32 D_L36_001DD420;
extern f32 D_L36_001DD374;
extern f32 D_L36_001DD3D0;
extern f32 D_L36_001DD3DC;
extern f32 D_L36_001DD3B8;
extern f32 D_L36_001DD41C;
extern f32 func_0038DB48(f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_003C4088(f32, f32, f32);
extern f32 func_0038CE68(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CEA8(void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L31_003478E8(void *, void *, void *, f32, f32, f32, f32, f32, f32, f32, s32);

/* Steers the hovering boss toward its target, which bobs up and down: turns its velocity within
   a limit and a wavering top speed, braking as it gets close, then moves it. */
void func_L36_0034FB20(u8 *moby) {
    u8 *pvars;
    f32 speed;
    f32 forward_step;
    f32 r;
    f32 m;
    f32 q;
    f32 turn_step;
    f32 h;
    f32 spd;
    vu0_v4 along;
    vu0_v4 across;
    vu0_v4 b;
    vu0_v4 a;
    vu0_v4 to_target;
    vu0_v4 target;

    pvars = *(u8 **)(moby + 0x68);
    speed = (f32)(D_L36_001DF6C0 % D_L36_001DD35C) / (f32)D_L36_001DD35C;
    speed = func_003C4088(D_L36_001DD354, D_L36_001DD350, func_0038D098(func_0038DB48(speed * 6.2831855f)) * 0.5f + 0.5f);
    spd = D_L36_001DD420;
    target = *(vu0_v4 *)(pvars + 0xB0);
    target.z = target.z + D_L36_001DD374 * func_0038D0B0(func_0038DB48((f32)(D_L36_001DF6C0 % D_L36_001DD378) * 6.2831855f / (f32)D_L36_001DD378));
    vec_sub_ba(&to_target, &target, moby + 0x10);
    func_0038CE20(&along, &to_target, func_0038CE68(&to_target, pvars + 0xC0) / func_0038CE68(&to_target, &to_target));
    vec_sub_ab(&across, pvars + 0xC0, &along);
    if (0.0f < func_0038CEA8(&along)) {
        r = func_0038CEA8(&to_target) / func_0038CEA8(&along);
    } else {
        r = 10000.0f;
    }
    turn_step = (D_L36_001DD3D0 * speed < func_0038CEA8(&across) * 2.0f / r) ? D_L36_001DD3D0 * speed : func_0038CEA8(&across) * 2.0f / r;
    forward_step = sqrt_asm(speed * speed - turn_step * turn_step);
    h = func_0038CEA8(&along);
    q = func_0038CEA8(&along) / forward_step;
    h = h * 0.5f;
    m = q * h + h;
    func_0038CF68(&a, &across, turn_step);
    func_0038CE20(&a, &a, -1.0f);
    func_0038CF68(&b, &to_target, forward_step);
    if (func_0038CEA8(&to_target) < m && 0.0f < func_0038CE68(&along, &to_target)) {
        func_0038CE20(&b, &b, -1.0f);
    }
    vec_add_ba(pvars + 0xC0, pvars + 0xC0, &a);
    vec_add_ab(pvars + 0xC0, pvars + 0xC0, &b);
    func_L31_003478E8(moby, moby + 0x10, pvars + 0xC0, D_L36_001DD3B8, D_L36_001DD3DC * *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24), spd, spd, spd, D_L36_001DD41C, 0.0f, 0);
}
/* localdecomp:end func_L36_0034FB20 */

/* localdecomp:start func_L36_0034FE78 */
__asm__(".extern D_L36_001DD3CC, 4");
__asm__(".extern D_L36_001DD368, 4");
__asm__(".extern D_L36_001DD420, 4");
__asm__(".extern D_L36_001DD418, 4");
__asm__(".extern D_L36_001DD40C, 4");
__asm__(".extern D_L36_001DD410, 4");
__asm__(".extern D_L36_001DD414, 4");
__asm__(".extern D_L36_001DD3D4, 4");
__asm__(".extern D_L36_001DD3DC, 4");
extern s32 D_L36_001DD3CC;
extern f32 D_L36_001DD368;
extern f32 D_L36_001DD420;
extern f32 D_L36_001DD418;
extern f32 D_L36_001DD40C;
extern f32 D_L36_001DD410;
extern f32 D_L36_001DD414;
extern f32 D_L36_001DD3D4;
extern f32 D_L36_001DD3DC;
extern f32 D_L36_001E1880;
extern u8 D_001A4BE0[];
extern vu0_v4 D_001A4C60;
extern s32 func_0038CAD0(void *);
extern void func_L01_0044ABD0(void *, void *);
extern u8 *func_L01_00447490(void *, s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_003C4A40(void *, void *);
extern void func_L01_004450F0(void *, s32, s32);
extern f32 func_003C4088(f32, f32, f32);
extern void func_L30_0034CB68(u8 *, void *, s32, s32, s32, s32, f32, f32);
/* Handles hits on the boss (health, knockback, recoil), tilts it toward where it is heading or
   toward the hero, hurts the hero on contact while it hovers and updates its health bar value. */
void func_L36_0034FE78(u8 *moby) {
    u8 *pvars;
    u8 *hit;
    u8 *hero;
    vu0_v4 push_dir;
    vu0_v4 w;
    f32 pitch;
    f32 yaw;
    f32 x;
    f32 damage;
    s16 attacker_class;

    pvars = *(u8 **)(moby + 0x68);
    func_0038CAD0(pvars + 0xE8);
    func_L01_0044ABD0(moby, pvars + 0x70);
    hit = func_L01_00447490(moby, 0x10000, 0);
    if (hit != 0) {
        moby[0xA8] = 0xFF;
        damage = *(f32 *)(hit + 0x2C);
        if (0.0f < damage) {
            attacker_class = *(s16 *)(*(u8 **)(hit + 0x20) + 0xAA);
            if (attacker_class != 0x167E && attacker_class != 0x1903 && attacker_class != 0x1644 && moby[0x20] == 2 && *(s32 *)(pvars + 0xE8) <= 0) {
                f32 push = D_L36_001DD368;
                *(s32 *)(pvars + 0xE8) = D_L36_001DD3CC;
                *(f32 *)(pvars + 0x30) = *(f32 *)(pvars + 0x30) - damage;
                push_dir = *(vu0_v4 *)(hit + 0x10);
                func_0038CF68(&push_dir, &push_dir, push);
                vec_add_ab(pvars + 0xC0, pvars + 0xC0, &push_dir);
                if (*(s32 *)(pvars + 0xD8) != 4) {
                    *(s32 *)(pvars + 0xDC) = *(s32 *)(pvars + 0xD8);
                    *(s32 *)(pvars + 0xD4) = 1;
                    *(s32 *)(pvars + 0xD8) = 4;
                }
                pvars[0x77] = 0xFF;
                func_003C4A40(moby, pvars + 0x70);
                if (*(f32 *)(pvars + 0x30) <= 0.0f) {
                    func_L01_004450F0(moby, 0x42, -1);
                }
            }
        }
    }
    hero = D_001A4BE0;
    *(f32 *)(moby + 0x14) = *(f32 *)(hero + 0x84);
    if (moby[0x43] == 1) {
        x = *(f32 *)(pvars + 0xC8) * 0.5f / D_L36_001DD420 + 0.5f;
        if (1.0f < x) {
            x = 1.0f;
        } else if (x < 0.0f) {
            x = 0.0f;
        }
        pitch = func_003C4088(D_L36_001DD418, D_L36_001DD40C, x);
        x = *(f32 *)(pvars + 0xC0) * 0.5f / D_L36_001DD420 + 0.5f;
        if (1.0f < x) {
            x = 1.0f;
        } else if (x < 0.0f) {
            x = 0.0f;
        }
        yaw = func_003C4088(D_L36_001DD410, D_L36_001DD414, x);
    } else {
        vec_sub_ab(&w, hero + 0x80, moby + 0x10);
        func_0038CF68(&w, &w, 1.0f);
        pitch = func_003C4088(D_L36_001DD418, D_L36_001DD40C, w.z * 0.5f + 0.5f);
        yaw = func_003C4088(D_L36_001DD410, D_L36_001DD414, w.x * 0.5f + 0.5f);
    }
    if (((D_L36_001DD418 < *(f32 *)(moby + 0xF4) + D_L36_001DD3D4) ? D_L36_001DD418 : *(f32 *)(moby + 0xF4) + D_L36_001DD3D4) < pitch) {
        pitch = (D_L36_001DD418 < *(f32 *)(moby + 0xF4) + D_L36_001DD3D4) ? D_L36_001DD418 : *(f32 *)(moby + 0xF4) + D_L36_001DD3D4;
    } else if (pitch < ((*(f32 *)(moby + 0xF4) - D_L36_001DD3D4 < D_L36_001DD40C) ? D_L36_001DD40C : *(f32 *)(moby + 0xF4) - D_L36_001DD3D4)) {
        pitch = (*(f32 *)(moby + 0xF4) - D_L36_001DD3D4 < D_L36_001DD40C) ? D_L36_001DD40C : *(f32 *)(moby + 0xF4) - D_L36_001DD3D4;
    }
    if (((D_L36_001DD414 < *(f32 *)(moby + 0xF8) + D_L36_001DD3D4) ? D_L36_001DD414 : *(f32 *)(moby + 0xF8) + D_L36_001DD3D4) < yaw) {
        yaw = (D_L36_001DD414 < *(f32 *)(moby + 0xF8) + D_L36_001DD3D4) ? D_L36_001DD414 : *(f32 *)(moby + 0xF8) + D_L36_001DD3D4;
    } else if (yaw < ((*(f32 *)(moby + 0xF8) - D_L36_001DD3D4 < D_L36_001DD410) ? D_L36_001DD410 : *(f32 *)(moby + 0xF8) - D_L36_001DD3D4)) {
        yaw = (*(f32 *)(moby + 0xF8) - D_L36_001DD3D4 < D_L36_001DD410) ? D_L36_001DD410 : *(f32 *)(moby + 0xF8) - D_L36_001DD3D4;
    }
    *(f32 *)(moby + 0xF4) = pitch;
    *(f32 *)(moby + 0xF8) = yaw;
    if (moby[0x20] == 2 && *(s32 *)(pvars + 0xD8) != 4) {
        vec_sub_ba(&push_dir, &D_001A4C60, moby + 0x10);
        func_0038CF68(&push_dir, &push_dir, 1.0f);
        func_L30_0034CB68(moby, &push_dir, 1, -1, 0, 0, (f32)pvars[0x44],
                          D_L36_001DD3DC * *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24));
    }
    D_L36_001E1880 = *(f32 *)(pvars + 0x30);
}
/* localdecomp:end func_L36_0034FE78 */

/* localdecomp:start func_L36_00350330 */
typedef int Q_00350330 __attribute__((mode(TI)));
extern u8 *D_L36_001DFC00;
extern u8 *D_L36_001DFB1C;
extern u8 *D_L36_001DFB28;
__asm__(".extern D_L36_001DFC00, 16");
__asm__(".extern D_L36_001DFB1C, 16");
__asm__(".extern D_L36_001DFB28, 16");
extern f32 func_0038CE68(void *, void *);

typedef struct {
    char pad0[0xA0];
    Q_00350330 vA0;
    Q_00350330 vB0;
    Q_00350330 vC0;
    s32 fD0;
    s32 fD4;
    s32 fD8;
    s32 fDC;
    char padE0[8];
    s32 fE8;
    s32 fEC;
    s32 fF0;
    u8 *fF4;
    s32 fF8;
    u8 *fFC;
    u8 *f100;
    char pad104[8];
    s32 f10C;
    u8 *f110;
    f32 f114;
    f32 f118;
    f32 f11C;
    f32 f120;
    s32 f124;
    u8 *f128;
    s32 f12C;
    u8 *f130;
} S_00350330;

/* Initializes the boss: saves its position, finds its linked cuboids and mobys, and derives the
   arena's x and z limits from the arena cuboid. */
void func_L36_00350330(u8 *moby) {
    S_00350330 *pvars;
    u8 *p;
    u8 *partner_pvars;
    f32 axis[4] __attribute__((aligned(16)));
    Q_00350330 start_pos;

    moby[0x30] = 0xFF;
    pvars = *(S_00350330 **)(moby + 0x68);
    start_pos = *(Q_00350330 *)(moby + 0x10);
    qzero((u8 *)pvars + 0xC0);
    *(Q_00350330 *)((u8 *)pvars + 0xA0) = start_pos;
    *(Q_00350330 *)((u8 *)pvars + 0xB0) = start_pos;
    pvars->fD0 = 0;
    pvars->fD4 = 0;
    pvars->fD8 = -1;
    pvars->fDC = -1;
    pvars->fE8 = 0;
    pvars->fEC = 0;
    pvars->fF4 = D_L36_001DFC00 + pvars->fF0 * 0x80;
    pvars->fFC = D_L36_001DFB1C + pvars->fF8 * 0x100;
    for (p = D_L36_001DFB28; p != 0; p = *(u8 **)(p + 0x28)) {
        if (*(s16 *)(p + 0xAA) == 0x1B55) {
            pvars->f100 = p;
        }
    }
    pvars->f110 = D_L36_001DFC00 + pvars->f10C * 0x80;
    qzero(axis);
    axis[0] = 1.0f;
    pvars->f114 = *(f32 *)(pvars->f110 + 0x30) - func_0038CE68(pvars->f110, axis);
    pvars->f118 = *(f32 *)(pvars->f110 + 0x30) + func_0038CE68(pvars->f110, axis);
    qzero(axis);
    axis[2] = 1.0f;
    pvars->f11C = *(f32 *)(pvars->f110 + 0x38) - func_0038CE68(pvars->f110 + 0x20, axis);
    pvars->f120 = *(f32 *)(pvars->f110 + 0x38) + func_0038CE68(pvars->f110 + 0x20, axis);
    pvars->f128 = D_L36_001DFB1C + pvars->f124 * 0x100;
    pvars->f130 = D_L36_001DFB1C + pvars->f12C * 0x100;
    partner_pvars = *(u8 **)(pvars->f130 + 0x68);
    *(f32 *)(partner_pvars + 0x88) = pvars->f120;
    *(f32 *)(partner_pvars + 0x80) = pvars->f114 + 5.0f;
    *(f32 *)(partner_pvars + 0x84) = pvars->f118 - 5.0f;
}
/* localdecomp:end func_L36_00350330 */
