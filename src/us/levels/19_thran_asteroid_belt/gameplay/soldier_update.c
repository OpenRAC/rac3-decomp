/* NTSC-U counterpart of func_L19_003AFCB0 (src/levels/19_thran_asteroid_belt/L19_003AFB40.c). */
#include "common.h"

/* localdecomp:start func_L19_003AE060 */
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
extern f32 func_00388800(void *, void *);
extern f32 func_00388A28(f32, f32);
extern int func_L01_00452EC8(u8 *);
extern int func_L01_00452EF0(void *a0);
extern s32 func_0037E1D8(s32);
extern s32 func_003883C8(void *);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern s32 func_L01_00452F60(void *);
extern void func_003886E8(f32 *, void *, f32);
extern void func_003BD360(void *p);
extern void func_003BDA38(u8 *a0, s32 a1, u8 *a2);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void func_003C26C8(void *);
extern void func_L01_00407180(u8 *, u8 *, u8 *, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00452F40(u8 *, s32);
extern void func_L01_00455E98(u8 *, u8 *, u8 *);
extern void func_L01_00458A70(u8 *a0, f32 a, f32 b, f32 c, f32 d);
extern void func_L01_00458E48(void *, void *, s32, s32);
extern void func_L01_004A6DF8(void *, s32);
extern void func_L03_0042FC00(s32, s32);
f32 *func_0037E0B8(void *);                         /* extern */
f32 func_L01_00436500(void *);                  /* extern */
void func_L01_00441FB8(void *, s32, s32);    /* extern */
void func_L01_00442038(void *, s32);         /* extern */
void func_L01_00443648(void *, void *, s32, s32, s32, s32, f32, f32, f32);
void func_L01_004455F0(void *, f32, void *, s32, f32, f32, f32); /* extern */
s32 func_L01_00451078(void *, void *);              /* extern */
void func_L01_00455C88(void *, void *, s32, s32); /* extern */
s32 func_L01_00457440(void *, void *);          /* extern */
s32 func_L01_00458AE0(void *, s32);                 /* extern */
s32 func_L05_00354C10(void *);                      /* extern */
void func_L05_00354FE0(void *);                  /* extern */
s32 func_L19_003ADE18(void *, void *);              /* extern */
s32 func_L19_003ADE38(void *);                  /* extern */
s32 func_L19_003AFE10(void *);                  /* extern */
s32 func_L19_003B0198(void *);                      /* extern */
s32 func_L19_003B0508(void *);                  /* extern */
s32 func_L19_003B0608(void *, f32);             /* extern */
s32 func_L19_003B06E8(void *);                  /* extern */
s32 func_L19_003B08B0(void *);                      /* extern */
s32 func_L19_003B0AB8(void *);                  /* extern */
s32 func_L19_003B0BF0(void *);                      /* extern */
extern u8 *D_L19_001DF34C;
extern u8 *D_L19_001DF71C;
extern s32 D_L19_001DF758;
extern u8 *D_001A73E8[];
extern u8 *D_L19_001DF800;
extern u8 *D_L19_001E8E58[];
extern s32 D_L19_0021C260[];
extern s32 *D_L19_0021D500[];



static __inline__ void aim_L19(u8 *a0, u8 *p, f32 c1, f32 c2) {
    func_L01_004455F0(a0 + 0xF8, func_00388A28(*(f32 *)(p + 0x220) - *(f32 *)(a0 + 0x10), *(f32 *)(p + 0x224) - *(f32 *)(a0 + 0x14)), p + 0x390, 0, c1, c2, 0.418879062f);
}

typedef struct { u8 b[0x30]; } T30_3AFCB0;
typedef struct { u8 pad[0x10]; u128_t pos; u8 rest[0xE0]; } E_3AFCB0;
void func_L19_003AE060(void *arg0) {
    vu0_v4 v10;
    vu0_v4 v20;
    s32 var_5_4;
    s32 var_5_9;
    s32 var_6;
    s32 var_7;
    f32 var_f0;
    f32 *temp_4;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f20_3;
    f32 temp_f20_4;
    s16 temp_23;
    s16 temp_2_5;
    s32 var_17;
    s32 *temp_17;
    s32 *temp_17_2;
    s32 *temp_5_4;
    s32 temp_2_3;
    s32 temp_3_5;
    s32 temp_4_3;
    s32 temp_8;
    s32 var_5;
    s32 var_5_10;
    u8 *next;
    u8 *entry;
    s32 var_5_2;
    s32 var_5_3;
    s32 var_5_5;
    s32 var_5_6;
    s32 var_5_7;
    s32 temp_2_4;
    u16 temp_3_6;
    u8 temp_16;
    u8 temp_2_2;
    u8 temp_3;
    u8 temp_3_2;
    u8 temp_3_3;
    u8 temp_3_4;
    u8 temp_3_7;
    u8 temp_5;
    u8 temp_5_2;
    u8 temp_5_3;
    u8 *temp_16_2;
    u8 *temp_16_3;
    u8 *temp_16_4;
    u8 *temp_16_5;
    u8 *temp_16_6;
    u8 *temp_19;
    u8 *temp_2;
    u8 *temp_2_6;
    u8 *temp_4_2;
    u8 *var_16;

    temp_19 = *(void* *)(arg0 + 0x68);
    temp_2 = *(void* *)(temp_19 + 0x39C);
    if (temp_2 != 0) {
        *(s32 *)(temp_2 + 0x98) = 0;
        func_003C26C8(*(void* *)(temp_19 + 0x39C));
    }
    if (func_L19_003B0198(arg0) == 0) {
        temp_16 = *(u8 *)(arg0 + 0x95);
        switch (temp_16) {                          /* switch 1; irregular */
        case 0:
            *(s32 *)(temp_19 + 0x398) = 1;
            if (*(s16 *)(temp_19 + 0x234) == 1 || (func_L01_00452F60(arg0) != 0 && func_003883C8(temp_19 + 0x3A0) != 0)) {
                temp_5 = *(u8 *)(arg0 + 0x21);
                if ((s32) temp_5 < D_L19_001DF758 && D_L19_0021C260[temp_5] != 0) {
                    func_L03_0042FC00(temp_5, 1);
                }
                temp_3 = *(u8 *)(arg0 + 0x20);
                if (temp_3 == 4) {
                    func_L01_00441FB8(arg0, 8, 6);
                } else if (temp_3 == 5) {
                    func_L01_00441FB8(arg0, 9, 6);
                } else if (*(s16 *)(temp_19 + 0x3A6) != 0) {
                    func_L01_00441FB8(arg0, 3, 6);
                } else if (*(s16 *)(temp_19 + 0x234) == 1) {
                    func_L01_00441FB8(arg0, 0xC, 2);
                } else {
                    func_L01_00441FB8(arg0, 0xC, 1);
                }
            }
            break;
        case 1:
            func_L01_00452F40(arg0, 0);
            if (*(s16 *)(temp_19 + 0x234) == temp_16) {
                temp_5_3 = *(u8 *)(arg0 + 0x21);
                if ((s32) temp_5_3 < D_L19_001DF758 && D_L19_0021C260[temp_5_3] != 0) {
                    func_L03_0042FC00(temp_5_3, 1);
                }
                func_L01_00441FB8(arg0, 0xC, 2);
            }
            break;
        case 2:                                     /* switch 1 */
            func_L01_00452F40(arg0, 0);
            func_L19_003B06E8(arg0);
            if (*(s16 *)(temp_19 + 0x234) == 0) {
                if (*(u8 *)(arg0 + 0x20) == 0xC) {
                    func_L01_00441FB8(arg0, 6, 1);
                } else if (func_L01_00452EC8(arg0) == 0) {
                    func_L01_00442038(arg0, 1);
                    *(s32 *)(temp_19 + 0x398) = 6;
                }
            } else if (((temp_3_3 = *(u8 *)(arg0 + 0x20)) != 0x13) && (temp_3_3 != 0x19) && (func_00388800(arg0 + 0x10, temp_19 + 0x220) <= 4.0f) && (fabs_asm((*(f32 *)(arg0 + 0x18) + 1.0f) - *(f32 *)(temp_19 + 0x228)) <= 1.5f)) {
                func_L05_00354FE0(arg0);
                func_L01_00441FB8(arg0, 0x13, -1);
            }
            if (*(s32 *)(temp_19 + 0x370) != 0) {
                aim_L19(arg0, temp_19, 0.00426636031f, 0.00213318015f);
            }
            break;
        case 3:
            *(s16 *)(temp_19 + 0x3AE) = 0;
            if (func_L01_00452EF0(arg0) != 0) {
                func_L05_00354FE0(arg0);
                temp_5_2 = *(u8 *)(arg0 + 0x21);
                if ((s32) temp_5_2 < D_L19_001DF758 && D_L19_0021C260[temp_5_2] != 0) {
                    func_L03_0042FC00(temp_5_2, 1);
                }
                *(f32 *)(arg0 + 0x48) = 1.0f;
            }
            if (func_L01_00451078(arg0, temp_19 + 0x160) & 2) {
                if (*(s16 *)(temp_19 + 0x234) == 0) {
                    func_L01_00441FB8(arg0, 6, 1);
                } else {
                    temp_3_2 = *(u8 *)(arg0 + 0x94);
                    if (temp_3_2 == 5) {
                        func_L01_00441FB8(arg0, 9, 2);
                    } else if (temp_3_2 == 1 || temp_3_2 == 4) {
                        func_L01_00441FB8(arg0, 0xC, 2);
                    } else {
                        func_L01_00441FB8(arg0, *(s32 *)(temp_19 + 0x398), 2);
                    }
                }
            }
            break;
        }
        if (*(f32 *)(temp_19 + 0x30) <= 0.0f) {
            func_L19_003B0AB8(arg0);
            func_003BD360(arg0);
        } else {
            temp_2_2 = *(u8 *)(arg0 + 0x20);
            switch (temp_2_2) {                     /* switch 4 */
            case 1:                                 /* switch 4 */
                *(s16 *)(temp_19 + 0x3AE) = 0;
                if (func_L01_00452EC8(arg0) != 0) {
                    if (*(s16 *)(temp_19 + 0x3A6) != 0) {
                        *(s32 *)(arg0 + 0x98) = 0;
                        *(u16 *)(arg0 + 0x34) = (u16) ((*(u16 *)(arg0 + 0x34) | 0x41) & 0xEFFF);
                        func_L01_004A6DF8(arg0, 1);
                    }
                    func_003BE4F0(arg0, 0, 0, 10);
                }
                if (*(u8 *)(arg0 + 0x60) & 2) {
                    if (func_0037E1D8(300) == 0) {
                        func_003BE4F0(arg0, 1, 0, 0);
                    } else {
                        func_003BE4F0(arg0, 0, 0, 0);
                    }
                }
                break;
            case 2:                                 /* switch 4 */
                temp_16_2 = D_L19_001DF71C + (*(s32 *)(temp_19 + 0x37C) << 8);
                *(s16 *)(temp_19 + 0x3AE) = 0;
                temp_4 = func_0037E0B8(temp_16_2);
                if ((temp_16_2 == 0) || (temp_3_4 = *(u8 *)(temp_16_2 + 0x20), (temp_3_4 == 0xFE)) || (temp_3_4 == 0xFD) || ((temp_4 != 0) && (*temp_4 <= 0.0f)) || ((*(s16 *)(temp_16_2 + 0xAA) == 0x1AB8) && (*(u8 *)(temp_16_2 + 0x95) == 5))) {
                    *(u128_t *)(temp_19 + 0x340) = ((E_3AFCB0 *)D_L19_001DF71C)[*(s32 *)(temp_19 + 0x37C)].pos;
                    temp_3_5 = *(s32 *)(temp_19 + 0x388) - 1;
                    *(s32 *)(temp_19 + 0x388) = temp_3_5;
                    if (temp_3_5 == 0) {
                        *(s32 *)(temp_19 + 0x37C) = -1;
                        func_L01_00441FB8(arg0, 1, 0);
                        func_L01_00452F40(arg0, 1);
                        func_L01_00407180(arg0, arg0 + 0x10, arg0 + 0xF0, 0, 2, 3, 45, 45, 0xFF8040, 0x8F1010);
                    }
                }
                break;
            case 3:                                 /* switch 4 */
                *(s16 *)(temp_19 + 0x3AE) = 0;
                temp_2_3 = *(s32 *)(temp_19 + 0x388) - 1;
                *(s32 *)(temp_19 + 0x388) = temp_2_3;
                if (temp_2_3 == 0) {
                    if (*(s16 *)(temp_19 + 0x234) == 1) {
                        func_L01_00441FB8(arg0, 0xC, 2);
                    } else {
                        func_L01_00441FB8(arg0, 6, 1);
                    }
                    func_L01_00452F40(arg0, 1);
                    func_L01_00407180(arg0, arg0 + 0x10, arg0 + 0xF0, 0, 2, 3, 45, 45, 0xFF8040, 0x8F1010);
                    *(s16 *)(temp_19 + 0x3A6) = 0;
                }
                break;
            case 4:                                 /* switch 4 */
                *(s16 *)(temp_19 + 0x3AE) = 0;
                if (func_L01_00452EC8(arg0) != 0) {
                    func_003BE4F0(arg0, 2, 0, 30);
                }
                if (*(u8 *)(arg0 + 0x60) & 2) {
                    if (*(s16 *)(temp_19 + 0x37A) != 0 && *(u16 *)(arg0 + 0x96) >= 481U && (func_0037E1D8(10) == 0 || *(u16 *)(arg0 + 0x96) >= 1201U)) {
                        func_003BE4F0(arg0, 1, 0, 20);
                        *(u16 *)(arg0 + 0x96) = 0U;
                    } else {
                        func_003BE4F0(arg0, 2, 0, 30);
                    }
                }
                break;
            case 5:                                 /* switch 4 */
                *(s16 *)(temp_19 + 0x3AE) = 0;
                *(f32 *)(temp_19 + 0x1B8) = 2.0f;
                *(s32 *)(arg0 + 0x98) = 0;
                *(u16 *)(arg0 + 0x34) = (u16) (*(u16 *)(arg0 + 0x34) & 0xEFFF);
                if (func_L01_00452EC8(arg0) != 0) {
                    func_003BE4F0(arg0, 3, 0, 0);
                    *(u128_t *)(temp_19 + 0x340) = *(u128_t *)(arg0 + 0x10);
                    *(f32 *)(temp_19 + 0x34C) = 0.0f;
                    *(s32 *)(arg0 + 0x48) = 0;
                    *(f32 *)(arg0 + 0x18) = (f32) (*(f32 *)(arg0 + 0x18) - 4.0f);
                }
                break;
            case 6:                                 /* switch 4 */
                *(s16 *)(temp_19 + 0x3AE) = 0;
                if (func_L01_00452EC8(arg0) != 0) {
                    *(u16 *)(temp_19 + 0x394) = 1200U;
                    func_003BE4F0(arg0, 1, 0, 10);
                }
                temp_2_4 = *(u16 *)(temp_19 + 0x394) - 1;
                *(u16 *)(temp_19 + 0x394) = temp_2_4;
                if ((temp_2_4 << 0x10) == 0) {
                    if (*(s16 *)(temp_19 + 0x3AA) != 0) {
                        func_L01_00441FB8(arg0, 4, 0);
                    } else {
                        func_L01_00441FB8(arg0, 1, 0);
                    }
                }
                break;
            case 8:                                 /* switch 4 */
                *(s16 *)(temp_19 + 0x3AE) = 0;
                if ((func_L01_00452EC8(arg0) != 0) && (*(u8 *)(arg0 + 0x42) == 2)) {
                    func_003BE4F0(arg0, 3, 0, 0);
                    *(f32 *)(arg0 + 0x48) = 0.75f;
                }
                if (*(u8 *)(arg0 + 0x60) & 2) {
                    func_L01_00441FB8(arg0, 0xC, 2);
                    *(f32 *)(arg0 + 0x48) = 1.0f;
                }
                break;
            case 9:                                 /* switch 4 */
                *(s16 *)(temp_19 + 0x3AE) = 0;
                if (func_L01_00452EC8(arg0) != 0) {
                    temp_4_2 = *(void* *)(arg0 + 0x24);
                    temp_3_6 = *(u16 *)(arg0 + 0x34) & 0xFFBE;
                    *(u16 *)(arg0 + 0x34) = temp_3_6;
                    *(u16 *)(arg0 + 0x34) = (u16) (temp_3_6 | (*(u16 *)(temp_4_2 + 0x44) & 0x1000));
                    *(s32 *)(arg0 + 0x98) = (s32) *(s32 *)(temp_4_2 + 0x10);
                    *(f32 *)(arg0 + 0x48) = 1.0f;
                    *(f32 *)(temp_19 + 0x34C) = 0.0f;
                }
                temp_f1 = *(f32 *)(temp_19 + 0x34C) + 0.016666668f;
                *(f32 *)(temp_19 + 0x34C) = temp_f1;
                *(f32 *)(arg0 + 0x18) = (f32) ((*(f32 *)(temp_19 + 0x348) - 4.0f) + (temp_f1 * temp_f1 * 18.3f));
                if ((u16) *(u16 *)(arg0 + 0x96) >= 27U) {
                    func_L01_00441FB8(arg0, 0xA, -1);
                    *(f32 *)(temp_19 + 0x34C) = 0.0f;
                }
                break;
            case 10:                                /* switch 4 */
                *(s16 *)(temp_19 + 0x3AE) = 0;
                if (func_L01_00452EC8(arg0) != 0) {
                    *(s32 *)(arg0 + 0x98) = *(s32 *)(*(u8 **)(arg0 + 0x24) + 0x10);
                    *(u16 *)(arg0 + 0x34) = (u16) (*(u16 *)(arg0 + 0x34) | 0x1000);
                    func_003BE4F0(arg0, 4, 0, 10);
                }
                temp_f20 = *(f32 *)(temp_19 + 0x34C) + 0.016666668f;
                *(f32 *)(temp_19 + 0x34C) = temp_f20;
                func_003886E8(&v10.x, arg0 + 0xC0, temp_f20 * 0.0f);
                vec_add_ba(arg0 + 0x10, &v10, temp_19 + 0x340);
                temp_f0 = *(f32 *)(arg0 + 0x18) + ((15.0f - (temp_f20 * 25.0f)) * temp_f20);
                *(f32 *)(arg0 + 0x18) = temp_f0;
                temp_f1_2 = *(f32 *)(temp_19 + 0x348);
                if (temp_f0 <= temp_f1_2) {
                    *(f32 *)(arg0 + 0x18) = temp_f1_2;
                    func_L01_00441FB8(arg0, 0xB, -1);
                }
                break;
            case 11:                                /* switch 4 */
                *(s16 *)(temp_19 + 0x3AE) = 0;
                if (func_L01_00452EC8(arg0) != 0) {
                    *(f32 *)(temp_19 + 0x1B8) = 1.0f;
                    func_003BE4F0(arg0, 5, 0, 0);
                }
                if (*(u8 *)(arg0 + 0x60) & 2) {
                    func_L01_00441FB8(arg0, 0xC, 2);
                }
                break;
            case 12:                                /* switch 4 */
                *(s16 *)(temp_19 + 0x3AE) = 0;
                if (*(s32 *)(temp_19 + 0x364) != -1) {
                    func_L01_00441FB8(arg0, 0xD, -1);
                } else {
                    func_L19_003B0508(arg0);
                }
                break;
            case 13:                                /* switch 4 */
                if (func_L01_00452EC8(arg0) != 0) {
                    *(s32 *)(temp_19 + 0x398) = 0xD;
                    func_003BE4F0(arg0, 0, 0, 15);
                    if (*(s16 *)(temp_19 + 0x378) != 0) {
                        temp_5_4 = D_L19_0021D500[*(s32 *)(temp_19 + 0x364)];
                        func_L01_00458E48(arg0, temp_5_4, *temp_5_4 - 1, 0);
                        *(s16 *)(temp_19 + 0x378) = 0;
                    }
                }
                *(s16 *)(temp_19 + 0x3AE) = 1;
                if (func_L01_00458AE0(arg0, *(s32 *)(temp_19 + 0x364)) != 0) {
                    *(s16 *)(temp_19 + 0x378) = 1;
                    *(s32 *)(temp_19 + 0x364) = -1;
                    func_L19_003B0508(arg0);
                }
                break;
            case 16:                                /* switch 4 */
                if (func_L01_00452EC8(arg0) != 0) {
                    *(s32 *)(temp_19 + 0x398) = 0x10;
                    func_003BE4F0(arg0, 0, 0, 15);
                    if (*(s16 *)(temp_19 + 0x378) != 0) {
                        temp_16_3 = arg0 + 0x10;
                        temp_17 = D_L19_0021D500[*(s32 *)(temp_19 + 0x360)];
                        temp_f20_2 = func_00388800(temp_16_3, temp_17 + 4);
                        if (func_00388800(temp_16_3, temp_17 + (*temp_17 << 2)) < temp_f20_2) {
                            func_L01_00458E48(arg0, temp_17, 0, *temp_17 - 1);
                        } else {
                            func_L01_00458E48(arg0, temp_17, *temp_17 - 1, 0);
                        }
                    }
                    *(s16 *)(temp_19 + 0x378) = 0;
                }
                *(s16 *)(temp_19 + 0x3AE) = 1;
                if (func_L01_00458AE0(arg0, *(s32 *)(temp_19 + 0x360)) != 0) {
                    func_L01_00441FB8(arg0, 0xF, -1);
                    *(s16 *)(temp_19 + 0x378) = 1;
                }
                break;
            case 15:                                /* switch 4 */
                if (func_L19_003ADE18(arg0, temp_19) != 0) {
                    func_L19_003ADE38(arg0);
                    func_L01_00441FB8(arg0, 0xE, -1);
                } else {
                    if (func_L01_00452EC8(arg0) != 0) {
                        func_003BE4F0(arg0, 6, 0, 10);
                    }
                    aim_L19(arg0, temp_19, 0.0139626348f, 0.00426636031f);
                }
                break;
            case 14:                                /* switch 4 */
                if (func_L01_00452EC8(arg0) != 0) {
                    *(s32 *)(temp_19 + 0x398) = 0xE;
                    func_003BE4F0(arg0, 0, 0, 15);
                    if (*(s16 *)(temp_19 + 0x378) != 0) {
                        temp_16_4 = arg0 + 0x10;
                        temp_17_2 = D_L19_0021D500[*(s32 *)(temp_19 + 0x360)];
                        temp_f20_3 = func_00388800(temp_16_4, temp_17_2 + 4);
                        if (func_00388800(temp_16_4, temp_17_2 + (*temp_17_2 << 2)) < temp_f20_3) {
                            func_L01_00458E48(arg0, temp_17_2, 0, *temp_17_2 - 1);
                        } else {
                            func_L01_00458E48(arg0, temp_17_2, *temp_17_2 - 1, 0);
                        }
                    }
                    *(s16 *)(temp_19 + 0x378) = 0;
                }
                *(s16 *)(temp_19 + 0x3AE) = 1;
                if (func_L01_00458AE0(arg0, *(s32 *)(temp_19 + 0x360)) != 0) {
                    if (*(s16 *)(temp_19 + 0x3AC) != 0) {
                        *(s32 *)(temp_19 + 0x398) = 0x10;
                    }
                    *(s16 *)(temp_19 + 0x378) = 1;
                    func_L01_00441FB8(arg0, 0x14, -1);
                }
                break;
            case 17:                                /* switch 4 */
                if (func_L01_00452EC8(arg0) != 0) {
                    *(s32 *)(temp_19 + 0x398) = 0x11;
                    func_003BE4F0(arg0, 0, 0, 15);
                }
                *(s16 *)(temp_19 + 0x3AE) = 0;
                temp_16_5 = temp_19 + 0x340;
                if (func_00388800(arg0 + 0x10, temp_16_5) < 1.0f) {
                    func_L01_00441FB8(arg0, 0x14, -1);
                } else {
                    func_L01_00457440(arg0, temp_16_5);
                }
                break;
            case 18:
                if (func_L01_00452EC8(arg0) != 0) {
                    *(s32 *)(temp_19 + 0x398) = 0x12;
                    func_003BE4F0(arg0, 0, 0, 15);
                    if (*(u8 *)(arg0 + 0x94) != 0x1D) {
                        var_17 = 0;
                        *(u128_t *)(temp_19 + 0x340) = *(u128_t *)(temp_19 + 0x220);
                        temp_23 = *(s16 *)(temp_19 + 0x380);
                        while (entry = D_L19_001DF34C + *(s32 *)(temp_19 + 0x36C) * 0x30, var_17 < *(s16 *)(entry + 0x32)) {
                                if (var_17 != temp_23) {
                                    temp_16_6 = D_L19_001DF800 + (*(s32 *)(*(u8 **)(D_L19_001DF34C + *(s32 *)(temp_19 + 0x36C) * 0x30 + 0x40) + var_17 * 4) << 7);
                                    temp_f20_4 = func_00388800(temp_16_6 + 0x30, temp_19 + 0x220);
                                    if (func_00388800(temp_19 + 0x340, temp_19 + 0x220) < temp_f20_4) {
                                        *(u128_t *)(temp_19 + 0x340) = *(u128_t *)(temp_16_6 + 0x30);
                                        *(s16 *)(temp_19 + 0x380) = var_17;
                                    }
                                }
                            var_17 += 1;
                        }
                    }
                }
                *(s16 *)(temp_19 + 0x3AE) = 1;
                if (func_00388800((arg0 + 0x10), (temp_19 + 0x340)) < 1.0f) {
                    func_L01_00441FB8(arg0, 0x14, -1);
                } else {
                    func_L01_00457440(arg0, (temp_19 + 0x340));
                }
                break;
            case 20:                                /* switch 4 */
                *(s16 *)(temp_19 + 0x3AE) = 0;
                if (func_L01_00452EC8(arg0) != 0) {
                    *(s16 *)(temp_19 + 0x396) = 0;
                    func_003BE4F0(arg0, 8, 0, 10);
                }
                if ((*(u8 *)(arg0 + 0x43) == 8) && (func_L05_00354C10(arg0) == 0)) {
                    func_003BE4F0(arg0, 6, 0, 10);
                }
                aim_L19(arg0, temp_19, 0.0139626348f, 0.00426636031f);
                if ((func_L19_003ADE18(arg0, temp_19) != 0) && (*(u8 *)(arg0 + 0x60) & 2)) {
                    func_L19_003ADE38(arg0);
                    if (*(u8 *)(arg0 + 0x43) == 6) {
                        func_L01_00441FB8(arg0, 0x16, -1);
                    } else {
                        func_L01_00441FB8(arg0, 0x17, -1);
                    }
                }
                break;
            case 22:                                /* switch 4 */
                *(s16 *)(temp_19 + 0x3AE) = 0;
                if (func_L01_00452EC8(arg0) != 0) {
                    func_003BE4F0(arg0, 8, 0, 10);
                    *(f32 *)(arg0 + 0x48) = 10.0f;
                }
                aim_L19(arg0, temp_19, 0.0139626348f, 0.00426636031f);
                if (*(u8 *)(arg0 + 0x60) & 2) {
                    func_L01_00441FB8(arg0, 0x17, -1);
                    *(f32 *)(arg0 + 0x48) = 1.0f;
                }
                break;
            case 26:                                /* switch 4 */
                *(s16 *)(temp_19 + 0x3AE) = 0;
                if (func_L01_00452EC8(arg0) != 0) {
                    *(s32 *)(temp_19 + 0x38C) = (s32) *(s32 *)(temp_19 + 0x384);
                    func_003BE4F0(arg0, 0xA, 0, 0);
                    *(f32 *)(arg0 + 0x48) = 1.0f;
                }
                if (*(u8 *)(arg0 + 0x60) & 2) {
                    func_L01_00441FB8(arg0, 0x18, -1);
                }
                break;
            case 23:                                /* switch 4 */
                *(s16 *)(temp_19 + 0x3AE) = 0;
                if (func_L01_00452EC8(arg0) != 0) {
                    if (func_L19_003B0BF0(arg0) == 0) {
                        func_L05_00354FE0(arg0);
                        *(s32 *)(temp_19 + 0x38C) = (s32) *(s32 *)(temp_19 + 0x384);
                        func_L01_00441FB8(arg0, 0x18, -1);
                    }
                    if (*(s16 *)(temp_19 + 0x396) == 0) {
                        func_L19_003ADEF0(arg0, 1);
                    }
                    temp_8 = *(u16 *)(temp_19 + 0x396) + 1;
                    *(s16 *)(temp_19 + 0x396) = temp_8;
                    if ((s16)temp_8 >= 4) {
                        func_003BE4F0(arg0, 8, 0, 10);
                        *(f32 *)(arg0 + 0x48) = 2.0f;
                    } else {
                        func_003BE4F0(arg0, 9, 0, 0);
                        *(f32 *)(arg0 + 0x48) = 2.0f;
                    }
                }
                temp_2_6 = D_001A73E8[0];
                var_5_9 = 5;
                while (temp_2_6 != 0) {
                    next = *(u8 **)(temp_2_6 + 0xB8);
                    if (next == temp_2_6) {
                        break;
                    }
                    var_5_9 -= 1;
                    if (var_5_9 == 0) {
                        break;
                    }
                    if (temp_2_6 == arg0) {
                        func_L01_00441FB8(arg0, 0x1B, -1);
                        break;
                    }
                    temp_2_6 = next;
                }
                if (*(u8 *)(arg0 + 0x20) != 0x1B) {
                    aim_L19(arg0, temp_19, 0.00426636031f, 0.00213318015f);
                    if (*(s16 *)(temp_19 + 0x396) < 4 && func_L19_003B08B0(arg0) == 0) {
                        *(s16 *)(temp_19 + 0x396) = 4;
                        func_L01_00441FB8(arg0, 0x17, -1);
                    } else if (*(u8 *)(arg0 + 0x60) & 2) {
                        if (*(s16 *)(temp_19 + 0x396) >= 4) {
                            func_L01_00441FB8(arg0, 0x1A, -1);
                        } else {
                            func_L01_00441FB8(arg0, 0x17, -1);
                        }
                    }
                }
                break;
            case 27:                                /* switch 4 */
                *(s16 *)(temp_19 + 0x3AE) = 0;
                if (func_L01_00452EC8(arg0) != 0) {
                    *(s32 *)(temp_19 + 0x38C) = (s32) *(s32 *)(temp_19 + 0x384);
                    *(f32 *)(arg0 + 0x48) = 1.0f;
                    func_003BE4F0(arg0, 0xB, 0, 0);
                    func_L19_003ADEF0(arg0, 2);
                }
                if (*(u8 *)(arg0 + 0x60) & 2) {
                    func_L01_00441FB8(arg0, 0x18, -1);
                }
                break;
            case 24:                                /* switch 4 */
                *(s16 *)(temp_19 + 0x3AE) = 0;
                func_L05_00354FE0(arg0);
                *(f32 *)(arg0 + 0x48) = 1.0f;
                func_L01_00441FB8(arg0, *(s32 *)(temp_19 + 0x398), -1);
                break;
            case 19:                                /* switch 4 */
                if (func_L01_00452EC8(arg0) != 0) {
                    func_003BE4F0(arg0, 0, 0, 15);
                    func_L01_00455E98(arg0, *(s32 *)(temp_19 + 0x230), temp_19 + 0x240);
                }
                *(s16 *)(temp_19 + 0x3AE) = 1;
                func_L01_00455C88(arg0, temp_19 + 0x240, 0, 0);
                func_L01_00457440(arg0, temp_19 + 0x240);
                if ((func_00388800(arg0 + 0x10, temp_19 + 0x220) <= 4.0f) && (fabs_asm((*(f32 *)(arg0 + 0x18) + 1.0f) - *(f32 *)(temp_19 + 0x228)) <= 1.5f)) {
                    func_L01_00441FB8(arg0, 0x19, -1);
                }
                break;
            case 25:
                *(s16 *)(temp_19 + 0x3AE) = 0;
                if (func_L01_00452EC8(arg0) != 0) {
                    func_003BE4F0(arg0, 7, 0, 10);
                    func_L19_003ADEF0(arg0, 1);
                }
                aim_L19(arg0, temp_19, 0.00426636031f, 0.00213318015f);
                temp_f1_3 = (f32) (s32) func_L01_00436500(arg0);
                if (temp_f1_3 >= 13.0f && temp_f1_3 <= 15.0f) {
                    func_003BDA38(arg0, 3, &v10);
                    vec_sub_ba(&v10, &v10, arg0 + 0x10);
                    func_003886E8(&v10.x, &v10, 0.6f);
                    vec_add_ab(&v10, &v10, arg0 + 0x10);
                    v10.z += 0.3f;
                    func_L01_00443648(arg0, &v10, (*(u8 *)(temp_19 + 0x5F) != 0) ? 0x10001 : 1, 0, 1, 0, 1.4f, (f32) *(u8 *)(temp_19 + 0x45), 2.4f);
                }
                if (D_001A73E8[0] == arg0) {
                    func_L19_003ADEF0(arg0, 2);
                }
                if (*(u8 *)(arg0 + 0x60) & 2) {
                    func_L01_00441FB8(arg0, *(s32 *)(temp_19 + 0x398), -1);
                }
                break;
            case 30:                                /* switch 4 */
                if (func_L01_00452EC8(arg0) != 0) {
                    func_L01_00458A70(arg0, 0.00833333377f, 0.0250000022f, 9.69627363e-05f, 0.0837758109f);
                    func_003BE4F0(arg0, 0xE, 0, 10);
                }
                if (*(u8 *)(arg0 + 0x60) & 2) {
                    func_003BE4F0(arg0, 0xF, 0, 200);
                    *(f32 *)(arg0 + 0x48) = 100.0f;
                    func_L01_00441FB8(arg0, 0x1F, -1);
                }
                break;
            case 31:                                /* switch 4 */
                if ((func_L01_00452EC8(arg0) != 0) && ((u32) (*(u8 *)(arg0 + 0x42) - 0xE) >= 2U)) {
                    temp_3_7 = *(u8 *)(arg0 + 0x43);
                    if (temp_3_7 != 0xF) {
                        if (temp_3_7 != 0xE) {
                        func_003BE4F0(arg0, 0xF, 0, 10);
                        *(f32 *)(arg0 + 0x48) = 2.0f;
                        }
                    }
                }
                if ((*(u8 *)(arg0 + 0x60) & 2) && (*(s16 *)(temp_19 + 0x234) == 1)) {
                    *(f32 *)(arg0 + 0x48) = 1.0f;
                    func_L01_00441FB8(arg0, 0x20, -1);
                }
                break;
            case 32:
                if (func_L01_00452EC8(arg0) != 0) {
                    func_003BE4F0(arg0, 0x10, 0, 10);
                    func_L01_00455E98(arg0, *(s32 *)(temp_19 + 0x230), temp_19 + 0x240);
                }
                if (*(s16 *)(temp_19 + 0x234) == 0) {
                    func_003BE4F0(arg0, 0xF, 0, 10);
                    func_L01_00441FB8(arg0, 0x1F, -1);
                }
                {
                vu0_v4 *a = &v10;
                vu0_v4 *b = &v20;
                *(u128_t *)a = *(u128_t *)(arg0 + 0x10);
                v10.z += 0.1f;
                func_003886E8(&b->x, arg0 + 0xC0, 1.0f);
                vec_add_ab(b, b, a);
                if (func_003CE740(a, b, 16, arg0, 0) != 0) {
                    if (D_L19_001E8E58[0] != 0 && *(s16 *)(D_L19_001E8E58[0] + 0xAA) == 0x1D61) {
                        *(f32 *)(arg0 + 0x18) += 0.016666668f;
                    }
                }
                }
                var_16 = temp_19 + 0x220;
                func_L01_00457440(arg0, var_16);
                if (func_00388800(arg0 + 0x10, var_16) <= 2.8f && fabs_asm((*(f32 *)(arg0 + 0x18) + 1.0f) - *(f32 *)(temp_19 + 0x228)) <= 1.5f && func_L19_003B0608(arg0, 0.2f) != 0) {
                    func_L01_00441FB8(arg0, 0x21, -1);
                }
                break;
            case 33:
                if (func_L01_00452EC8(arg0) != 0) {
                    func_L19_003ADEF0(arg0, 1);
                    func_003BE4F0(arg0, 0x11, 0, 10);
                }
                aim_L19(arg0, temp_19, 0.00426636031f, 0.00213318015f);
                temp_f1_4 = (f32) (s32) func_L01_00436500(arg0);
                if (temp_f1_4 >= 9.0f && temp_f1_4 <= 13.0f) {
                    func_003BDA38(arg0, 2, &v10);
                    vec_sub_ba(&v20, &v10, arg0 + 0x10);
                    func_003886E8(&v20.x, &v20, 0.7f);
                    vec_add_ab(&v10, &v20, arg0 + 0x10);
                    func_L01_00443648(arg0, &v10, 1, 0, 1, 0, 0.8f, (f32) *(u8 *)(temp_19 + 0x45), 2.4f);
                }
                if (D_001A73E8[0] == arg0) {
                    func_L19_003ADEF0(arg0, 2);
                }
                if (*(u8 *)(arg0 + 0x60) & 2) {
                    func_L01_00441FB8(arg0, 0x1F, -1);
                }
                break;
            }
            func_L19_003AFE10(arg0);
        }
    }
}
/* localdecomp:end func_L19_003AE060 */
