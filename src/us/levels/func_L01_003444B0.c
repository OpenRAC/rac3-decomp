/* NTSC-U counterpart of func_L01_00344D68 (src/levels/shared/L01_00344C70.c). */
#include "common.h"
#include "vu0.h"
#include "structs/weapon.h"

/* localdecomp:start func_L01_003444B0 */
extern u8 D_001425C0[];
extern u8 D_001439F4[];
typedef struct {
    u8 p0[0x6F0];
    u8 f6F0;
    u8 p6F1[0x4E7];
    s32 fBD8;
    u8 pBDC[0x634];
    s32 f1210;
    u8 p1214[0x10];
    s32 f1224;
    u8 p1228[0x208];
    s32 f1430;
    u8 p1434[0x27C];
    s32 f16B0;
    u8 p16B4[0xF0C];
    void *f25C0;
    s32 f25C4;
    u8 p25C8[0x1D];
    u8 f25E5;
    u8 p25E6[0x3];
    u8 f25E9;
    u8 p25EA[0x3];
    u8 f25ED;
    u8 p25EE[0x286];
    s16 f2874;
    u8 p2876[0x46];
    s32 f28BC;
} GS_4BE0;
extern GS_4BE0 D_001A4BE0;
typedef struct { u8 p0[0x144]; u16 f144; u8 p146[0xF2E]; u16 f1074; } GS_7E18;
extern GS_7E18 D_001A7E18;
extern void *D_001D52FC;
extern u8 D_001A30B0[];
extern u8 D_L01_001F1BD0_003444B0[];
extern u8 D_L01_002B2970_003444B0[];
extern void func_L01_00345D00(s32);
__asm__(".extern D_L01_001DD2E8_003444B0, 4");
__asm__(".extern D_L01_001DD2EC_003444B0, 4");
__asm__(".extern D_L01_001DD2F0_003444B0, 4");
__asm__(".extern D_L01_001DD2F4_003444B0, 4");
__asm__(".extern D_L01_001DD2F8_003444B0, 4");
__asm__(".extern D_L01_001DD2FC_003444B0, 1");
extern s32 D_L01_001D6694_003444B0;
extern s32 D_L01_001D7B88_003444B0;
extern f32 D_L01_001DD2E8_003444B0;
extern f32 D_L01_001DD2EC_003444B0;
extern f32 D_L01_001DD2F0_003444B0;
extern f32 D_L01_001DD2F4_003444B0;
extern f32 D_L01_001DD2F8_003444B0;
extern u8 D_L01_001DD2FC_003444B0;
extern f32 D_L01_001DF720_003444B0;
extern u8 D_L01_001DF728_003444B0;
extern f32 D_L01_001DF730_003444B0;
extern u8 D_L01_001DF738_003444B0;
extern u8 D_L01_001DFBC0_003444B0;
typedef struct { u8 p[8]; f32 f8; } TS8_344D68;
typedef struct { f32 f0; } TF_344D68;
typedef struct { u8 p[0x10]; s32 f10; } TI10_344D68;
extern f32 D_L01_001E1A80_003444B0;
extern f32 D_L01_001E1A7C_003444B0[2];
extern u8 D_L01_001E2AC0_003444B0[];
extern u8 D_L01_001E76B0_003444B0[];
extern struct WeaponRow D_L01_002C5640_003444B0[];
extern void *D_L01_001EAA98_003444B0[];

extern f32 *func_0037E0B8(void *);
extern void func_0037E568(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_00388398(void *);
extern int func_003883C8(char *);
extern s32 func_00388468(void *, s32);
extern void func_00388830(void *, void *, f32);
extern f32 func_00388A28(f32, f32);
extern void func_0039FB08(s32);
extern s32 func_0039FE80(s32, s32, void *);
extern void func_003BDA38(s32 a, s32 b, void *c);
extern void func_003BE4F0(void *, s32, s32, s32);
extern s32 func_003BF5E0(void *);
extern s32 func_003CE740(void *, void *, s32, s32, void *);
extern void func_L01_00345350(void *);
extern void func_L01_003477F0(s32);
extern s32 func_L01_003F0118(void *, void *);
extern void func_L01_003F0338(s32, s32);
extern void func_L01_003F4D78(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void func_L01_00402768(void (*)(s32), void *);
extern s32 func_L01_0040BB20(void *);
extern s32 func_L01_00418260();
extern s32 func_L01_004182B8();
extern s32 func_L01_00419718(s32, s32);
extern s32 func_L01_00421DE0(f32, f32, void *, s32);
extern s32 func_L01_00421FE0(s32);
extern s32 func_L01_00441E00(void *, s32, s32, s32, s32);
extern s32 func_L01_00453FC0(void *, s32, s32 *);
extern u8 *func_L01_00454120(void *);
extern char *func_L01_00454190(s32, s32);
extern void *func_L01_004541C0(s16, s32);
extern s32 func_L01_004AD960(s32);
extern s32 func_L01_004B6C68();
extern void func_L01_004E6A08(s32 i);
extern s32 func_L01_004FC518_003444B0(s32, s32);
extern s32 func_L01_0050D8F8(s32, s32);
extern s32 func_L01_0050DA08(s32);
void func_L01_003444B0(void *arg0) {
    s32 ix;
    u8 *pp;
    vu0_v4 sp0;
    vu0_v4 sp10;
    vu0_v4 sp20;
    s32 sp30;
    u8 *temp_v0_4;
    u8 *var_s0;
    f32 *temp_s1;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f3;
    f32 var_f0_2;
    f32 var_f2;
    s32 temp_v0_2;
    s16 temp_v1_3;
    s32 temp_a0_10;
    s32 temp_a0_11;
    s32 temp_a0_12;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_5;
    s32 temp_a0_9;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_v0_3;
    s32 temp_v0_7;
    s32 temp_v0_9;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 var_s0_2;
    s32 var_v1;
    u8 temp_a0;
    u8 temp_v1_4;
    void *temp_a0_4;
    void *temp_a0_6;
    void *temp_a0_7;
    void *temp_a0_8;
    void *temp_s0;
    void *temp_s2;
    void *temp_s4;
    void *temp_v0;
    void *temp_v0_8;

    temp_s2 = (*(void **)((u8 *)(arg0) + (0x68)));
    if ((u8) D_L01_002C5640_003444B0[D_001425C0[0x6F]].level >= 2U) {
        D_L01_001E1A7C_003444B0[1] = 0.17453292f;
    } else {
        D_L01_001E1A7C_003444B0[1] = 0.34906584f;
    }
    if (D_001A7E18.f144 == 0) {
        if ((D_L01_002C5640_003444B0[D_001425C0[0x6F]].level == 0) && (D_001A4BE0.f16B0 == 0)) {
            func_L01_00419718(0xB78, 0x1B);
        }
    }
    if (D_001A7E18.f1074 == 0) {
        if (D_L01_002C5640_003444B0[D_001425C0[0x6F]].level == 0) {
            if (D_001A4BE0.f16B0 > 0) {
                func_L01_00419718(0x186F, 0x15F);
            }
        }
    }
    temp_a0 = D_L01_002C5640_003444B0[D_001425C0[0x6F]].level;
    if (temp_a0 == 1) {
        (*(s16 *)((u8 *)(arg0) + (0x7C))) = (s16) temp_a0;
    } else if (temp_a0 == 2) {
        (*(s16 *)((u8 *)(arg0) + (0x7C))) = 3;
    } else if (temp_a0 >= 3) {
        (*(s16 *)((u8 *)(arg0) + (0x7C))) = 7;
    }
    if (((*(u8 *)((u8 *)(arg0) + (0x42))) == (*(u8 *)((u8 *)(arg0) + (0x43)))) && ((*(u8 *)((u8 *)(arg0) + (0x60))) & 2)) {
        func_L01_00441E00(arg0, 1, 0, 2, 0);
    }
    if (D_001A4BE0.f1224 == 3) {
        if ((*(u8 *)((u8 *)(arg0) + (0x20))) != 0) {
            ((TF_344D68 *)&D_L01_001DF728_003444B0)->f0 = (f32) (*(f32 *)&D_L01_001DD2E8_003444B0);
            ((TF_344D68 *)&D_L01_001DF730_003444B0)->f0 = (f32) (*(f32 *)&D_L01_001DD2EC_003444B0);
            ((TF_344D68 *)&D_L01_001DF738_003444B0)->f0 = (f32) (*(f32 *)&D_L01_001DD2F0_003444B0);
            (((TF_344D68 *)&D_L01_001DF720_003444B0)->f0) = (f32) (*(f32 *)&D_L01_001DD2F4_003444B0);
            func_0037E568(0, 0, 3, 1.1100293f, 0.005f, 0.2f, 0.0f);
            temp_a0_12 = (*(s32 *)((u8 *)(temp_s2) + (0x10)));
            if (temp_a0_12 >= 0) {
                func_L01_00421FE0(temp_a0_12);
            }
            (*(s32 *)((u8 *)(temp_s2) + (0x10))) = -1;
            (*(s32 *)&D_L01_001D7B88_003444B0) = 0xE0;
            func_L01_004AD960(1);
        }
    } else if ((D_001A4BE0.f25C4 == 0x74) || ((*(s32 *)&D_L01_001D6694_003444B0) != 0) || (func_L01_004B6C68() != 0)) {
            if ((*(u8 *)((u8 *)(arg0) + (0x20))) != 4) {
                (*(u8 *)((u8 *)(arg0) + (0x20))) = 4U;
                temp_a0_11 = (*(s32 *)((u8 *)(temp_s2) + (0x10)));
                if (temp_a0_11 >= 0) {
                    func_L01_00421FE0(temp_a0_11);
                }
                ((TI10_344D68 *)temp_s2)->f10 = -1;
                ((TF_344D68 *)&D_L01_001DF728_003444B0)->f0 = (*(f32 *)&D_L01_001DD2E8_003444B0);
                ((TF_344D68 *)&D_L01_001DF730_003444B0)->f0 = (f32) (*(f32 *)&D_L01_001DD2EC_003444B0);
                ((TF_344D68 *)&D_L01_001DF738_003444B0)->f0 = (f32) (*(f32 *)&D_L01_001DD2F0_003444B0);
                (((TF_344D68 *)&D_L01_001DF720_003444B0)->f0) = (f32) (*(f32 *)&D_L01_001DD2F4_003444B0);
                func_0037E568(0, 0, 3, 1.1100293f, 0.005f, 0.2f, 0.0f);
                func_L01_004AD960(1);
            }
    } else {
                if ((*(u8 *)((u8 *)(arg0) + (0x20))) == 4) {
                    (*(u8 *)((u8 *)(arg0) + (0x20))) = 0U;
                }
                sp0 = *(vu0_v4 *)((u8 *)arg0 + 0x10);
                temp_v1 = D_001A4BE0.f25C4;
                if (((temp_v1 == 1) || (temp_v1 == 0x1D)) && (D_001A4BE0.f25E5 != 0)) {
                    func_L01_00418260();
                    (*(u8 *)&D_L01_001DD2FC_003444B0) = 1U;
                } else if ((*(u8 *)&D_L01_001DD2FC_003444B0) != 0) {
                    func_L01_004182B8();
                    (*(u8 *)&D_L01_001DD2FC_003444B0) = 0U;
                }
                temp_v1_2 = D_001A4BE0.f25C4;
                if (((temp_v1_2 == 1) || (temp_v1_2 == 0x1D)) && (D_001A4BE0.f25E5 != 0) && ((*(u8 *)((u8 *)(arg0) + (0x20))) != 0)) {
                    (*(s8 *)((u8 *)(arg0) + (0x31))) = 0;
                    (*(u16 *)((u8 *)(arg0) + (0x34))) = (u16) ((*(u16 *)((u8 *)(arg0) + (0x34))) | 1);
                    func_L01_00402768(func_L01_00345D00, arg0);
                    *(s32 *)((u8 *)&D_L01_001DFBC0_003444B0 + 0x1F8) = 1;
                    if ((*(s32 *)&D_L01_001DFBC0_003444B0 & 4) && ((*(void **)((u8 *)(temp_s2) + (0x2C))) = 0, (*(s16 *)((u8 *)(temp_s2) + (0x28))) = 0, func_00388830(&sp10, pp = (u8 *)D_L01_001E2AC0_003444B0 + 0x380, 128.0f), vec_add_ab(&sp10, &sp10, D_L01_001E2AC0_003444B0), (func_003CE740(D_L01_001E2AC0_003444B0, &sp10, 0x10, (s32)D_001A4BE0.f25C0, 0) != 0))) {
                        temp_s0 = D_L01_001EAA98_003444B0[0];
                        if ((temp_s0 != 0) && ((*(u8 *)((u8 *)(temp_s0) + (0x31))) != 0)) {
                            temp_s1 = func_0037E0B8(temp_s0);
                            if (func_003BF5E0(temp_s0) == 0) {
                                if ((temp_s1 != 0) && (*temp_s1 > 0.0f)) {
                                    temp_v0 = (*(void **)((u8 *)(temp_s0) + (0x24)));
                                    if (temp_v0 != 0) {
                                        if ((*(u8 *)((u8 *)(temp_v0) + (0x46))) == 5) {
                                            temp_v1_3 = (*(s16 *)((u8 *)(temp_s0) + (0xAA)));
                                            if (temp_v1_3 != 0x19C0) {
                                                if (temp_v1_3 != 0x1AE6) {
                                                    goto block_62;
                                                }
                                            }
                                        }
                                    }
                                }
                            } else {
block_62:
                                (*(s16 *)((u8 *)(temp_s2) + (0x28))) = 1;
                                (*(void **)((u8 *)(temp_s2) + (0x2C))) = temp_s0;
                            }
                        }
                    }
                    if ((D_001A4BE0.f28BC == 0) && ((*(s16 *)((u8 *)(temp_s2) + (0x28))) != 0)) {
                        temp_v0_2 = (*(u16 *)((u8 *)(temp_s2) + (0x2A))) + 1;
                        (*(u16 *)((u8 *)(temp_s2) + (0x2A))) = (u16) temp_v0_2;
                        if ((s16) temp_v0_2 >= 0x1f) {
                            (*(u16 *)((u8 *)(temp_s2) + (0x2A))) = 0U;
                        }
                        if (((*(f32 *)((u8 *)(temp_s2) + (4))) <= 0.0f) && (func_L01_0050DA08(-1) != 0) && ((s16) (*(u16 *)((u8 *)(temp_s2) + (0x2A))) >= 0x10)) {
                            func_L01_003F4D78(0, arg0, 0x200000FF, 0, 0x20, -1, 4, 0.8f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
                        }
                    }
                } else {
                    *(s32 *)((u8 *)&D_L01_001DFBC0_003444B0 + 0x1F8) = 0;
                }
                temp_v1_4 = (*(u8 *)((u8 *)(arg0) + (0x20)));
                switch (temp_v1_4) {                /* switch 2; irregular */
                case 0:                             /* switch 2 */
                    (*(s16 *)((u8 *)(temp_s2) + (0))) = 0;
                    (*(f32 *)((u8 *)(temp_s2) + (4))) = 0.36666667f;
                    (*(u8 *)((u8 *)(arg0) + (0x20))) = 3U;
                    temp_f0 = 2.0f * func_00388A28(1.0f, *(f32 *)D_L01_001E76B0_003444B0);
                    ((TS8_344D68 *)temp_s2)->f8 = temp_f0;
                    (*(f32 *)&D_L01_001DD2E8_003444B0) = (f32) ((TF_344D68 *)&D_L01_001DF728_003444B0)->f0;
                    (*(f32 *)&D_L01_001DD2EC_003444B0) = (f32) ((TF_344D68 *)&D_L01_001DF730_003444B0)->f0;
                    (*(f32 *)&D_L01_001DD2F0_003444B0) = (f32) ((TF_344D68 *)&D_L01_001DF738_003444B0)->f0;
                    (*(f32 *)&D_L01_001DD2F8_003444B0) = (f32) (temp_f0 + ((D_L01_001E1A80_003444B0 - temp_f0) * 0.25f));
                    (*(f32 *)&D_L01_001DD2F4_003444B0) = (f32) ((TF_344D68 *)&D_L01_001DF720_003444B0)->f0;
                    (*(s32 *)((u8 *)(temp_s2) + (0x14))) = 0;
                    (*(s16 *)((u8 *)(temp_s2) + (0x28))) = 0;
                    (*(u16 *)((u8 *)(temp_s2) + (0x2A))) = 0U;
                    (*(void **)((u8 *)(temp_s2) + (0x2C))) = 0;
                    (*(s32 *)((u8 *)(temp_s2) + (0x10))) = -1;
                    temp_v0_3 = func_L01_00453FC0(arg0, 0, &sp30);
                    (*(s32 *)((u8 *)(temp_s2) + (0x18))) = temp_v0_3;
                    if (sp30 == 0) {
                        var_s0 = (u8 *)func_L01_00454190((*(s16 *)((u8 *)(arg0) + (0xAA))), temp_v0_3);
                        (*(u8 **)((u8 *)(temp_s2) + (0x20))) = var_s0;
                        temp_v0_4 = var_s0;
                        temp_s4 = func_L01_004541C0((*(s16 *)((u8 *)(arg0) + (0xAA))), (*(s32 *)((u8 *)(temp_s2) + (0x18))));
                        var_s0 = func_L01_00454120(temp_v0_4 + 0xC);
                        for (var_v1 = 0; var_v1 < 3; var_v1++) {
                            ((u8 **)temp_v0_4)[var_v1] = var_s0;
                            var_s0 += 0xF00;
                        }
                        var_s0 = func_L01_00454120(var_s0);
                        (*(s32 *)((u8 *)(temp_s4) + (0))) = (s32) (var_s0 - temp_v0_4);
                        func_00388468(var_s0, 0x120);
                        var_s0 = func_L01_00454120(var_s0 + 0x120);
                        (*(s32 *)((u8 *)(temp_s4) + (4))) = (s32) (var_s0 - temp_v0_4);
                        func_00388468(var_s0, 0x1E00);
                    }
                    temp_a0_2 = (*(s32 *)((u8 *)(temp_s2) + (0x18)));
                    if (temp_a0_2 >= 0) {
                        func_L01_003477F0(temp_a0_2);
                    }
                    break;
                case 1:                             /* switch 2 */
                    if (D_001A4BE0.f25C4 != 1) {
                        goto block_90;
                    }
                    func_L01_004FC518_003444B0(0x1D, 1);
                    if (D_001A4BE0.f25C4 != 1) {
block_90:
                        if (D_001A4BE0.f25C4 == 0x1D) {
                            goto block_92;
                        }
                    } else {
block_92:
                        if (D_001A4BE0.f25E5 != 0) {
                            if ((*(s16 *)((u8 *)(temp_s2) + (0))) == 0) {
                                (*(s32 *)&D_L01_001D7B88_003444B0) = 0;
                            }
                            (*(s16 *)((u8 *)(temp_s2) + (0))) = 1;
                        }
                    }
                    temp_v0_7 = D_001A4BE0.f1430;
                    if (temp_v0_7 != 0) {
                        D_001A4BE0.fBD8 = temp_v0_7;
                    }
                    temp_v1_5 = D_001A4BE0.f25C4;
                    if (((temp_v1_5 == 1) || (temp_v1_5 == 0x1D)) && (D_001A4BE0.f25E5 != 0)) {
                        if (D_001439F4[0] != 0) {
                            temp_v0_8 = D_001D52FC;
                            var_f0_2 = (*(f32 *)((u8 *)(temp_v0_8) + (0x10C)));
                            goto block_104;
                        }
                        temp_v0_8 = D_001D52FC;
                        var_f2 = (*(f32 *)((u8 *)(temp_v0_8) + (0x134)));
                        var_f0_2 = (*(f32 *)((u8 *)(temp_v0_8) + (0x13C)));
                        if (var_f2 < var_f0_2) {
block_104:
                            var_f2 = -var_f0_2;
                        }
                        if (var_f2 > 0.0f) {
                            if ((*(f32 *)&D_L01_001DD2F8_003444B0) > D_L01_001E1A7C_003444B0[1]) {
                                temp_a0_3 = (*(s32 *)((u8 *)(temp_s2) + (0x30)));
                                if ((temp_a0_3 == -1) || (temp_a0_4 = (temp_a0_3 << 7) + D_001A30B0, (*(void **)((u8 *)temp_a0_4 + 0xDC) != arg0)) || ((*(u8 *)((u8 *)(temp_a0_4) + (0xD0))) == 0)) {
                                    (*(s32 *)((u8 *)(temp_s2) + (0x30))) = func_0039FE80(2, 4, arg0);
                                }
                                (*(f32 *)&D_L01_001DD2F8_003444B0) = (f32) ((*(f32 *)&D_L01_001DD2F8_003444B0) - 0.01f);
                            } else {
                                goto block_113;
                            }
                        } else {
block_113:
                            if ((var_f2 < 0.0f) && ((*(f32 *)&D_L01_001DD2F8_003444B0) < (*(f32 *)((u8 *)(temp_s2) + (8))))) {
                                temp_a0_5 = (*(s32 *)((u8 *)(temp_s2) + (0x30)));
                                if ((temp_a0_5 == -1) || (temp_a0_6 = (temp_a0_5 << 7) + D_001A30B0, (*(void **)((u8 *)temp_a0_6 + 0xDC) != arg0)) || ((*(u8 *)((u8 *)(temp_a0_6) + (0xD0))) == 0)) {
                                    (*(s32 *)((u8 *)(temp_s2) + (0x30))) = func_0039FE80(3, 4, arg0);
                                }
                                (*(f32 *)&D_L01_001DD2F8_003444B0) = (f32) ((*(f32 *)&D_L01_001DD2F8_003444B0) + 0.01f);
                            } else {
                                temp_a1 = (*(s32 *)((u8 *)(temp_s2) + (0x30)));
                                if (temp_a1 != -1) {
                                    temp_a0_7 = (temp_a1 << 7) + D_001A30B0;
                                    if (((*(void **)((u8 *)temp_a0_7 + 0xDC)) == arg0) && ((*(u8 *)((u8 *)(temp_a0_7) + (0xD0))) != 0)) {
                                        func_0039FB08(temp_a1);
                                    }
                                }
                                (*(s32 *)((u8 *)(temp_s2) + (0x30))) = -1;
                            }
                        }
                        temp_f1 = (*(f32 *)&D_L01_001DD2F8_003444B0);
                        if ((*(f32 *)((u8 *)(temp_s2) + (8))) < temp_f1) {
                            (*(f32 *)&D_L01_001DD2F8_003444B0) = (*(f32 *)((u8 *)(temp_s2) + (8)));
                        } else if (temp_f1 < D_L01_001E1A7C_003444B0[1]) {
                            (*(f32 *)&D_L01_001DD2F8_003444B0) = D_L01_001E1A7C_003444B0[1];
                        }
                        func_0037E568(0, 0, 3, (*(f32 *)&D_L01_001DD2F8_003444B0), 0.02f, 0.2f, 0.0f);
                        func_L01_004AD960(0);
                    } else {
                        if ((*(s16 *)((u8 *)(temp_s2) + (0))) != 0) {
                            temp_f1_2 = (*(f32 *)((u8 *)(temp_s2) + (8)));
                            (*(f32 *)&D_L01_001DD2F8_003444B0) = (f32) (temp_f1_2 + ((D_L01_001E1A7C_003444B0[1] - temp_f1_2) * 0.25f));
                            func_0037E568(0, 0, 3, temp_f1_2, 0.005f, 0.2f, 0.0f);
                            (*(s16 *)((u8 *)(temp_s2) + (0))) = 0;
                            *(s32 *)&D_L01_001D7B88_003444B0 = 0xE0;
                            func_L01_004AD960(1);
                        }
                        temp_a1_2 = (*(s32 *)((u8 *)(temp_s2) + (0x30)));
                        if (temp_a1_2 != -1) {
                            temp_a0_8 = (temp_a1_2 << 7) + D_001A30B0;
                            if (((*(void **)((u8 *)temp_a0_8 + 0xDC)) == arg0) && ((*(u8 *)((u8 *)(temp_a0_8) + (0xD0))) != 0)) {
                                func_0039FB08(temp_a1_2);
                            }
                        }
                        (*(s32 *)((u8 *)(temp_s2) + (0x30))) = -1;
                    }
                    temp_f1_3 = D_L01_001E1A7C_003444B0[1];
                    var_s0_2 = 1;
                    temp_f3 = ((*(f32 *)&D_L01_001DD2F8_003444B0) - temp_f1_3) / ((*(f32 *)((u8 *)(temp_s2) + (8))) - temp_f1_3);
                    temp_v1_6 = D_001A4BE0.f25C4;
                    ((TF_344D68 *)&D_L01_001DF728_003444B0)->f0 = (f32) ((((*(f32 *)&D_L01_001DD2E8_003444B0) - 0.03f) * temp_f3) + 0.03f);
                    (((TF_344D68 *)&D_L01_001DF730_003444B0)->f0) = (f32) ((((*(f32 *)&D_L01_001DD2EC_003444B0) - 0.4f) * temp_f3) + 0.4f);
                    ((TF_344D68 *)&D_L01_001DF720_003444B0)->f0 = (f32) ((((*(f32 *)&D_L01_001DD2F4_003444B0) - 0.010471975f) * temp_f3) + 0.010471975f);
                    if (((temp_v1_6 == 1) || (temp_v1_6 == 0x1D)) && (D_001A4BE0.f25E5 != 0)) {
                        if (func_00388398((void *)&D_001A4BE0.f28BC) == 0) {
                            var_s0_2 = 0;
                        }
                    } else {
                        D_001A4BE0.f28BC = 0x28;
                    }
                    if ((D_001A4BE0.f25ED == 0) && ((*(s32 *)((u8 *)(D_001D52FC) + (0x1A4))) & D_001A4BE0.f1210) && (var_s0_2 != 0)) {
                        if (func_L01_0050D8F8(-1, 1) != 0) {
                            func_L01_004E6A08(-1);
                            (*(s32 *)((u8 *)(temp_s2) + (0x1C))) = func_L01_003F0118(D_L01_002B2970_003444B0, 0);
                            (*(s16 *)((u8 *)(temp_s2) + (2))) = 2;
                            (*(u8 *)((u8 *)(arg0) + (0x20))) = 2U;
                            func_003BE4F0(arg0, 2, 0, 0);
                        } else {
                            func_0039FE80(1, 0, arg0);
                        }
                        if (!((*(s32 *)((u8 *)(D_001D52FC) + (0x1A0))) & D_001A4BE0.f1210) || (func_L01_0050DA08(-1) == 0) || (D_001A4BE0.f25E9 == 0)) {
                            temp_a0_9 = (*(s32 *)((u8 *)(temp_s2) + (0x1C)));
                            if (temp_a0_9 >= 0) {
                                func_L01_003F0338(temp_a0_9, 0);
                                (*(s32 *)((u8 *)(temp_s2) + (0x1C))) = -1;
                            }
                        }
                    }
                    break;
                case 2:                             /* switch 2 */
                    temp_v0_9 = D_001A4BE0.f1430;
                    if (temp_v0_9 != 0) {
                        D_001A4BE0.fBD8 = temp_v0_9;
                    }
                    if ((func_003883C8(temp_s2 + 2) != 0) || ((*(s16 *)((u8 *)(temp_s2) + (0))) != 0)) {
                        func_0039FE80(0, 0, arg0);
                        func_L01_00345350(arg0);
                        *(f32 *)((u8 *)temp_s2 + 4) = 1.0f / ((struct WeaponRow *)((u8 *)D_L01_002C5640_003444B0 + D_001425C0[0x6F] * 0xF0))->shots_per_second;
                        (*(u8 *)((u8 *)(arg0) + (0x20))) = 3U;
                    }
                    break;
                case 3:                             /* switch 2 */
                    if (func_L01_0040BB20(temp_s2 + 4) != 0) {
                        (*(u8 *)((u8 *)(arg0) + (0x20))) = 1U;
                    }
                    break;
                }
                if ((*(s32 *)((u8 *)(temp_s2) + (0x14))) != 0) {
                    if (func_00388398(temp_s2 + 0x14) != 0) {
                        temp_a0_10 = (*(s32 *)((u8 *)(temp_s2) + (0x10)));
                        if (temp_a0_10 >= 0) {
                            func_L01_00421FE0(temp_a0_10);
                        }
                        (*(s32 *)((u8 *)(temp_s2) + (0x10))) = -1;
                    } else {
                        if ((*(s32 *)((u8 *)(temp_s2) + (0x10))) == -1) {
                            (*(s32 *)((u8 *)(temp_s2) + (0x10))) = func_L01_00421DE0(10.0f, 0.0f, arg0 + 0x10, 0xFF0000FF);
                        }
                        if ((*(s32 *)((u8 *)(temp_s2) + (0x10))) >= 0) {
                            if (D_001A4BE0.f2874 == 1) {
                                func_003BDA38((s32)arg0, 1, &sp10);
                                func_00388830(&sp20, arg0 + 0xD0, -1.5f);
                            } else {
                                func_003BDA38((s32)arg0, 1, &sp10);
                                func_00388830(&sp20, (void *)&D_001A4BE0.f6F0, 1.5f);
                            }
                            vec_add_ab(D_L01_001F1BD0_003444B0 + ((*(s32 *)((u8 *)(temp_s2) + (0x10))) << 5), &sp10, &sp20);
                            {
                                u8 *eb = D_L01_001F1BD0_003444B0 - 0x10;
                                *(f32 *)(eb + ((*(s32 *)((u8 *)(temp_s2) + (0x10))) << 5) + 0x1C) = 10.0f;
                                temp_f0_2 = (f32) (*(s32 *)((u8 *)(temp_s2) + (0x14))) / 30.0f;
                                *(f32 *)(eb + ((*(s32 *)((u8 *)(temp_s2) + (0x10))) << 5)) = temp_f0_2;
                                *(f32 *)(eb + ((*(s32 *)((u8 *)(temp_s2) + (0x10))) << 5) + 4) = temp_f0_2 * 0.7f;
                                ix = (*(s32 *)((u8 *)(temp_s2) + (0x10)));
                                *(s32 *)(eb + (ix << 5) + 8) = 0;
                            }
                        }
                    }
                }
    }
}
/* localdecomp:end func_L01_003444B0 */
