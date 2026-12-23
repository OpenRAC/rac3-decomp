#include "common.h"

/* localdecomp:start func_L02_003484D8 */
/* func_L02_003484D8: Florana enemy update (an AI state machine on the moby state byte +0x20 with a
   phase switch on +0x95 first), 15,032 bytes, one place (level 02). No rac1/rac2/rac4 twin; written
   from retail. Needs -mvu0-use-vf0-vf2 on this file's line (vec_add/vec_sub/qzero/fabs_asm/abs_asm
   from include/vu0.h). State 40's ground test is the game's integer abs (abs_asm: retail's
   blezl/neg pair) applied to the comparison, (pos.z - ground < 0.1f), as the original wrote it.
   What it took: no pointer locals for field addresses except state 37's func_003C41A0 call, whose
   first and third arguments are block locals (its a1 is set before the f12 move); case-local
   temporaries; argument order decides precomputation; callees that return a value
   (func_L01_0045BD10 returns s32) free v0 differently; in states 25 and 30 the ~1 mask comes
   before the f080 store. */
#include "vu0.h"

typedef struct Vec_3484D8 {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec_3484D8;

typedef union PathEnt_3484D8 {
    s32 n;
    Vec_3484D8 v;
} PathEnt_3484D8;

typedef struct Moby_3484D8 Moby_3484D8;
typedef struct Pv_3484D8 Pv_3484D8;

typedef struct Cls_3484D8 {
    u8 pad0[0x10];
    s32 i010;
    u8 pad14[0x44 - 0x14];
    u16 H044;
} Cls_3484D8;

struct Moby_3484D8 {
    /* 0x000 */ u8 pad0[0x10];
    /* 0x010 */ Vec_3484D8 pos;
    /* 0x020 */ u8 state;
    /* 0x021 */ u8 pad21[3];
    /* 0x024 */ Cls_3484D8 *p024;
    /* 0x028 */ u8 pad28[0x34 - 0x28];
    /* 0x034 */ union { u16 H; u8 b; } u34;
    /* 0x036 */ u8 pad36[0x42 - 0x36];
    /* 0x042 */ u8 b042;
    /* 0x043 */ u8 b043;
    /* 0x044 */ u8 pad44[0x60 - 0x44];
    /* 0x060 */ u8 b060;
    /* 0x061 */ u8 pad61[0x68 - 0x61];
    /* 0x068 */ Pv_3484D8 *pvars;
    /* 0x06C */ u8 pad6C[0x94 - 0x6C];
    /* 0x094 */ u8 previous_state;
    /* 0x095 */ u8 substate;
    /* 0x096 */ u8 pad96[2];
    /* 0x098 */ s32 i098;
    /* 0x09C */ u8 pad9C[0xA8 - 0x9C];
    /* 0x0A8 */ u8 bA8;
    /* 0x0A9 */ u8 padA9;
    /* 0x0AA */ u16 class_id;
    /* 0x0AC */ u8 padAC[0xBC - 0xAC];
    /* 0x0BC */ u8 bBC;
    /* 0x0BD */ u8 padBD[3];
    /* 0x0C0 */ Vec_3484D8 vC0;
    /* 0x0D0 */ Vec_3484D8 vD0;
    /* 0x0E0 */ Vec_3484D8 vE0;
    /* 0x0F0 */ s32 iF0;
    /* 0x0F4 */ s32 iF4;
    /* 0x0F8 */ f32 yaw;
    /* 0x0FC */ u8 padFC[4];
};

typedef struct Child_3484D8 {
    Vec_3484D8 v00;
    u8 pad10[4];
    f32 f14;
    u8 pad18[8];
    Moby_3484D8 *m20;
    u8 pad24[0x30 - 0x24];
    Vec_3484D8 v30;
} Child_3484D8;

typedef struct Rec80_3484D8 {
    u8 pad0[0x30];
    Vec_3484D8 v30;
    u8 pad40[0x40];
} Rec80_3484D8;

struct Pv_3484D8 {
    /* 0x000 */ u8 pad0[0x40];
    /* 0x040 */ f32 f040;
    /* 0x044 */ u8 b044;
    /* 0x045 */ u8 pad45[0x5F - 0x45];
    /* 0x05F */ u8 b05F;
    /* 0x060 */ u8 pad60[0x78 - 0x60];
    /* 0x078 */ f32 f078;
    /* 0x07C */ f32 f07C;
    /* 0x080 */ f32 f080;
    /* 0x084 */ u8 pad84[0x98 - 0x84];
    /* 0x098 */ f32 f098;
    /* 0x09C */ u8 pad9C[0xA4 - 0x9C];
    /* 0x0A4 */ f32 f0A4;
    /* 0x0A8 */ s32 i0A8;
    /* 0x0AC */ u8 padAC[0x120 - 0xAC];
    /* 0x120 */ f32 f120;
    /* 0x124 */ u8 pad124[0x160 - 0x124];
    /* 0x160 */ u8 x160[0x17B - 0x160];
    /* 0x17B */ u8 b17B;
    /* 0x17C */ u8 pad17C[0x220 - 0x17C];
    /* 0x220 */ Vec_3484D8 target_position;
    /* 0x230 */ Moby_3484D8 *target;
    /* 0x234 */ s16 h234;
    /* 0x236 */ u8 pad236[0x2D0 - 0x236];
    /* 0x2D0 */ s32 i2D0;
    /* 0x2D4 */ u8 pad2D4[2];
    /* 0x2D6 */ s16 h2D6;
    /* 0x2D8 */ s32 i2D8;
    /* 0x2DC */ s32 i2DC;
    /* 0x2E0 */ Moby_3484D8 *held_moby;
    /* 0x2E4 */ u8 pad2E4[0x958 - 0x2E4];
    /* 0x958 */ f32 f958;
    /* 0x95C */ u8 pad95C[0x9D8 - 0x95C];
    /* 0x9D8 */ f32 f9D8;
    /* 0x9DC */ u8 pad9DC[0x9F0 - 0x9DC];
    /* 0x9F0 */ Vec_3484D8 v9F0;
    /* 0xA00 */ Vec_3484D8 home;
    /* 0xA10 */ Vec_3484D8 vA10;
    /* 0xA20 */ s32 iA20;
    /* 0xA24 */ u8 xA24[8];
    /* 0xA2C */ s32 iA2C;
    /* 0xA30 */ s32 iA30;
    /* 0xA34 */ u8 padA34[4];
    /* 0xA38 */ s32 iA38;
    /* 0xA3C */ f32 fA3C;
    /* 0xA40 */ u8 padA40[4];
    /* 0xA44 */ s32 iA44;
    /* 0xA48 */ s32 iA48;
    /* 0xA4C */ s32 iA4C;
    /* 0xA50 */ s32 iA50;
    /* 0xA54 */ s32 path_index;
    /* 0xA58 */ s32 iA58;
    /* 0xA5C */ s32 iA5C;
    /* 0xA60 */ s32 iA60;
    /* 0xA64 */ s32 iA64;
    /* 0xA68 */ s32 iA68;
    /* 0xA6C */ u8 padA6C[4];
    /* 0xA70 */ s32 iA70;
    /* 0xA74 */ s32 iA74;
    /* 0xA78 */ s32 iA78;
    /* 0xA7C */ u8 padA7C[4];
    /* 0xA80 */ Vec_3484D8 vA80;
    /* 0xA90 */ Vec_3484D8 vA90;
    /* 0xAA0 */ Vec_3484D8 vAA0;
    /* 0xAB0 */ u8 padAB0[0x10];
    /* 0xAC0 */ s32 iAC0;
    /* 0xAC4 */ u8 padAC4[0xAD0 - 0xAC4];
    /* 0xAD0 */ Moby_3484D8 *mAD0;
    /* 0xAD4 */ u8 padAD4[0xAF0 - 0xAD4];
    /* 0xAF0 */ Vec_3484D8 vAF0;
    /* 0xB00 */ s32 iB00;
    /* 0xB04 */ s32 iB04;
    /* 0xB08 */ s32 iB08;
    /* 0xB0C */ s32 iB0C;
    /* 0xB10 */ u8 padB10[4];
    /* 0xB14 */ u8 *pB14;
    /* 0xB18 */ s32 iB18;
    /* 0xB1C */ s32 iB1C;
    /* 0xB20 */ u8 padB20[4];
    /* 0xB24 */ s32 iB24;
};

typedef struct Hit_3484D8 {
    u8 pad0[0x18];
    s8 c18;
    s8 c19;
    u16 H1A;
    u8 pad1C[0x30 - 0x1C];
} Hit_3484D8;

extern s32 D_001D6694_sda;
__asm__(".extern D_001D6694_sda, 4");
extern s32 D_001A71A4[];
extern u8 D_1A4C60[];
extern Moby_3484D8 *D_L02_001DE99C;
extern Rec80_3484D8 *D_L02_001DEA80;
extern PathEnt_3484D8 *D_L02_0021C700[];
extern f32 D_L02_001DCF70;
__asm__(".extern D_L02_001DCF70, 4");
extern f32 D_L02_001DCF74;
__asm__(".extern D_L02_001DCF74, 4");

extern int abs(int);
extern f32 *func_00382348(void *);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern f32 func_00382538(void);
extern s32 func_0038CAD0(void *);
extern s32 func_0038CB00(void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CF38(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_003C2880(void *);
extern void func_003C2EC0(void *, s32, void *);
extern void func_003C2F58(void *, s32, void *);
extern void func_003C3A10(void *, s32, s32, s32);
extern f32 func_003C3D30(void *, s32, void *, f32);
extern void func_003C4138(f32 *, f32, f32);
extern void func_003C41A0(f32 *, f32, void *, f32, f32, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_003D4D00(void *, s32, void *, void *, f32);
extern s32 func_003D5630(void);
extern void func_L01_003016B0(void *, s32, f32, f32);
extern void func_L01_00315900(void *, s32, s32);
extern void func_L01_00404808(void *, void *);
extern f32 func_L01_004395E0(void *);
extern f32 func_L01_00443A18(f32, f32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_00445AD0(s32, s32, s32);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern void func_L01_00446780(void *, void *, s32, f32, f32, f32, s32, s32, s32);
extern f32 func_L01_00448890(void *, f32, void *, s32, f32, f32, f32);
extern s32 func_L01_0044E1B8(void *, f32);
extern void func_L01_0044FD88(void *, void *, s32, s32);
extern f32 func_L01_004513A8(void *, s32, s32);
extern s32 func_L01_00454370(void *, void *);
extern s32 func_L01_004561B8(void *);
extern s32 func_L01_004561E0(void *);
extern s32 func_L01_00456500(void *, s32);
extern void func_L01_00457F20(void *, void *, s32, s32, f32);
extern void func_L01_00459188(void *, void *, void *);
extern void func_L01_004591B8(void *, void *, void *);
extern void func_L01_0045A748(void *, void *);
extern void func_L01_0045A898(void *, void *, f32);
extern s32 func_L01_0045AA10(void *, f32);
extern void func_L01_0045AA30(void *, void *);
extern s32 func_L01_0045BD10(void *, f32);
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern s32 func_L01_0045BDE8(void *, s32);
extern s32 func_L01_0045BE38(void *, void *);
extern void func_L01_0045C150(void *, void *, s32, s32);
extern s32 func_L01_0045D218(void *, void *);
extern void func_L01_00468A68(void *, void *, s32, s32);
extern void func_L01_0046A938(void *, void *, s32, f32, f32);
extern void func_L01_004AA7E8(void *, s32);
extern s32 func_L02_0034BF90(void *);
extern void func_L02_0034C7B8(void *);
extern void func_L02_0034C858(void *);
extern s32 func_L02_0034C9F0(void *);
extern void func_L02_00352208(void);
extern void func_L02_00352320(void *);
extern void func_L02_003523D0(void *);
extern s32 func_L02_00431568(void *, void *, s32, f32, f32, f32, f32);

void func_L02_003484D8(Moby_3484D8 *moby) {
    Vec_3484D8 a;
    Vec_3484D8 b;
    Vec_3484D8 c;
    Vec_3484D8 d;
    Hit_3484D8 hit;
    Pv_3484D8 *pvars;
    f32 angle;
    f32 distance;
    s32 i;
    s32 j;
    s32 n;

    pvars = moby->pvars;
    if (func_L02_0034BF90(moby)) {
        func_003C2880(moby);
        return;
    }
    if (D_001D6694_sda == 2) {
        if ((moby->u34.b ^ 1) & 1) {
            moby->i098 = 0;
            moby->u34.H = (moby->u34.H | 0x41) & 0xEFFF;
            func_L01_004AA7E8(moby, 1);
            pvars->iB1C = 1;
        }
        return;
    }
    if (pvars->iB1C) {
        moby->u34.H &= 0xFFBE;
        moby->u34.H |= moby->p024->H044 & 0x1000;
        moby->i098 = moby->p024->i010;
        pvars->iB1C = 0;
    }
    if (D_001A71A4[0] == 0x74) {
        return;
    }

    /* First the substate (+0x95) decides whether to leave the current behavior; the second
       switch, on the state (+0x20), then runs that behavior. */
    switch (moby->substate) {
    case 0: {
        Moby_3484D8 *m;
        f32 *health;
        s32 wake;
        if (func_L01_004561E0(moby) && pvars->h2D6 == 0) {
            pvars->h2D6 = (func_00382498(0, 30) * 5 + 2) / 6;
        }
        wake = 0;
        if (pvars->iA50 == -1 || (m = &D_L02_001DE99C[pvars->iA50], health = func_00382348(m), m == 0) ||
            m->state == 0xFE || m->state == 0xFD || (health != 0 && *health <= 0.0f) ||
            func_L01_00456500(D_1A4C60, pvars->iA48)) {
            wake = 1;
        }
        if (pvars->iA64 != 0xFF && func_L01_00445AD0(pvars->iA64, -1, 1)) {
            wake = 0;
        }
        if (wake && pvars->h234 == 1 && func_0038CB00(&pvars->h2D6)) {
            if (pvars->iA60) {
                moby->bA8 = 0xFF;
                func_L01_004450F0(moby, 0x18, 2);
                if (moby->b043 != 0xE) {
                    func_003C3A10(moby, 0xE, 0, 5);
                }
            } else {
                if (moby->b043 != 6) {
                    func_003C3A10(moby, 6, func_00382498(0, 5), (func_00382498(6, 10) * 5 + 2) / 6);
                }
                func_L01_004450F0(moby, 8, 2);
                if (pvars->i2DC != -1) {
                    func_L01_004450F0(moby, 0xA, -1);
                }
                if (pvars->iA30 != -1) {
                    func_L01_004450F0(moby, 0x23, -1);
                    if (moby->b043 != 7) {
                        func_003C3A10(moby, 7, 0, 8);
                    }
                    if (func_0038CF38(&moby->pos, &D_L02_0021C700[pvars->iA30][1]) > 0.5f) {
                        if (moby->b043 != 6) {
                            func_003C3A10(moby, 6, 0, 8);
                        }
                        func_L01_004450F0(moby, 0x27, -1);
                    }
                }
                if (pvars->iA44 != -1) {
                    func_L01_004450F0(moby, 0xB, -1);
                }
                if (pvars->iA58) {
                    pvars->iA58 = 0;
                    moby->u34.H &= 0xFFBE;
                    moby->u34.H |= moby->p024->H044 & 0x1000;
                    moby->i098 = moby->p024->i010;
                    if (moby->b043 != 0xC) {
                        func_003C3A10(moby, 0xC, 0, 8);
                    }
                    func_L01_004450F0(moby, 0x20, -1);
                    if (pvars->iA58 == 2) {
                        func_L01_004450F0(moby, 0x21, -1);
                    }
                }
            }
        } else if (pvars->i2D8 && func_0038CB00(&pvars->h2D6) && wake) {
            if (pvars->iA60) {
                moby->bA8 = 0xFF;
                func_L01_004450F0(moby, 0x18, 2);
                if (moby->b043 != 0xE) {
                    func_003C3A10(moby, 0xE, 0, 5);
                }
            } else {
                if (moby->b043 != 6) {
                    func_003C3A10(moby, 6, func_00382498(0, 5), (func_00382498(6, 10) * 5 + 2) / 6);
                }
                func_L01_004450F0(moby, 8, 2);
                if (pvars->i2DC != -1) {
                    func_L01_004450F0(moby, 0xA, -1);
                }
                if (pvars->iA30 != -1) {
                    func_L01_004450F0(moby, 0x23, -1);
                    if (moby->b043 != 7) {
                        func_003C3A10(moby, 7, 0, 8);
                    }
                    if (func_0038CF38(&moby->pos, &D_L02_0021C700[pvars->iA30][1]) > 0.5f) {
                        if (moby->b043 != 6) {
                            func_003C3A10(moby, 6, 0, 8);
                        }
                        func_L01_004450F0(moby, 0x27, -1);
                    }
                }
                if (pvars->iA44 != -1) {
                    func_L01_004450F0(moby, 0xB, -1);
                }
                if (pvars->iA58) {
                    pvars->iA58 = 0;
                    moby->u34.H &= 0xFFBE;
                    moby->u34.H |= moby->p024->H044 & 0x1000;
                    moby->i098 = moby->p024->i010;
                    if (moby->b043 != 0xC) {
                        func_003C3A10(moby, 0xC, 0, 8);
                    }
                    func_L01_004450F0(moby, 0x20, -1);
                    if (pvars->iA58 == 2) {
                        func_L01_004450F0(moby, 0x21, -1);
                    }
                }
            }
            pvars->i2D8 = 0;
            if (pvars->i2D0 < 0xFA) {
                pvars->i2D0 = (func_00382498(0x1E0, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    }
    case 1:
        if (pvars->h234 == 1) {
            if (moby->b043 != 6) {
                func_003C3A10(moby, 6, func_00382498(0, 5), (func_00382498(6, 10) * 5 + 2) / 6);
            }
            func_L01_004450F0(moby, 8, 2);
            if (pvars->iA44 != -1) {
                func_L01_004450F0(moby, 0xB, -1);
            }
            if (pvars->iA30 != -1) {
                func_L01_004450F0(moby, 0x23, -1);
                if (moby->b043 != 7) {
                    func_003C3A10(moby, 7, 0, 8);
                }
                if (func_0038CF38(&moby->pos, &D_L02_0021C700[pvars->iA30][1]) > 0.5f) {
                    if (moby->b043 != 6) {
                        func_003C3A10(moby, 6, 0, 8);
                    }
                    func_L01_004450F0(moby, 0x27, -1);
                }
            }
        }
        break;
    case 4:
        moby->pos.z -= 0.24000001f;
        break;
    case 2:
        if (pvars->h234 != 1 && !func_L01_004561E0(moby) && moby->state < 0x1F && func_00382468(20) == 0) {
            if (moby->b043 != 0) {
                func_003C3A10(moby, 0, 0, 8);
            }
            func_L01_004450F0(moby, 7, 1);
            if (pvars->iA78 || pvars->iA74 != -1) {
                if (moby->b043 != 5) {
                    func_003C3A10(moby, 5, func_00382468(2), (func_00382498(7, 15) * 5 + 2) / 6);
                }
                func_L01_004450F0(moby, 6, 0);
            }
            pvars->i2D0 = (func_00382498(0x244, 0x258) * 5 + 2) / 6;
        }
        break;
    case 3: {
        s32 n;
        if (func_L01_004561E0(moby)) {
            pvars->iA30 = -1;
        }
        n = func_L01_00454370(moby, pvars->x160);
        if (pvars->iB18 == 0 && pvars->b17B == 0 &&
            fabs_asm(func_003C3D30(&moby->pos, 0, moby, 0.5f) - moby->pos.z) > 7.0f) {
            func_003A52A0(10, 0, moby);
            pvars->iB18 = 1;
        }
        if (pvars->iB24 == 0 && pvars->b17B) {
            pvars->iB24 = 1;
            func_003A52A0(11, 0, moby);
        }
        if (n & 1) {
            func_L02_0034C7B8(moby);
            func_L01_00315900(moby, 0, 0);
            return;
        }
        if (n & 2) {
            if (pvars->h234 == 1) {
                if (moby->b043 != 6) {
                    func_003C3A10(moby, 6, func_00382498(0, 5), (func_00382498(8, 10) * 5 + 2) / 6);
                }
                func_L01_004450F0(moby, 8, 2);
                if (pvars->iA44 != -1) {
                    func_L01_004450F0(moby, 0xB, -1);
                } else if (moby->bBC) {
                    if (moby->b043 != 0x12) {
                        func_003C3A10(moby, 0x12, 0, 8);
                    }
                    func_L01_004450F0(moby, 0x10, 2);
                } else if (func_0038CF38(&moby->pos, &pvars->target_position) < 8.0f) {
                    func_L01_004450F0(moby, 9, -1);
                    if (moby->b043 != 5) {
                        func_003C3A10(moby, 5, 0, (func_00382498(10, 12) * 5 + 2) / 6);
                    }
                }
            } else {
                if (moby->b043 != 0) {
                    func_003C3A10(moby, 0, 0, 8);
                }
                func_L01_004450F0(moby, 7, 1);
                if (pvars->iA78) {
                    if (moby->b043 != 5) {
                        func_003C3A10(moby, 5, 0, 8);
                    }
                    func_L01_004450F0(moby, 6, 0);
                }
                pvars->i2D0 = (func_00382498(0x244, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    }
    }

    switch (moby->state) {
    case 1:
        break;
    case 3: {
        PathEnt_3484D8 *path;
        f32 t;
        s32 n;
        func_L01_0045AA10(moby, moby->yaw);
        if (moby->b060 & 2) {
            func_L01_004450F0(moby, 4, -1);
            if (moby->b043 != 5) {
                func_003C3A10(moby, 5, 0, 8);
            }
            if (pvars->path_index != -1) {
                path = D_L02_0021C700[pvars->path_index];
                t = func_0038CF38(&moby->pos, &path[1]);
                if (func_0038CF38(&moby->pos, &path[path[0].n]) < t) {
                    func_L01_0045C150(moby, D_L02_0021C700[pvars->path_index], 0, path[0].n - 1);
                } else {
                    func_L01_0045C150(moby, D_L02_0021C700[pvars->path_index], path[0].n - 1, 0);
                }
                func_L01_004450F0(moby, 5, -1);
            }
        }
        break;
    }
    case 5:
        if (func_L01_004561B8(moby)) {
            func_L01_0045BD78(moby, 0.0064000003f, D_L02_001DCF74 * 0.020000001f, 0.010053097f, 0.50265485f);
            if (pvars->iB04 && moby->b043 != 6) {
                func_003C3A10(moby, 6, 0, 8);
            }
        }
        if (func_L01_0045BE38(moby, D_L02_0021C700[pvars->path_index])) {
            if (moby->b043 != func_00382468(2) + 1) {
                func_003C3A10(moby, func_00382468(2) + 1, 0, 8);
            }
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    case 6: {
        if (func_L01_004561B8(moby)) {
            a = pvars->home;
            func_L01_004591B8(moby, &a, &pvars->vA80);
            pvars->iA30 = -1;
            if (pvars->iA74 != -1) {
                pvars->home = ((Rec80_3484D8 *)((u8 *)D_L02_001DEA80 + (pvars->iA74 << 7)))->v30;
            }
        }
        func_L01_0045BD78(moby, 0.0064000003f, D_L02_001DCF74 * 0.020000001f, 0.0050265486f, 0.50265485f);
        if (func_0038CF38(&moby->pos, &pvars->vA80) < 0.75f) {
            pvars->vAA0 = pvars->vA80 = pvars->vA90;
            func_L01_00457F20(moby, &pvars->vA80, 1, 0, 6.0f);
            pvars->vAF0 = moby->pos;
            pvars->iAC0 = 0;
        }
        if (func_0038CF38(&moby->pos, &pvars->vAF0) > 4.0f) {
            pvars->vAA0 = pvars->vA80 = pvars->vA90;
            func_L01_00457F20(moby, &pvars->vA80, 1, 0, 6.0f);
            pvars->vAF0 = moby->pos;
            pvars->iAC0 = 0;
        }
        if (func_0038CF38(&moby->pos, &pvars->home) > 5.0f) {
            func_L01_0045A748(moby, &pvars->vA80);
        } else {
            func_L01_0045A748(moby, &pvars->home);
        }
        if (func_L02_0034C9F0(moby) == 1) {
            func_L01_004450F0(moby, 0x1F, -1);
            if (moby->b043 != 0xC) {
                func_003C3A10(moby, 0xC, 5, 5);
            }
        }
        if (func_0038CF38(&moby->pos, &pvars->home) <= 0.5f) {
            func_L01_004450F0(moby, 4, -1);
        }
        break;
    }
    case 4: {
        f32 angle;
        f32 distance;
        if (func_L01_004561B8(moby)) {
            angle = func_00382538();
            distance = func_003824E0(2.0f, 5.0f);
            qzero(&pvars->vA10);
            pvars->vA10.x = func_0038D098(angle) * distance;
            pvars->vA10.y = func_0038D0B0(angle) * distance;
            vec_add_ab(&pvars->vA10, &pvars->vA10, &pvars->home);
            pvars->iA20 = func_00382498(300, 530);
            if (pvars->iB00 != -1 && !func_L01_00456500(&pvars->vA10, pvars->iB00)) {
                pvars->vA10 = pvars->home;
            }
            func_L01_0045BD78(moby, 0.0064000003f, D_L02_001DCF74 * 0.020000001f, 0.0018151426f, 0.12566371f);
        }
        func_L01_00448890(&moby->yaw, func_0038D160(pvars->vA10.x - moby->pos.x, pvars->vA10.y - moby->pos.y), pvars->xA24, 0,
                          0.0018151426f, 0.0018151426f, 0.02792527f);
        func_L01_0045A898(moby, &pvars->vA10, moby->yaw);
        if (func_0038CF38(&moby->pos, &pvars->vA10) < 0.75f) {
            angle = func_00382538();
            distance = func_003824E0(2.0f, 6.0f);
            qzero(&pvars->vA10);
            pvars->vA10.x = func_0038D098(angle) * distance;
            pvars->vA10.y = func_0038D0B0(angle) * distance;
            vec_add_ab(&pvars->vA10, &pvars->vA10, &pvars->home);
        }
        if (func_0038CAD0(&pvars->iA20)) {
            if (moby->b043 != func_00382468(2) + 1) {
                func_003C3A10(moby, func_00382468(2) + 1, 0, 8);
            }
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    }
    case 8: {
        if (func_L01_004561B8(moby)) {
            func_L01_00459188(moby, pvars->target, &pvars->vA80);
            func_L01_0045BD78(moby, 0.016f, D_L02_001DCF70 * 0.020000001f, 0.010053097f, 0.25132743f);
        }
        if (pvars->iA5C && pvars->iB08 != -1 && pvars->iB0C != -1 && func_L01_00456500(&pvars->target_position, pvars->iB08)) {
            func_L01_004450F0(moby, 0x1D, -1);
        }
        if (pvars->target != pvars->mAD0) {
            func_L01_00459188(moby, pvars->target, &pvars->vA80);
        }
        if (pvars->mAD0 != 0) {
            pvars->vA90 = pvars->mAD0->pos;
            a = pvars->mAD0->pos;
        } else {
            a = pvars->vA90;
        }
        if (func_0038CF38(&pvars->vAA0, &a) > 1.0f) {
            pvars->vAA0 = pvars->vA80 = pvars->vA90;
            func_L01_00457F20(moby, &pvars->vA80, 1, 0, 6.0f);
            pvars->vAF0 = moby->pos;
            pvars->iAC0 = 0;
        }
        if (func_0038CF38(&moby->pos, &pvars->vA80) < 0.75f) {
            pvars->vAA0 = pvars->vA80 = pvars->vA90;
            func_L01_00457F20(moby, &pvars->vA80, 1, 0, 6.0f);
            pvars->vAF0 = moby->pos;
            pvars->iAC0 = 0;
        }
        if (func_0038CF38(&moby->pos, &pvars->vAF0) > 4.0f || pvars->iAC0 >= 9) {
            pvars->vAA0 = pvars->vA80 = pvars->vA90;
            func_L01_00457F20(moby, &pvars->vA80, 1, 0, 6.0f);
            pvars->vAF0 = moby->pos;
            pvars->iAC0 = 0;
        }
        func_L01_0045A748(moby, &pvars->vA80);
        if (pvars->f120 < pvars->f098 * 0.8f) {
            pvars->iAC0++;
        }
        if (func_L02_0034C9F0(moby) == 1 &&
            func_0038DBA0(moby->yaw, func_0038D160(pvars->target_position.x - moby->pos.x, pvars->target_position.y - moby->pos.y)) < 1.3962634f) {
            func_L01_004450F0(moby, 0x1F, -1);
            if (moby->b043 != 0xC) {
                func_003C3A10(moby, 0xC, 5, 5);
            }
        }
        if (func_0038CF38(&moby->pos, &pvars->target_position) < 10.0f &&
            func_0038DBA0(moby->yaw, func_0038D160(pvars->target_position.x - moby->pos.x, pvars->target_position.y - moby->pos.y)) < 0.2617994f &&
            pvars->iA5C == 0) {
            if (func_003D3CB0(&moby->pos, &pvars->target_position, 2, moby, 0) == 0) {
                func_L01_004450F0(moby, 0xD, -1);
                if (moby->b043 != 0x11) {
                    func_003C3A10(moby, 0x11, 0, (func_00382498(6, 8) * 5 + 2) / 6);
                }
            }
            if (func_0038CF38(&moby->pos, &pvars->target_position) < 3.0f) {
                func_L01_004450F0(moby, 0x14, -1);
                if (moby->b043 != 0x16) {
                    func_003C3A10(moby, 0x16, 2, 6);
                }
            }
        }
        if (pvars->iA5C && func_0038CF38(&moby->pos, &pvars->target_position) < 3.0f &&
            func_0038DBA0(moby->yaw, func_0038D160(pvars->target_position.x - moby->pos.x, pvars->target_position.y - moby->pos.y)) < 0.2617994f) {
            func_L01_004450F0(moby, 0x14, -1);
            if (moby->b043 != 0x16) {
                func_003C3A10(moby, 0x16, 2, 6);
            }
        }
        break;
    }
    case 29: {
        Vec_3484D8 *goal;
        goal = &((Rec80_3484D8 *)((u8 *)D_L02_001DEA80 + (pvars->iB0C << 7)))->v30;
        if (func_0038CF38(&moby->pos, goal) > 0.75f) {
            func_L01_0045A748(moby, goal);
        } else {
            func_L01_0045BD10(moby, func_0038D160(pvars->target_position.x - moby->pos.x, pvars->target_position.y - moby->pos.y));
            if (func_0038DBA0(moby->yaw, func_0038D160(pvars->target_position.x - moby->pos.x, pvars->target_position.y - moby->pos.y)) < 0.2617994f) {
                func_L01_004450F0(moby, 0xD, -1);
                if (moby->b043 != 0x11) {
                    func_003C3A10(moby, 0x11, 0, (func_00382498(6, 8) * 5 + 2) / 6);
                }
            }
        }
        if (!func_L01_00456500(&pvars->target_position, pvars->iB08)) {
            func_L01_004450F0(moby, 8, -1);
            if (moby->b043 != 6) {
                func_003C3A10(moby, 6, 0, 8);
            }
        }
        break;
    }
    case 9: {
        if (func_L01_004561B8(moby)) {
            func_L01_0045BD78(moby, 0.0064000003f, D_L02_001DCF74 * 0.020000001f, 0.010053097f, 0.25132743f);
        }
        func_L01_0045BD78(moby, 0.0064000003f, D_L02_001DCF74 * 0.020000001f, 0.010053097f, 0.25132743f);
        func_L01_0045A748(moby, &pvars->target_position);
        if (func_L02_0034C9F0(moby) == 1) {
            func_L01_004450F0(moby, 0x1F, -1);
            if (moby->b043 != 0xC) {
                func_003C3A10(moby, 0xC, 5, 5);
            }
        }
        if (func_0038CF38(&moby->pos, &pvars->target_position) < 3.0f &&
            func_0038DBA0(moby->yaw, func_0038D160(pvars->target_position.x - moby->pos.x, pvars->target_position.y - moby->pos.y)) < 0.2617994f) {
            func_L01_004450F0(moby, 0x14, -1);
            if (moby->b043 != 0x16) {
                func_003C3A10(moby, 0x16, 2, 6);
            }
        }
        break;
    }
    case 24:
        if (func_L01_004561B8(moby)) {
            func_L01_0045BD78(moby, 0.0064000003f, D_L02_001DCF74 * 0.020000001f, 0.0018151426f, 0.12566371f);
            pvars->i0A8 |= 4;
            pvars->f07C = pvars->f078 = 0.7f;
            moby->u34.H |= 0x100;
            pvars->f080 = 12.566371f;
            pvars->i0A8 |= 1;
        }
        func_0038CF68(&a, &moby->vC0, 4.0f);
        vec_add_ab(&a, &a, &moby->pos);
        func_L01_0045D218(moby, &a);
        b = moby->pos;
        func_0038CF68(&c, &moby->vE0, 0.25f);
        vec_add_ab(&b, &b, &c);
        if (fabs_asm(func_003C3D30(&b, 0, moby, 0.5f) - moby->pos.z) < 5.0f) {
            if (moby->b043 != 0xF) {
                func_003C3A10(moby, 0xF, 0, 8);
            }
            func_L01_004450F0(moby, 0x19, -1);
        }
        break;
    case 25: {
        f32 t;
        if (func_L01_004561B8(moby)) {
            pvars->i0A8 &= ~4;
            moby->u34.H &= 0xFEFF;
            pvars->i0A8 &= ~1;
            pvars->f080 = 12.566371f;
            moby->iF0 = 0;
            moby->iF4 = 0;
            moby->yaw = func_0038DAB8(moby->yaw, 3.1415927f);
        }
        if (func_L01_004395E0(moby) > 3.0f && moby->b042 == 0xF) {
            c = moby->pos;
            func_0038CF68(&d, &moby->vE0, 0.25f);
            vec_add_ba(&c, &c, &d);
            t = func_003C3D30(&c, 0, moby, 0.5f);
            a = moby->pos;
            func_003C41A0(&a.z, t, &pvars->iA2C, 0.16666667f, 2.0f, 1.5f);
            vec_sub_ab(&b, &a, &moby->pos);
            func_L01_0045AA30(moby, &b);
        }
        if (moby->b060 & 2) {
            if (moby->b043 != 6) {
                func_003C3A10(moby, 6, 0, 5);
            }
            func_L01_004450F0(moby, 8, -1);
        }
        break;
    }
    case 30:
        if (func_L01_004561B8(moby) && (u32)(moby->previous_state - 0x17) < 3) {
            pvars->i0A8 &= ~4;
            moby->u34.H &= 0xFEFF;
            pvars->i0A8 &= ~1;
            pvars->f080 = 12.566371f;
            moby->iF0 = 0;
            moby->iF4 = 0;
            moby->yaw = func_0038DAB8(moby->yaw, 3.1415927f);
        }
        break;
    case 11: {
        Rec80_3484D8 *cuboid;
        if (func_L01_004561B8(moby)) {
            func_L01_0045BD78(moby, 0.016f, D_L02_001DCF70 * 0.020000001f, 0.010053097f, 0.25132743f);
        }
        cuboid = (Rec80_3484D8 *)((u8 *)D_L02_001DEA80 + (pvars->iA44 << 7));
        func_L01_0045A748(moby, &cuboid->v30);
        if (func_L02_0034C9F0(moby) == 1) {
            func_L01_004450F0(moby, 0x1F, -1);
            if (moby->b043 != 0xC) {
                func_003C3A10(moby, 0xC, 5, 5);
            }
        }
        if (func_0038CF38(&moby->pos, &cuboid->v30) < 0.5f) {
            func_L01_004450F0(moby, 0xC, -1);
        }
        break;
    }
    case 12: {
        func_L01_0045BD10(moby, func_0038D160(pvars->target_position.x - moby->pos.x, pvars->target_position.y - moby->pos.y));
        if (func_0038DBA0(moby->yaw, func_0038D160(pvars->target_position.x - moby->pos.x, pvars->target_position.y - moby->pos.y)) < 0.2617994f) {
            if (pvars->iA48 == -1 && func_003D3CB0(&moby->pos, &pvars->target_position, 2, moby, 0) == 0) {
                func_L01_004450F0(moby, 0xD, -1);
                if (moby->b043 != 0x11) {
                    func_003C3A10(moby, 0x11, 0, 5);
                }
            } else if (func_L01_00456500(&pvars->target_position, pvars->iA48) && func_003D3CB0(&moby->pos, &pvars->target_position, 2, moby, 0) == 0) {
                func_L01_004450F0(moby, 0xD, -1);
                if (moby->b043 != 0x11) {
                    func_003C3A10(moby, 0x11, 0, 5);
                }
                if (pvars->iA5C) {
                    pvars->iA44 = -1;
                    func_L01_004450F0(moby, 8, -1);
                    if (moby->b043 != 6) {
                        func_003C3A10(moby, 6, 0, 8);
                    }
                }
            } else {
                func_L01_004450F0(moby, 0x16, -1);
                if (moby->b043 != 3) {
                    func_003C3A10(moby, 3, 0, 8);
                }
            }
        }
        break;
    }
    case 22: {
        if (func_L01_00456500(&pvars->target_position, pvars->iA48) && func_00382468(5) == 0 && func_003D3CB0(&moby->pos, &pvars->target_position, 2, moby, 0) == 0) {
            func_L01_004450F0(moby, 0xD, -1);
            if (moby->b043 != 0x11) {
                func_003C3A10(moby, 0x11, 0, (func_00382498(6, 8) * 5 + 2) / 6);
            }
            if (pvars->iA5C) {
                pvars->iA44 = -1;
                func_L01_004450F0(moby, 8, -1);
                if (moby->b043 != 6) {
                    func_003C3A10(moby, 6, 0, 8);
                }
            }
        }
        a = moby->pos;
        a.z += pvars->f040;
        if (pvars->iA48 == -1 && func_003D3CB0(&a, &pvars->target_position, 2, moby, 0) == 0) {
            func_L01_004450F0(moby, 0xD, -1);
            if (moby->b043 != 0x11) {
                func_003C3A10(moby, 0x11, 0, (func_00382498(6, 8) * 5 + 2) / 6);
            }
            if (pvars->iA5C) {
                pvars->iA44 = -1;
                func_L01_004450F0(moby, 8, -1);
                if (moby->b043 != 6) {
                    func_003C3A10(moby, 6, 0, 8);
                }
            }
        }
        break;
    }
    case 10:
        if (func_L01_004561B8(moby)) {
            func_L01_0045BD78(moby, 0.016f, D_L02_001DCF70 * 0.020000001f, 0.010053097f, 0.25132743f);
        }
        if (func_L01_0045BDE8(moby, pvars->i2DC) ||
            (func_0038CF38(&moby->pos, &pvars->target_position) < 10.0f && pvars->iA5C == 0 && pvars->iA68 == 0) ||
            (pvars->iA5C && func_0038CF38(&moby->pos, &pvars->target_position) < 4.0f && pvars->iA68 == 0)) {
            func_L01_004450F0(moby, 8, -1);
        }
        if (func_L02_0034C9F0(moby) == 1) {
            func_L01_004450F0(moby, 0x1F, -1);
            if (moby->b043 != 0xC) {
                func_003C3A10(moby, 0xC, 5, 5);
            }
        }
        break;
    case 13: {
        Child_3484D8 *held_pvars;
        if (func_L01_0044E1B8(moby, 18.0f) && moby->b042 == 0x11) {
            held_pvars = (Child_3484D8 *)pvars->held_moby->pvars;
            moby->bBC = 1;
            pvars->held_moby->state = 0;
            func_003C2EC0(moby, 0, &a);
            held_pvars->f14 = 0.25f;
            if (func_0038CF38(&moby->pos, &pvars->target_position) < 6.0f) {
                held_pvars->f14 = 0.32f;
            }
            held_pvars->v00 = b;
            held_pvars->v30 = pvars->target_position;
            held_pvars->m20 = pvars->target;
            func_0038CF68(held_pvars, held_pvars, -1.0f);
            func_0038CF68(held_pvars, held_pvars, 0.50000006f);
            pvars->held_moby->u34.H &= 0xFFFD;
            pvars->held_moby->u34.H &= 0xFFFB;
        }
        if (func_L01_0044E1B8(moby, 23.0f)) {
            if (moby->b043 != 0x13) {
                func_003C3A10(moby, 0x13, 0, 8);
            }
            func_L01_004450F0(moby, 0x11, -1);
            if (func_00382468(2)) {
                if (moby->b043 != 0x14) {
                    func_003C3A10(moby, 0x14, 0, 8);
                }
                func_L01_004450F0(moby, 0x12, -1);
            }
            if (pvars->iA70) {
                if (moby->b043 != 0x12) {
                    func_003C3A10(moby, 0x12, 0, 8);
                }
                func_L01_004450F0(moby, 0x10, -1);
            }
        }
        break;
    }
    case 17: {
        Moby_3484D8 *m;
        f32 t;
        func_L01_0045BD78(moby, 0.0064000003f, 0.020000001f, 0.0018151426f, 0.12566371f);
        m = pvars->held_moby;
        t = func_0038DB00(func_0038D160(m->pos.x - moby->pos.x, m->pos.y - moby->pos.y), moby->yaw) * 0.5f;
        pvars->f958 = pvars->f9D8 = t;
        a = moby->vD0;
        func_0038CF68(&a, &a, 5.0f);
        vec_add_ab(&a, &a, &moby->pos);
        func_L02_00431568(moby, &a, 0x10, func_0038D160(a.x - moby->pos.x, a.y - moby->pos.y), -1.0f, -1.0f, -1.0f);
        if (moby->bBC == 0) {
            func_L01_004450F0(moby, 0x13, -1);
            if (moby->b043 != 0x15) {
                func_003C3A10(moby, 0x15, 1, 2);
            }
            pvars->held_moby->u34.H |= 2;
        }
        break;
    }
    case 18: {
        Moby_3484D8 *m;
        f32 t;
        func_L01_0045BD78(moby, 0.0064000003f, 0.020000001f, 0.0018151426f, 0.12566371f);
        m = pvars->held_moby;
        t = func_0038DB00(func_0038D160(m->pos.x - moby->pos.x, m->pos.y - moby->pos.y), moby->yaw) * 0.5f;
        pvars->f958 = pvars->f9D8 = t;
        a = moby->vD0;
        func_0038CF68(&a, &a, -5.0f);
        vec_add_ab(&a, &a, &moby->pos);
        func_L02_00431568(moby, &a, 0x10, func_0038D160(a.x - moby->pos.x, a.y - moby->pos.y), -1.0f, -1.0f, -1.0f);
        if (moby->bBC == 0) {
            func_L01_004450F0(moby, 0x13, -1);
            if (moby->b043 != 0x15) {
                func_003C3A10(moby, 0x15, 1, 2);
            }
            pvars->held_moby->u34.H |= 2;
        }
        break;
    }
    case 14: {
        f32 angle;
        f32 distance;
        if (func_L01_004561B8(moby)) {
            angle = func_L01_00443A18(0.0f, 30.0f) * 0.017453292f;
            angle = func_0038DAB8(func_0038DAB8(moby->yaw, 3.1415927f), angle);
            distance = func_003824E0(7.0f, 8.0f);
            qzero(&pvars->v9F0);
            pvars->v9F0.x = func_0038D098(angle) * distance;
            pvars->v9F0.y = func_0038D0B0(angle) * distance;
            vec_add_ab(&pvars->v9F0, &moby->pos, &pvars->v9F0);
        }
        func_L01_0045A748(moby, &pvars->v9F0);
        if (func_0038CF38(&moby->pos, &pvars->v9F0) < 1.0f ||
            (pvars->held_moby->state == 1 && func_0038CF38(&moby->pos, &pvars->held_moby->pos) < 12.0f)) {
            func_L01_004450F0(moby, 0xF, -1);
        }
        break;
    }
    case 15: {
        Moby_3484D8 *m;
        m = pvars->held_moby;
        func_L01_0045BD10(moby, func_0038D160(m->pos.x - moby->pos.x, m->pos.y - moby->pos.y));
        if (func_0038DBA0(moby->yaw, func_0038D160(pvars->held_moby->pos.x - moby->pos.x, pvars->held_moby->pos.y - moby->pos.y)) < 0.61086524f) {
            func_L01_004450F0(moby, 0x10, -1);
            if (moby->b043 != 0x12) {
                func_003C3A10(moby, 0x12, 0, 8);
            }
        }
        break;
    }
    case 16: {
        Moby_3484D8 *m;
        f32 t;
        m = pvars->held_moby;
        t = func_0038DB00(func_0038D160(m->pos.x - moby->pos.x, m->pos.y - moby->pos.y), moby->yaw) * 0.5f;
        pvars->f958 = pvars->f9D8 = t;
        if (moby->bBC == 0) {
            func_L01_004450F0(moby, 0x13, -1);
            if (moby->b043 != 0x15) {
                func_003C3A10(moby, 0x15, 1, 2);
            }
            pvars->held_moby->u34.H |= 2;
        }
        break;
    }
    case 19:
        func_L02_00352320(pvars->held_moby);
        func_L01_00404808(func_L02_00352208, pvars->held_moby);
        func_L01_0044FD88(moby, pvars->held_moby, 0, 0);
        if (func_L01_0044E1B8(moby, 27.0f) && moby->b042 == 0x15) {
            func_L01_004450F0(moby, 8, -1);
            if (moby->b043 != 6) {
                func_003C3A10(moby, 6, 0, 8);
            }
            if (pvars->iA44 != -1) {
                if (func_0038CF38(&moby->pos, &((Rec80_3484D8 *)((u8 *)D_L02_001DEA80 + (pvars->iA44 << 7)))->v30) > 5.0f) {
                    if (moby->b043 != 6) {
                        func_003C3A10(moby, 6, 0, 8);
                    }
                    func_L01_004450F0(moby, 0xB, -1);
                } else {
                    func_L01_004450F0(moby, 0xD, -1);
                    if (moby->b043 != 0x11) {
                        func_003C3A10(moby, 0x11, 0, (func_00382498(6, 8) * 5 + 2) / 6);
                    }
                }
            }
            func_L02_003523D0(pvars->held_moby);
        }
        break;
    case 20:
        if (moby->b060 & 2) {
            if (moby->b043 != 4) {
                func_003C3A10(moby, 4, 0, 8);
            }
            func_L01_004450F0(moby, 0x1C, -1);
        }
        if (func_L01_004395E0(moby) > 15.0f) {
            func_003C2F58(pvars->held_moby, 0, &a);
            func_0038CF68(&b, &moby->vC0, 0.5f);
            func_0038CE20(&b, &b, 2.0f);
            b.w = 5627.925f;
            if (pvars->b05F == 0) {
                func_L01_00446760(&hit, moby, 1, pvars->b044, &b);
            } else {
                func_L01_00446760(&hit, moby, 0x10001, pvars->b044, &b);
            }
            hit.c19 = 1;
            hit.H1A = moby->class_id;
            hit.c18 = 0;
            func_003D4D00(&a, 0, moby, &hit, 0.6f);
        }
        break;
    case 28:
        if (moby->b060 & 2) {
            if (moby->b043 != 6) {
                func_003C3A10(moby, 6, 0, 8);
            }
            func_L01_004450F0(moby, 8, -1);
        }
        break;
    case 31: {
        f32 t;
        if (func_L01_004561B8(moby)) {
            pvars->vA10.z = moby->pos.z;
        }
        if (moby->b042 == 0xC) {
            t = func_L01_004395E0(moby);
            if (t > 8.0f && t < 24.0f) {
                func_0038CF68(&c, &moby->vC0, 0.21875f);
                vec_add_ba(&a, &moby->pos, &c);
            }
            if (t > 8.0f && t < 16.0f) {
                func_003C41A0(&a.z, pvars->vA10.z + 1.5f, &pvars->iA2C, 0.1875f, 0.375f, 0.1875f);
            }
            if (t == 16.0f) {
                pvars->iA2C = 0;
            }
            if (t > 16.0f && t < 24.0f) {
                func_003C41A0(&a.z, func_003C3D30(&moby->pos, 0, 0, 0.5f), &pvars->iA2C, 0.03125f, 0.375f, 0.28125f);
            }
            if (t > 8.0f && t < 24.0f) {
                vec_sub_ab(&b, &a, &moby->pos);
                func_L01_0045AA30(moby, &b);
            }
        }
        if (moby->b060 & 2) {
            if (moby->b043 != 6) {
                func_003C3A10(moby, 6, 0, 8);
            }
            if (moby->previous_state == 0xA) {
                func_L01_004450F0(moby, 0xA, -1);
            } else if (moby->previous_state == 0xB) {
                func_L01_004450F0(moby, 0xB, -1);
            } else {
                func_L01_004450F0(moby, 8, -1);
            }
            if (moby->previous_state == 6 || moby->substate == 0) {
                func_L01_004450F0(moby, 6, -1);
                if (moby->b043 != 5) {
                    func_003C3A10(moby, 5, 0, 8);
                }
            }
        }
        break;
    }
    case 32: {
        f32 t;
        if (func_L01_004561B8(moby)) {
            pvars->vA10.z = moby->pos.z;
        }
        if (moby->b042 == 0xC) {
            t = func_L01_004395E0(moby);
            if (t > 8.0f && t < 24.0f) {
                func_0038CF68(&c, &moby->vC0, 0.21875f);
                vec_add_ba(&a, &moby->pos, &c);
            }
            if (t > 8.0f && t < 16.0f) {
                func_003C41A0(&a.z, pvars->vA10.z + 1.5f + 3.0f, &pvars->iA2C, 0.5625f, 1.125f, 0.5625f);
            }
            if (t == 16.0f) {
                pvars->iA2C = 0;
            }
            if (t > 16.0f && t < 24.0f) {
                func_003C41A0(&a.z, func_003C3D30(&moby->pos, 0, 0, 0.5f), &pvars->iA2C, 0.09375f, 1.125f, 0.84375f);
            }
            if (t > 8.0f && t < 24.0f) {
                vec_sub_ab(&b, &a, &moby->pos);
                func_L01_0045AA30(moby, &b);
            }
        }
        if (moby->b060 & 2) {
            if (moby->b043 != 6) {
                func_003C3A10(moby, 6, 0, 8);
            }
            if (moby->previous_state == 0xA) {
                func_L01_004450F0(moby, 0xA, -1);
            } else if (moby->previous_state == 0xB) {
                func_L01_004450F0(moby, 0xB, -1);
            } else {
                func_L01_004450F0(moby, 8, -1);
            }
        }
        break;
    }
    case 33: {
        f32 t;
        if (func_L01_004561B8(moby)) {
            pvars->vA10.z = moby->pos.z;
        }
        if (moby->b042 == 0xC) {
            t = func_L01_004395E0(moby);
            if (t > 8.0f && t < 24.0f) {
                func_0038CF68(&c, &moby->vC0, 0.21875f);
                vec_add_ba(&a, &moby->pos, &c);
            }
            if (t > 8.0f && t < 16.0f) {
                func_003C41A0(&a.z, pvars->vA10.z + 1.5f, &pvars->iA2C, 0.5625f, 1.125f, 0.5625f);
            }
            if (t == 16.0f) {
                pvars->iA2C = 0;
            }
            if (t > 16.0f && t < 24.0f) {
                func_003C41A0(&a.z, func_003C3D30(&moby->pos, 0, 0, 0.5f), &pvars->iA2C, 0.09375f, 1.125f, 0.84375f);
            }
            if (t > 8.0f && t < 24.0f) {
                vec_sub_ab(&b, &a, &moby->pos);
                func_L01_0045AA30(moby, &b);
            }
        }
        if (moby->b060 & 2) {
            if (moby->b043 != 6) {
                func_003C3A10(moby, 6, 0, 8);
            }
            if (moby->previous_state == 0xA) {
                func_L01_004450F0(moby, 0xA, -1);
            } else if (moby->previous_state == 0xB) {
                func_L01_004450F0(moby, 0xB, -1);
            } else {
                func_L01_004450F0(moby, 8, -1);
            }
        }
        break;
    }
    case 35: {
        PathEnt_3484D8 *path;
        if (func_L01_004395E0(moby) > 5.0f && moby->b042 == 7) {
            path = D_L02_0021C700[pvars->iA30];
            func_003C4138(&moby->pos.z, path[1].v.z - 3.75f, 0.40000004f);
            func_L01_0045BD10(moby, func_0038D160(path[2].v.x - moby->pos.x, path[2].v.y - moby->pos.y));
        }
        if (moby->b060 & 2) {
            pvars->iA38 = 0;
            func_L01_004450F0(moby, 0x24, -1);
            if (moby->b043 != 8) {
                func_003C3A10(moby, 8, 0, 8);
            }
            pvars->fA3C = 0.080000006f;
        }
        break;
    }
    case 36: {
        PathEnt_3484D8 *path;
        func_L01_00446780(moby, &moby->pos, 0x8000000, 0.75f, 1.0f, 1.0f, 0, 1, 0);
        path = D_L02_0021C700[pvars->iA30];
        b = moby->pos;
        b.z += 4.5f;
        vec_sub_ba(&a, &path[pvars->iA38 + 2], &path[pvars->iA38 + 1]);
        func_0038CF68(&a, &a, pvars->fA3C);
        vec_add_ba(&moby->pos, &a, &moby->pos);
        pvars->fA3C += 0.0024f;
        if (pvars->fA3C > 0.28000003f) {
            pvars->fA3C = 0.28000003f;
        }
        func_0038CF38(&moby->pos, &path[pvars->iA38 + 2]);
        if (func_0038CF38(&moby->pos, &path[pvars->iA38 + 2]) < 0.35f) {
            pvars->iA38++;
            if (pvars->iA38 >= path[0].n - 1) {
                func_L01_004450F0(moby, 0x25, -1);
                if (moby->b043 != 0xB) {
                    func_003C3A10(moby, 0xB, 0, 3);
                }
                func_003C3D30(&moby->pos, 0, 0, 0.5f);
            }
        }
        break;
    }
    case 37: {
        if (func_L01_004561B8(moby)) {
            pvars->iA2C = 0;
        }
        func_L01_00446780(moby, &moby->pos, 0x8000000, 0.75f, 1.0f, 1.0f, 0, 1, 0);
        if (func_L01_004395E0(moby) < 16.0f || moby->b042 != 0xB) {
            {f32 *z = &moby->pos.z; void *goal = &pvars->iA2C; func_003C41A0(z, func_003C3D30(&moby->pos, 0, 0, 0.5f), goal, 0.008f, 0.0156000005f, 0.42000002f);}
            a.x = func_0038D098(moby->yaw) * pvars->fA3C;
            a.y = func_0038D0B0(moby->yaw) * pvars->fA3C;
            a.z = 0.0f;
            pvars->fA3C -= 0.0024f;
            vec_add_ba(&moby->pos, &a, &moby->pos);
        }
        func_L01_0044E1B8(moby, 10.0f);
        if (func_L01_0044E1B8(moby, 18.0f) && moby->b042 == 0xB) {
            pvars->iA30 = -1;
            func_L01_004450F0(moby, 8, -1);
            if (moby->b043 != 6) {
                func_003C3A10(moby, 6, 0, 5);
            }
            if (pvars->i2DC != -1) {
                func_L01_004450F0(moby, 0xA, -1);
            }
            if (pvars->iA4C == -1) {
                if (func_0038DBA0(moby->yaw, func_0038D160(pvars->target_position.x - moby->pos.x, pvars->target_position.y - moby->pos.y)) < 0.34906584f &&
                    pvars->iA5C == 0 && func_003D3CB0(&moby->pos, &pvars->target_position, 2, moby, 0) == 0) {
                    if (moby->b043 != 0x11) {
                        func_003C3A10(moby, 0x11, 0, 5);
                    }
                    func_L01_004450F0(moby, 0xD, -1);
                }
            } else {
                func_L01_004450F0(moby, 0x27, -1);
                pvars->iA30 = pvars->iA4C;
            }
        }
        break;
    }
    case 40: {
        func_L01_00446780(moby, &moby->pos, 0x8000000, 0.75f, 1.0f, 1.0f, 0, 1, 0);
        func_003C4138(&moby->pos.z, func_003C3D30(&moby->pos, 0, 0, 0.5f), 0.70000005f);
        a.x = func_0038D098(moby->yaw) * pvars->fA3C;
        a.y = func_0038D0B0(moby->yaw) * pvars->fA3C;
        a.z = 0.0f;
        vec_add_ba(&moby->pos, &a, &moby->pos);
        if (abs_asm(moby->pos.z - func_003C3D30(&moby->pos, 0, 0, 0.5f) < 0.1f)) {
            if (moby->b043 != 0xB) {
                func_003C3A10(moby, 0xB, 0, 2);
            }
            func_L01_004450F0(moby, 0x26, -1);
        }
        break;
    }
    case 38: {
        func_L01_00446780(moby, &moby->pos, 0x8000000, 0.75f, 1.0f, 1.0f, 0, 1, 0);
        if (func_L01_004395E0(moby) < 5.0f || moby->b042 != 0xB) {
            func_003C4138(&moby->pos.z, func_003C3D30(&moby->pos, 0, 0, 0.5f), 0.16000001f);
            a.x = func_0038D098(moby->yaw) * pvars->fA3C;
            a.y = func_0038D0B0(moby->yaw) * pvars->fA3C;
            a.z = 0.0f;
            vec_add_ba(&moby->pos, &a, &moby->pos);
        }
        if (moby->b060 & 2) {
            func_L01_004450F0(moby, 8, -1);
            if (moby->b043 != 6) {
                func_003C3A10(moby, 6, 0, 8);
            }
            if (pvars->i2DC != -1) {
                func_L01_004450F0(moby, 0xA, -1);
            }
            if (pvars->iA4C != -1) {
                func_L01_004450F0(moby, 0x27, -1);
                pvars->iA30 = pvars->iA4C;
            }
        }
        break;
    }
    case 39: {
        Vec_3484D8 *goal;
        goal = &D_L02_0021C700[pvars->iA30][1].v;
        func_L01_0045A748(moby, goal);
        if (func_0038CF38(&moby->pos, goal) <= pvars->f0A4) {
            pvars->iA4C = -1;
            func_L01_004450F0(moby, 0x23, -1);
            if (moby->b043 != 7) {
                func_003C3A10(moby, 7, 0, 8);
            }
        }
        break;
    }
    }

    /* Touching ground with material 0 or 1 (probably water): change to state 0x1B with a ring,
       ripples and droplets. */
    if ((u32)(moby->state - 0x20) >= 2 && func_L01_004513A8(&moby->pos, 0, 0) < 0.1f && moby->substate != 4 && moby->substate != 3 &&
        (func_003D5630() == 0 || func_003D5630() == 1)) {
        func_L01_004450F0(moby, 0x1B, 4);
        if (moby->b043 != 0xA) {
            func_003C3A10(moby, 0xA, 0, 5);
        }
        a = moby->pos;
        func_L01_003016B0(&a, 3, 3.25f, 1.025f);
        for (i = 0; i < 3; i++) {
            b.x = moby->pos.x + func_003824E0(-0.3f, 0.3f);
            b.y = moby->pos.y + func_003824E0(-0.3f, 0.3f);
            b.z = moby->pos.z;
            func_L01_0046A938(&b, &moby->pos.z, -1, func_003824E0(0.5f, 0.75f), 5250.0f);
        }
        for (j = 0; j < 16; j++) {
            angle = func_00382538();
            distance = func_003824E0(0.0f, 0.060000002f);
            b.x = func_0038D098(angle) * distance;
            b.y = func_0038D0B0(angle) * distance;
            b.z = func_003824E0(0.060000002f, 0.16000001f);
            c.x = moby->pos.x + b.x * 8.0f;
            c.y = moby->pos.y + b.x * 8.0f;
            c.z = moby->pos.z - func_003824E0(0.0f, 0.2f);
            n = func_00382468(2);
            func_L01_00468A68(&c, &b, n, func_00382498(90, 120));
        }
    }
    func_L02_0034C858(moby);
}
/* localdecomp:end func_L02_003484D8 */

/* localdecomp:start func_L02_0034BF90 */
extern u8 D_L02_001D66B0;
extern u8 D_L02_001E1300[];
__asm__(".extern D_L02_001E1300, 16");
s32 func_L02_0034C308(void *);
void func_L02_0034C7B8(void *);
void func_003C7C38(void *);
void func_L01_0044FD88(void *, void *, s32, s32);
s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
void func_L01_003A6BB0(void *);
void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
s32 func_L01_00452860(void *, void *, s32);
void func_L01_00456BD0(void *, s32);
void func_L01_00456C98(void *, s32, f32, void *, s32, s32, s32, s32, s32, f32, f32, s32, s32);
f32 func_L01_0040E548(void *, void *);
void func_L01_004472C0(void *);

/* Common start of the level 2 enemy's frame: sets it up on state 0, handles hits, infection,
   debris and target search. Returns 1 if the enemy died this frame (or setup asks to stop), else
   0. */
s32 func_L02_0034BF90(void *arg) {
    u8 *moby = arg;
    u8 *pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 0 && func_L02_0034C308(moby) != 0) return 1;
    if (*(u8 **)(pvars + 0xB14) != 0) {
        *(s32 *)(*(u8 **)(pvars + 0xB14) + 0x98) = *(s32 *)(*(u8 **)(*(u8 **)(pvars + 0xB14) + 0x24) + 0x10);
        func_003C7C38(*(void **)(pvars + 0xB14));
    }
    if (pvars[0x3E] == 2) {
        func_L02_0034C7B8(moby);
        return 1;
    }
    if (moby[0xBC] == 0) func_L01_0044FD88(moby, *(void **)(pvars + 0x2E0), 0, 0);
    if (moby[0x20] != 0x17) {
        if (func_L01_00452FB0(moby, pvars + 0x160, 0, 0, 0) != 0) {
            if (*(s32 *)(pvars + 0xA30) != -1) *(s32 *)(pvars + 0xA30) = -1;
            func_L01_003A6BB0(moby);
        }
    }
    if (*(u16 *)(moby + 0x7C) != 0) {
        if (*(f32 *)(pvars + 0x30) <= 2.0f) {
            func_L01_00451FE0(moby, 0x38, &D_L02_001D66B0, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            *(u16 *)(moby + 0x7C) = 0;
        }
    }
    if (pvars[0x5E] != 0) {
        func_L02_0034C7B8(moby);
        return 1;
    }
    if (*(f32 *)(moby + 0x18) < 309.0f && 309.0f < *(f32 *)(pvars + 0xA08)) {
        func_L02_0034C7B8(moby);
        return 1;
    }
    if (*(f32 *)(pvars + 0xA08) < 309.0f && *(f32 *)(moby + 0x18) < 25.0f) {
        func_L02_0034C7B8(moby);
        return 1;
    }
    func_L01_00452860(moby, pvars + 0x30, 0);
    if (pvars[0x5F] != 0) {
        func_L01_00456BD0(moby, 3);
        if (moby[0x95] == 0)
            func_L01_00456C98(moby, *(s32 *)(pvars + 0x2C0), *(f32 *)(pvars + 0x2C4), pvars + 0xA00, 0, 0, 0, 3, 0, 10.0f, 1.0f, 0, 0);
        else
            func_L01_00456C98(moby, *(s32 *)(pvars + 0x2C8), *(f32 *)(pvars + 0x2CC), pvars + 0xA00, 0, 0, 0, 3, 0, 10.0f, 1.0f, 0, 0);
    } else {
        if (moby[0x20] != 0x1A) func_L01_00456BD0(moby, 3);
        if (moby[0x95] == 0)
            func_L01_00456C98(moby, *(s32 *)(pvars + 0x2C0), *(f32 *)(pvars + 0x2C4), pvars + 0xA00, 0, 0, 0, 1, 0, 10.0f, 1.0f, 0, 0);
        else
            func_L01_00456C98(moby, *(s32 *)(pvars + 0x2C8), *(f32 *)(pvars + 0x2CC), pvars + 0xA00, 0, 0, 0, 1, 0, 10.0f, 1.0f, 0, 0);
    }
    if (moby[0x31] != 0) {
        if (func_L01_0040E548(D_L02_001E1300, moby + 0x10) < 576.0f) {
            func_L01_004472C0(moby);
            moby[0x6F] = 0x16;
        }
    }
    return 0;
}
/* localdecomp:end func_L02_0034BF90 */

/* localdecomp:start func_L02_0034C308 */
typedef struct S_0034C308 {
    u8 pad0[0x30];
    /* 0x030 */ f32 f30;
    /* 0x034 */ s16 h34;
    u8 pad36[0x3];
    /* 0x039 */ u8 b39;
    u8 pad3A[0x4];
    /* 0x03E */ u8 b3E;
    /* 0x03F */ u8 b3F;
    /* 0x040 */ f32 f40;
    u8 pad44[0x14];
    /* 0x058 */ u8 b58;
    u8 pad59[0x1];
    /* 0x05A */ u8 b5A;
    u8 pad5B[0x15];
    /* 0x070 */ f32 f70;
    /* 0x074 */ f32 f74;
    /* 0x078 */ f32 f78;
    /* 0x07C */ f32 f7C;
    /* 0x080 */ f32 f80;
    u8 pad84[0x18];
    /* 0x09C */ f32 f9C;
    /* 0x0A0 */ f32 fA0;
    /* 0x0A4 */ f32 fA4;
    u8 padA8[0x4];
    /* 0x0AC */ s32 iAC;
    u8 padB0[0x8];
    /* 0x0B8 */ void *pB8;
    /* 0x0BC */ void *pBC;
    u8 padC0[0xB0];
    /* 0x170 */ u8 b170;
    /* 0x171 */ u8 b171;
    /* 0x172 */ u8 b172;
    u8 pad173[0x3];
    /* 0x176 */ u8 b176;
    u8 pad177[0x5];
    /* 0x17C */ f32 f17C;
    /* 0x180 */ f32 f180;
    /* 0x184 */ f32 f184;
    /* 0x188 */ f32 f188;
    /* 0x18C */ f32 f18C;
    /* 0x190 */ f32 f190;
    /* 0x194 */ f32 f194;
    u8 pad198[0x4];
    /* 0x19C */ f32 f19C;
    u8 pad1A0[0x8];
    /* 0x1A8 */ u8 b1A8;
    u8 pad1A9[0x23];
    /* 0x1CC */ u8 b1CC;
    /* 0x1CD */ u8 b1CD;
    u8 pad1CE[0x4];
    /* 0x1D2 */ u8 b1D2;
    /* 0x1D3 */ u8 b1D3;
    u8 pad1D4[0x4];
    /* 0x1D8 */ u8 b1D8;
    /* 0x1D9 */ u8 b1D9;
    /* 0x1DA */ u8 b1DA;
    /* 0x1DB */ u8 b1DB;
    u8 pad1DC[0x104];
    /* 0x2E0 */ u8 *m2E0;
    u8 pad2E4[0x60C];
    /* 0x8F0 */ u8 x8F0[0x80];
    /* 0x970 */ u8 x970[0x10];
    u8 pad980[0x80];
    /* 0xA00 */ vu0_v4 vA00;
    u8 padA10[0x20];
    /* 0xA30 */ s32 iA30;
    /* 0xA34 */ s32 iA34;
    u8 padA38[0x1C];
    /* 0xA54 */ s32 iA54;
    /* 0xA58 */ s32 iA58;
    u8 padA5C[0x4];
    /* 0xA60 */ s32 iA60;
    u8 padA64[0x10];
    /* 0xA74 */ s32 iA74;
    /* 0xA78 */ s32 iA78;
    u8 padA7C[0x94];
    /* 0xB10 */ s32 iB10;
    /* 0xB14 */ u8 *pB14;
    u8 padB18[0x8];
    /* 0xB20 */ s32 iB20;
} S_0034C308;

extern void *func_003C24B0(s32, s32);
extern void func_L01_00456160(void *, void *);
extern u8 D_L02_001E8060[];
__asm__(".extern D_L02_001E8060, 16");
__asm__(".extern D_L02_001DCF70, 4");

/* Sets up the level 2 enemy: hit and walker parameters, its held moby of class 0x175C, a
   starting state from its path or flags, and optionally snaps it to the ground. Always returns
   0. */
s32 func_L02_0034C308(void *arg) {
    u8 *moby = arg;
    S_0034C308 *pvars = *(S_0034C308 **)(moby + 0x68);
    vu0_v4 probe_end;
    f32 one;

    if (func_00382468(2) != 0) *(u16 *)(moby + 0x34) |= 0x8000;
    if (pvars->iB10 != -1) {
        pvars->pB14 = (u8 *)D_L02_001DE99C + (pvars->iB10 << 8);
        *(u16 *)(pvars->pB14 + 0x34) |= 0x41;
        *(u16 *)(pvars->pB14 + 0x34) &= 0xEFFF;
        *(s32 *)(pvars->pB14 + 0x98) = 0;
        func_L01_004AA7E8(pvars->pB14, 1);
    }
    pvars->vA00 = *(vu0_v4 *)(moby + 0x10);
    pvars->b170 = 0x1E;
    pvars->b1A8 = 3;
    pvars->b171 = 0x18;
    pvars->b172 = 0x18;
    pvars->b176 = 0x1A;
    pvars->b1D2 = 9;
    pvars->f190 = 0.5f;
    pvars->f194 = 0.75f;
    pvars->f19C = 0.15f;
    pvars->b1D8 = 2;
    pvars->b1DB = 0x16;
    pvars->b1CC = 8;
    pvars->b1D3 = 0x10;
    pvars->b1CD = 0x10;
    pvars->f17C = 0.3f;
    pvars->f184 = 0.010000001f;
    pvars->f188 = 0.014f;
    pvars->f18C = 0.00080000004f;
    one = 1.0f;
    pvars->f70 = 0.6f;
    pvars->f74 = 0.25f;
    pvars->f78 = 0.4f;
    pvars->fA4 = 0.1f;
    pvars->f80 = 1.4835298f;
    pvars->fA0 = 0.34906584f;
    pvars->f9C = 0.00392f;
    pvars->pB8 = pvars->x970;
    pvars->pBC = pvars->x8F0;
    pvars->f180 = 0.020000001f;
    pvars->b1D9 = 0;
    pvars->b1DA = 0;
    pvars->f7C = one;
    pvars->iAC = pvars->iB20;
    func_L01_0045BD78(moby, 0.016f, D_L02_001DCF70 * 0.020000001f, 0.010053097f, 0.25132743f);
    pvars->b58 = 0x14;
    pvars->b5A = 0xE;
    *(u16 *)(moby + 0x7C) = 1 << func_00382468(3);
    if (pvars->h34 == 0) {
        pvars->h34 = 4;
        pvars->f30 = 4.0f;
    }
    pvars->f40 = one;
    pvars->b39 = 1;
    pvars->b3F = 0;
    pvars->b3E = 1;
    pvars->m2E0 = func_003C24B0(0x175C, 0x80);
    func_L01_00456160(pvars->m2E0, moby);
    *(void **)(pvars->m2E0 + 0xB8) = moby;
    func_L01_0044FD88(moby, pvars->m2E0, 0, 0);
    *(u16 *)(pvars->m2E0 + 0x32) = *(u16 *)(moby + 0x32);
    func_L01_004450F0(moby, 4, 0);
    if (moby[0x43] != 5) func_003C3A10(moby, 5, func_00382498(0, 10), 0);
    if (pvars->iA30 != -1) {
        pvars->iA34 = 1;
        if (pvars->iA74 == -1) pvars->iA78 = 0;
    }
    if (pvars->iA34 != 0) {
        s32 keyframe;
        func_L01_004450F0(moby, 1, -1);
        keyframe = func_00382498(1, 4) * 3;
        if (moby[0x43] != 0x1C) func_003C3A10(moby, 0x1C, keyframe, (func_00382498(0, 10) * 5 + 2) / 6);
    }
    if (pvars->iA54 != -1) {
        func_L01_004450F0(moby, 5, -1);
        if (moby[0x43] != 5) func_003C3A10(moby, 5, func_00382498(0, 10), 0);
    }
    if (pvars->iA60 != 0) {
        if (moby[0x43] != 0xD) func_003C3A10(moby, 0xD, 0, 0);
        func_L01_004450F0(moby, 0x17, -1);
        func_0038CF68(&probe_end, moby + 0xE0, -1.0f);
        vec_add_ab(&probe_end, &probe_end, moby + 0x10);
        if (func_003D3CB0(moby + 0x10, &probe_end, 0, moby, 0) != 0) *(vu0_v4 *)(moby + 0x10) = *(vu0_v4 *)D_L02_001E8060;
    }
    if (pvars->iA58 != 0) {
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        *(s32 *)(moby + 0x98) = 0;
        func_L01_004AA7E8(moby, 1);
        func_L01_004450F0(moby, 0x1A, -1);
    }
    return 0;
}
/* localdecomp:end func_L02_0034C308 */

/* localdecomp:start func_L02_0034C7B8 */
void func_003C2880(void *);
void func_003C7C38(void *);
void func_L01_004443E8(void *, s32, s32);

/* Removes the enemy's held moby and that moby's two attachments, then reports the enemy as
   killed. */
void func_L02_0034C7B8(void *moby) {
    void *first_attachment;
    void *second_attachment;
    void *held_pvars;
    void *pvars;
    void *linked_moby;

    pvars = *(void **)((u8 *)moby + 0x68);
    held_pvars = *(void **)((u8 *)((*(void **)((u8 *)pvars + 0x2E0))) + 0x68);
    first_attachment = *(void **)((u8 *)held_pvars + 0x18);
    if (first_attachment != 0) {
        func_003C2880(first_attachment);
        *(void **)((u8 *)held_pvars + 0x18) = 0;
    }
    second_attachment = *(void **)((u8 *)held_pvars + 0x1C);
    if (second_attachment != 0) {
        func_003C2880(second_attachment);
        *(void **)((u8 *)held_pvars + 0x1C) = 0;
    }
    func_003C2880((*(void **)((u8 *)pvars + 0x2E0)));
    linked_moby = *(void **)((u8 *)pvars + 0xB14);
    if (linked_moby != 0) {
        *(s32 *)((u8 *)linked_moby + 0x98) = 0;
        func_003C7C38((*(void **)((u8 *)pvars + 0xB14)));
    }
    func_L01_004443E8(moby, 0, 3);
}
/* localdecomp:end func_L02_0034C7B8 */

/* localdecomp:start func_L02_0034C858 */
s32 func_0038CAD0(void *);
s32 func_0038CB00(void *);
void func_L01_0044E850(void *, void *, s32, f32, f32);
void func_L01_00451DF8(void *, void *, s32, s32, f32);
void func_003C7C38(void *);

/* End of the level 2 enemy's frame: ticks its timers, advances the counter at +0x96, drives its
   joint layers and updates the bounds of its linked moby. */
void func_L02_0034C858(void *moby) {
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);
    void *linked_moby;
    func_0038CAD0(pvars + 0x2D0);
    func_0038CB00(pvars + 0x2D4);
    if (*(u16 *)((u8 *)moby + 0x96) < 0xFFFF) {
        *(u16 *)((u8 *)moby + 0x96) = *(u16 *)((u8 *)moby + 0x96) + 1;
    }
    func_L01_0044E850(moby, pvars + 0x970, 2, 0.0432f, 0.43200004f);
    func_L01_0044E850(moby, pvars + 0x8F0, 1, 0.0432f, 0.43200004f);
    func_L01_00451DF8(moby, pvars + 0x240, 2, 1, 2.5f);
    linked_moby = *(void **)(pvars + 0xB14);
    if (linked_moby != 0) {
        *(s32 *)((u8 *)linked_moby + 0x98) = 0;
        func_003C7C38(*(void **)(pvars + 0xB14));
    }
}
/* localdecomp:end func_L02_0034C858 */
