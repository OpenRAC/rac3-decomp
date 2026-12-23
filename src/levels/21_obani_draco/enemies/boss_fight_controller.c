#include "common.h"

/* localdecomp:start func_L21_00336EF0 */
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 pad4[4];
    u8 f8;
    u8 f9;
    u8 fA;
    u8 padB[5];
    u8 f10;
    u8 f11;
    u8 f12;
    u8 pad13[5];
    u8 f18;
    u8 f19;
    s16 f1A;
    u8 pad1C[4];
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
    u8 pad30[0x28];
    s32 f58;
    s32 f5C;
    u8 pad60[0x18];
    s16 f78;
    u8 f7A;
    u8 pad7B[2];
    u8 f7D;
    u8 pad7E;
    u8 f7F;
    u8 pad80[0x4C];
    s32 fCC;
    s32 fD0;
    s32 fD4;
    s32 fD8;
} V_00336EF0;

typedef struct {
    s32 (*f0)(u8 *, s32);
    s32 (*f4)(u8 *);
    u8 pad8[0xC];
    void (*f14)(u8 *, s32);
    u8 pad18[4];
    s32 (*f1C)(u8 *);
    u8 pad20[0x10];
    s32 (*f30)(u8 *);
    u8 pad34[0xC];
    s32 (*f40)(u8 *);
} VT_00336EF0;

typedef struct {
    u8 pad0[0x24];
    s32 f24;
    u8 pad28[0x14];
    s16 f3C;
    u8 pad3E[0xA];
    s16 f48;
    u8 pad4A[0x22];
    s32 f6C;
    u8 pad70[6];
    s16 f76;
    u8 pad78[0x1C];
    s32 f94;
    s16 f98;
    u8 pad9A[4];
    s16 f9E;
} D_00336EF0;

extern s32 func_L21_00337BB8(void *arg0);
extern void func_L21_00337BF0(void *arg0);
extern void func_L21_00338090(void *arg0);
extern void func_L21_00338150(void *arg0);
extern void func_L21_003381D8(void *arg0);
extern void func_L21_003383A8(void *arg0, s32 count);
extern void func_L21_00338638(void *arg0, s32 arg1);
extern void func_L21_003387B0(void *arg0);
extern void func_L21_00338B00(u8 *arg0);
extern s32 func_L21_00338C20(void *arg0);
extern s32 func_L21_00338CC8(void *arg0, u8 *arg1);
extern s32 func_L21_00338D38(void);
extern s32 func_L21_00338D60(void *arg0, u8 *arg1);
extern void func_L21_00339088(void *arg0);
extern s32 func_L21_003AA068(void *arg0);
extern s32 func_L21_003AA090(void *arg0);
extern void func_L01_003B0F18(void *);
extern s32 func_0038CB00(void *);
extern void func_0039EF28(void);
extern VT_00336EF0 *func_L01_0043B568(s32, s32, s32);
extern s32 func_00382380(void *, s32, s32);
extern s32 func_00382498(s32, s32);
void func_L01_004450F0(s32, s32, s32);
extern void func_L01_00445170(u8 *a, u8 v);
extern s32 func_L01_004561B8(void *);
extern s32 func_L01_004561E0(void *);
extern void func_L01_00456230(u8 *, s32);
extern void func_L01_00459AF8(void);
extern void func_003A1798(void);
extern void func_L01_0045F1E8(s32, s32);
extern void func_003A1C28(void);
extern void func_003A2B68(s32, s32);
extern s32 func_L01_004BA800(void);

extern u8 *const D_L21_001DED9C_00336EF0;
__asm__(".extern D_L21_001DED9C_00336EF0, 16");
extern const s32 D_L21_001DEDD8_00336EF0;
extern u16 *D_L21_0021B860[];
extern u8 D_001A4C60[];
extern D_00336EF0 D_001CCFD0;
extern s32 D_00142668[];
extern s32 D_001A7430[];
extern u8 D_001426E0[];
typedef struct {
    u8 pad0[0x1DC];
    s16 f1DC;
    u8 pad1DE[0x25C4 - 0x1DE];
    s32 f25C4;
    u8 pad25C8[0x2850 - 0x25C8];
    s32 f2850;
} G_00336EF0;
extern G_00336EF0 D_001A4BE0;
extern s32 D_L21_001D6694;
extern s32 D_L21_001D6690;
extern s32 D_L21_001E0654;
__asm__(".extern D_L21_001E0654, 4");
extern f32 D_L21_001E0650;
__asm__(".extern D_L21_001E0650, 4");
extern f32 D_L21_001DE9B0;

/* Controller for a staged fight: it drives one class 0x1BC5 boss moby and a group of helpers
   through states 1 to 8 (waiting for the hero, attack phases, defeat) and handles phase music
   and dialogue. It also sets D_L21_001DE9B0 to 1000 while the hero is in a given cuboid, and
   otherwise restores its first value. */
void func_L21_00336EF0(u8 *moby) {
    V_00336EF0 *pvars;
    VT_00336EF0 *boss_funcs;
    u8 *boss;
    u8 *member;
    u16 *member_ref;
    s32 count;
    f32 f;

    if (func_L21_00337BB8(moby)) {
        return;
    }
    pvars = *(V_00336EF0 **)(moby + 0x68);
    boss = 0;
    boss_funcs = 0;
    if (moby[0x20] != 8) {
        boss = D_L21_001DED9C_00336EF0 + (pvars->f24 << 8);
        boss_funcs = func_L01_0043B568(0x1BC5, 0, 0x44);
        if (boss == 0) {
            return;
        }
        if (boss_funcs == 0) {
            return;
        }
        func_L21_00337BF0(moby);
    }

    switch (moby[0x20]) {
    case 1:
        if (pvars->f20 == -1) {
            break;
        }
        if (!func_00382380(D_001A4C60, pvars->f20, 0)) {
            break;
        }
        if ((D_001CCFD0.f3C != -1 ? D_001CCFD0.f3C : D_001CCFD0.f48) != pvars->fD8) {
            func_L01_0045F1E8(pvars->fD8, -1);
        }
        D_001A7430[0] = D_00142668[0];
        if (D_001426E0[0xD5] & 1) {
            func_L01_00459AF8();
        }
        if (pvars->f58 != -1) {
            for (member_ref = D_L21_0021B860[pvars->f58];
                 (pvars->f58 & 0xFF) != 0xFF && pvars->f58 <= D_L21_001DEDD8_00336EF0 && member_ref != 0 &&
                 ((s16)member_ref[-1] >= 0 || member_ref == D_L21_0021B860[pvars->f58]);) {
                member = D_L21_001DED9C_00336EF0 + ((*member_ref++ & 0x7FFF) << 8);
                if (member == 0) {
                    break;
                }
                *(u16 *)(member + 0x34) |= 2;
            }
            {
            u16 *q;
            u8 *e;
            q = D_L21_0021B860[pvars->f28];
            while ((pvars->f28 & 0xFF) != 0xFF && pvars->f28 <= D_L21_001DEDD8_00336EF0 && q != 0 &&
                   ((s16)q[-1] >= 0 || q == D_L21_0021B860[pvars->f28])) {
                e = D_L21_001DED9C_00336EF0 + ((*q & 0x7FFF) << 8);
                if (e == 0) {
                    break;
                }
                *(u8 **)(e + 0xB8) = moby;
                q++;
            }
            }
            *(u8 **)(boss + 0xB8) = moby;
            {
            u16 *q;
            u8 *e;
            q = D_L21_0021B860[pvars->f2C];
            while ((pvars->f2C & 0xFF) != 0xFF && pvars->f2C <= D_L21_001DEDD8_00336EF0 && q != 0 &&
                   ((s16)q[-1] >= 0 || q == D_L21_0021B860[pvars->f2C])) {
                e = D_L21_001DED9C_00336EF0 + ((*q & 0x7FFF) << 8);
                if (e == 0) {
                    break;
                }
                *(s32 *)(*(u8 **)(e + 0x68) + 0x58) = 1;
                q++;
            }
            }
        }
        func_L01_004450F0((s32)moby, 2, -1);
        break;
    case 2:
        if (func_L01_004561B8(moby)) {
            func_L21_00339088(moby);
            pvars->f78 = 100;
            boss_funcs->f14(boss, pvars->f2);
        }
        if (func_0038CB00(&pvars->f78)) {
            func_L21_00338150(moby);
            func_L21_003383A8(moby, pvars->f0);
            func_L21_00338638(moby, pvars->f1);
            func_L21_003387B0(moby);
            func_L21_00338B00(moby);
            if (func_L21_00338C20(moby)) {
                func_L01_004450F0((s32)moby, 3, -1);
            }
        }
        if (func_L21_003AA068(boss)) {
            func_L01_004450F0((s32)moby, 8, -1);
        }
        break;
    case 3:
        if (func_L01_004561B8(moby)) {
            func_L21_00339088(moby);
            pvars->f78 = (f32)func_00382498(0x2D, 0x37) * 50.0f;
            boss_funcs->f14(boss, pvars->f2);
        }
        if (boss_funcs->f30(boss)) {
            pvars->f19 = 0;
            func_L21_00338090(moby);
        } else if (boss_funcs->f40(boss)) {
            if (pvars->f19 < pvars->f3) {
                pvars->f19++;
                boss_funcs->f0(boss, 1);
            } else if (pvars->f19 % 2) {
                pvars->f19++;
                boss_funcs->f4(boss);
            } else {
                func_L21_00338150(moby);
            }
        }
        if (!func_L21_003AA090(boss)) {
            if (func_0038CB00(&pvars->f78) || func_L21_00338CC8(moby, &pvars->f2) ||
                ((s32 (*)(void *))func_L21_00338D38)(moby)) {
                func_L01_004450F0((s32)moby, 4, -1);
            }
        }
        if (func_L21_003AA068(boss)) {
            func_L01_004450F0((s32)moby, 8, -1);
        }
        break;
    case 4:
        if (func_L01_004561B8(moby)) {
            pvars->f7D = 0;
            func_L21_00339088(moby);
            boss_funcs->f14(boss, pvars->fA);
        }
        func_L21_00338150(moby);
        func_L21_003383A8(moby, pvars->f8);
        func_L21_00338638(moby, pvars->f9);
        func_L21_003387B0(moby);
        func_L21_00338B00(moby);
        if (func_L21_00338C20(moby)) {
            func_L01_004450F0((s32)moby, 5, -1);
        }
        if (func_L21_003AA068(boss)) {
            func_L01_004450F0((s32)moby, 8, -1);
        }
        break;
    case 5:
        if (func_L01_004561B8(moby)) {
            func_L21_00339088(moby);
            pvars->f78 = (f32)func_00382498(0x2D, 0x37) * 50.0f;
            moby[0xBC] = 1;
            boss_funcs->f14(boss, pvars->fA);
        }
        if (func_L01_004561B8(moby)) {
            pvars->f78 = func_00382498(0x2D, 0x37);
        }
        if (boss_funcs->f30(boss)) {
            pvars->f19 = 0;
            func_L21_00338090(moby);
        } else if (boss_funcs->f40(boss)) {
            count = func_L21_00338D60(moby, &pvars->fA);
            if (pvars->f19 < count) {
                pvars->f19++;
                boss_funcs->f0(boss, moby[0xBC]);
            } else if (pvars->f19 % 2) {
                pvars->f19++;
                boss_funcs->f4(boss);
            } else {
                moby[0xBC]++;
                if (moby[0xBC] >= 3) {
                    moby[0xBC] = 1;
                }
                func_L21_00338150(moby);
            }
        }
        if (func_0038CB00(&pvars->f78) || ((s32 (*)(void *))func_L21_00338D38)(moby)) {
            func_L01_004450F0((s32)moby, 6, -1);
        }
        if (!func_L21_003AA090(boss) && func_L21_00338CC8(moby, &pvars->fA)) {
            func_L01_004450F0((s32)moby, 7, -1);
        }
        if (func_L21_003AA068(boss)) {
            func_L01_004450F0((s32)moby, 8, -1);
        }
        break;
    case 6:
        if (func_L01_004561B8(moby)) {
            pvars->f7D = 0;
            func_L21_00339088(moby);
        }
        func_L21_003383A8(moby, pvars->f10);
        func_L21_00338638(moby, pvars->f11);
        func_L21_003387B0(moby);
        func_L21_00338B00(moby);
        if (!func_L21_003AA090(boss) && func_L21_00338CC8(moby, &pvars->fA)) {
            if (func_L21_00338C20(moby)) {
                func_L01_004450F0((s32)moby, 7, -1);
            } else {
                func_L21_00338150(moby);
            }
            break;
        }
        if (pvars->f7A == 0 || boss_funcs->f1C(boss) == 2) {
            if (boss_funcs->f30(boss)) {
                pvars->f18 = 0;
                func_L21_00338090(moby);
            } else if (boss_funcs->f40(boss)) {
                boss_funcs->f4(boss);
            }
        } else {
            func_L21_00338150(moby);
        }
        if (func_L21_00338C20(moby)) {
            func_L01_004450F0((s32)moby, 5, -1);
        }
        if (func_L21_003AA068(boss)) {
            func_L01_004450F0((s32)moby, 8, -1);
        }
        break;
    case 7:
        if (func_L01_004561B8(moby)) {
            func_L21_00339088(moby);
            moby[0xBC] = 0;
            pvars->f18 = 0;
            boss_funcs->f14(boss, pvars->f12);
        }
        if (func_L21_003AA068(boss)) {
            func_L01_004450F0((s32)moby, 8, -1);
        }
        count = boss_funcs->f1C(boss);
        if (count == 0) {
            pvars->f19 = 0;
            pvars->f7F = 0;
            func_L21_003381D8(moby);
            break;
        }
        if (count == 2) {
            func_L21_00338150(moby);
            break;
        }
        if (boss_funcs->f40(boss)) {
            count = func_L21_00338D60(moby, &pvars->f12);
            if (pvars->f19 < count) {
                pvars->f19 += boss_funcs->f0(boss, moby[0xBC]);
            } else if (pvars->f7F == 0) {
                pvars->f7F = boss_funcs->f0(boss, 3);
            } else {
                if (((s32 (*)(void *))func_L21_00338D38)(moby)) {
                    boss_funcs->f4(boss);
                }
                moby[0xBC]++;
                if (pvars->f18 < moby[0xBC]) {
                    moby[0xBC] = 0;
                }
                pvars->f18++;
                if (pvars->f18 >= 3) {
                    pvars->f18 = 0;
                }
                func_L21_00338150(moby);
            }
        }
        break;
    case 8:
        if (func_L01_004561B8(moby)) {
            pvars->f78 = 50;
            moby[0xBC] = 0;
        }
        if (moby[0xBC] == 0) {
            if (func_0038CB00(&pvars->f78) && moby[0x95] == 0 &&
                D_001A4BE0.f2850 > 0 && D_001A4BE0.f25C4 != 0x79) {
                moby[0xBC] = 1;
                D_001A4BE0.f1DC = 150;
                func_L01_00456230(D_L21_001DED9C_00336EF0 + (pvars->f5C << 8), 1);
                func_003A1C28();
            }
        } else if (D_L21_001D6694 != 2 && D_L21_001D6690 != 2 && !func_L01_004BA800()) {
            if (pvars->f58 != -1) {
                for (member_ref = D_L21_0021B860[pvars->f58];
                     (pvars->f58 & 0xFF) != 0xFF && pvars->f58 <= D_L21_001DEDD8_00336EF0 && member_ref != 0 &&
                     ((s16)member_ref[-1] >= 0 || member_ref == D_L21_0021B860[pvars->f58]);) {
                    member = D_L21_001DED9C_00336EF0 + ((*member_ref++ & 0x7FFF) << 8);
                    if (member == 0) {
                        break;
                    }
                    *(u16 *)(member + 0x34) &= ~2;
                }
            }
            count = 1;
            do {
                D_001426E0[0x2D] = count;
            } while (0);
            func_0039EF28();
            if ((D_001CCFD0.f3C != -1 ? D_001CCFD0.f3C : D_001CCFD0.f48) != pvars->fD4) {
                func_L01_0045F1E8(pvars->fD4, -1);
            }
        }
        break;
    }

    switch (moby[0x95]) {
    case 1:
        if (func_L01_004561E0(moby)) {
            pvars->f1A = 250;
        } else if (func_0038CB00(&pvars->f1A)) {
            func_L01_00445170(moby, 0);
        }
        if (D_001CCFD0.f6C == 0 && D_001CCFD0.f24 == -1 && D_001CCFD0.f94 == 0) {
            func_003A2B68(pvars->fCC + 2000, (s32)boss);
        }
        if (D_001CCFD0.f76 == 0 && D_001CCFD0.f9E == 3 && D_001CCFD0.f98 < 7000) {
            func_003A1798();
            func_L01_00445170(moby, 2);
        }
        break;
    case 2:
        if (func_L01_004561E0(moby)) {
            pvars->f1A = 500;
        }
        if ((D_001CCFD0.f6C == 0 && D_001CCFD0.f24 == -1 && D_001CCFD0.f94 == 0) ||
            func_0038CB00(&pvars->f1A)) {
            func_L01_00445170(moby, 0);
        }
        break;
    }

    func_L01_003B0F18(moby);
    if (D_L21_001E0654 == 0) {
        D_L21_001E0654 = 1;
        D_L21_001E0650 = D_L21_001DE9B0;
    }
    if (pvars->fD0 == -1 || !func_00382380(D_001A4C60, pvars->fD0, 0)) {
        f = D_L21_001E0650;
    } else {
        f = 1000.0f;
    }
    D_L21_001DE9B0 = f;
}
/* localdecomp:end func_L21_00336EF0 */
