/* NTSC-U counterpart of func_L01_00512E68 (src/levels/shared/L01_00512DF8.c). */
#include "common.h"
#include "vu0.h"
typedef struct {
    f32 m[16];
} M_0050D430;
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4_50D4D8;
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
extern s32 func_L01_0050FF18(void);
extern s32 D_L01_001D673C;

/* localdecomp:start func_L01_0050EE90 */
typedef struct {
    u8 pad0[0x20];
    f32 v20[4];
    u8 pad30[0x10];
    Vec4_50D4D8 v40;
    u8 pad50[0x30];
    Vec4 v80;
    u8 pad90[0x100];
    u128_t q190;
    f32 f1A0;
    u8 pad1A4[0x368 - 0x1A4];
    s16 h368;
    u8 pad36A[0x1200 - 0x36A];
    u8 *p1200;
    u8 pad1204[0x1228 - 0x1204];
    s32 w1228;
    u8 pad122C[0x1434 - 0x122C];
    u16 h1434;
    u8 pad1436[0x1480 - 0x1436];
    f32 m1480[0x18];
    Vec4_50D4D8 v14E0;
    f32 v14F0[4];
    u8 pad1500[0x20];
    u128_t q1520;
    u8 pad1530[0x10];
    f32 m1540[0xC];
    Vec4 v1570;
    f32 f1580;
    u8 pad1584[0x15A0 - 0x1584];
    f32 f15A0;
    u8 pad15A4[0x15F8 - 0x15A4];
    f32 f15F8;
    u8 pad15FC[4];
    f32 v1600[4];
    u8 pad1610[0x10];
    u16 h1620;
    u8 pad1622[0x1630 - 0x1622];
    u128_t q1630;
    u8 pad1640[0x1664 - 0x1640];
    f32 f1664;
    s32 w1668;
    u8 pad166C[0x16A8 - 0x166C];
    f32 f16A8;
    s32 w16AC;
    s32 w16B0;
    u8 pad16B4[0x16BC - 0x16B4];
    s32 w16BC;
    u8 pad16C0[0x16CC - 0x16C0];
    f32 f16CC;
    u8 pad16D0[0x25C4 - 0x16D0];
    s32 w25C4;
    u8 pad25C8[4];
    s32 w25CC;
    u8 pad25D0[0x25E4 - 0x25D0];
    u8 b25E4;
    u8 b25E5;
} Hero_00512E68;
extern Hero_00512E68 D_001A4BE0;
extern u8 D_00143950[];
extern u8 *D_001D52FC;
typedef struct {
    u8 pad0[0x14];
    f32 f14;
    f32 f18;
    u8 pad1C[0x380 - 0x1C];
    u128_t q380;
} Cam_00512E68;
extern Cam_00512E68 D_L01_001E2AC0;
extern u128_t D_L01_001E2B40[];
void func_L01_0050EE90(void) {
    extern s32 func_0039E928(s32, s32);
    extern void func_L01_00510530(s32);
    extern f32 func_00388730(void *, void *);
    extern void func_00388550(void *, void *, s32);
    extern void func_00388830(void *, void *, f32);
    extern void func_00388758(void *, void *, void *);
    extern void func_00388B68(void *);
    extern void func_00388E78(M_0050D430 *, M_0050D430 *);
    extern void func_L01_00410AA0(void *);
    extern void func_L01_00410A90(void *);
    extern void func_003886E8(void *, void *, f32);
    extern void func_003BEBF8(void *, f32, f32);
    extern void func_L01_00410B08(void *, void *, void *, void *, void *, s32, f32);
    extern void func_L01_00510000(void);
    extern void func_003888C8(Vec4_50D4D8 *, f32 *, Vec4_50D4D8 *);
    extern void func_003BEA80(void *, void *);
    extern void func_L01_0050F410(void);
    M_0050D430 matrix;
    Vec4 target;
    u8 *m;
    u8 *actor;
    s32 input;
    s32 option;
    D_001A4BE0.h1620 &= 0xFFF7;
    if (D_001A4BE0.w16B0) {
        input = *(s32 *)(D_001D52FC + 0x1A0) & func_0039E928(4, 0);
        if (input && D_00143950[0xA4] == 1 && (D_001A4BE0.w25C4 == 1 || D_001A4BE0.w25C4 == 29)) {
            D_001A4BE0.h1620 |= 8;
            func_L01_00510530(2);
        } else if (!input && D_00143950[0xA4] == 1 &&
                   (D_001A4BE0.w16B0 == 2 || (D_001A4BE0.w16B0 == 1 && func_00388730(D_001A4BE0.v1600, D_001A4BE0.v1600) == 0.0f))) {
            D_001A4BE0.w1668 = 0;
            func_L01_00510530(1);
            if (D_001A4BE0.f1664 < 2.0f) D_001A4BE0.f1664 = 2.0f;
        }
        func_00388550(D_001A4BE0.m1480, &D_001A4BE0, 0x30);
        *(u128_t *)&D_001A4BE0.m1480[8] = D_L01_001E2B40[0];
        func_00388830(&D_001A4BE0.m1480[8], &D_001A4BE0.m1480[8], 1.0f);
        func_00388758(&D_001A4BE0.m1480[4], D_001A4BE0.m1480, &D_001A4BE0.m1480[8]);
        func_00388830(&D_001A4BE0.m1480[4], &D_001A4BE0.m1480[4], 1.0f);
        func_00388758(D_001A4BE0.m1480, &D_001A4BE0.m1480[8], &D_001A4BE0.m1480[4]);
        func_00388830(D_001A4BE0.m1480, D_001A4BE0.m1480, 1.0f);
        func_00388B68(&matrix);
        func_00388E78(&matrix, (M_0050D430 *)D_001A4BE0.m1480);
        func_00388550(&D_001A4BE0.m1480[12], &matrix, 0x30);
        if ((D_001A4BE0.v20[2] > 0.99999f && D_001A4BE0.h368 == 0 && !D_L01_001D673C) || D_001A4BE0.w25C4 == 43 || D_001A4BE0.w25C4 == 44)
            func_L01_00410AA0(D_001A4BE0.m1540);
        else
            func_L01_00410A90(D_001A4BE0.m1540);
        if (D_001A4BE0.w25CC == 17) {
            target.q = D_001A4BE0.v80.q;
            target.f[2] += 0.1f;
        } else {
            func_003886E8(&target, &D_001A4BE0.m1480[8], 0.7f);
            vec_add_ba(&target, &target, &D_001A4BE0.v80);
        }
        option = D_00143950[0xA4];
        if (!option && (D_001A4BE0.w25C4 == 1 || D_001A4BE0.w25C4 == 29)) D_001A4BE0.h1620 |= 8;
        if (D_001A4BE0.w25CC == 3 || D_001A4BE0.w25CC == 20) {
            if (D_001A4BE0.f15F8 != -0.7853982f) func_003BEBF8(&D_001A4BE0.f15F8, -0.7853982f, 0.0349065885f);
        } else {
            if (D_001A4BE0.f15F8 != -1.0471976f) func_003BEBF8(&D_001A4BE0.f15F8, -1.0471976f, 0.0349065885f);
        }
        m = (u8 *)D_001A4BE0.m1540;
        func_L01_00410B08(m, D_001D52FC, m - 0x20, m - 0x30, &target, option, 1.0f);
        func_L01_00510000();
        if (D_001A4BE0.w16B0 && D_001A4BE0.w1228 != 9) {
            D_001A4BE0.h1434 = 2;
            D_001A4BE0.f1A0 = D_001A4BE0.f1580;
            D_001A4BE0.q190 = D_001A4BE0.q1630;
        }
    } else if (!D_00143950[0xA4]) {
        D_001A4BE0.f15A0 = D_L01_001E2AC0.f14;
        D_001A4BE0.f1580 = D_L01_001E2AC0.f18;
        D_001A4BE0.q1630 = D_L01_001E2AC0.q380;
        func_00388550(D_001A4BE0.m1540, &D_L01_001E2AC0.q380, 0x30);
        func_00388830(&D_001A4BE0.v1570, D_001A4BE0.v20, D_001A4BE0.f16CC);
        vec_add_ab(&D_001A4BE0.v1570, &D_001A4BE0.v1570, &D_001A4BE0.v80);
        D_001A4BE0.q1520 = D_001A4BE0.v1570.q;
    }
    if (func_L01_0050FF18() || ((D_001A4BE0.w25C4 == 1 || D_001A4BE0.w25C4 == 29) && D_001A4BE0.b25E5)) {
        if (!D_001A4BE0.w16B0) {
            actor = D_001A4BE0.p1200;
            if (actor && *(s16 *)(actor + 0xAA) != 71) {
                vec_sub_ab(&D_001A4BE0.v14E0, actor + 0x10, &D_001A4BE0.v80);
                func_003888C8(&D_001A4BE0.v14E0, (f32 *)&D_001A4BE0.v14E0, &D_001A4BE0.v40);
                func_003BEA80(D_001A4BE0.v14F0, actor + 0xF0);
            }
            D_001A4BE0.w16B0 = D_00143950[0xA4] ? D_00143950[0xA4] : 2;
            D_001A4BE0.f16A8 = 1.0f;
            D_001A4BE0.w16AC = 0;
            D_001A4BE0.w16BC = 0;
        }
    } else if (D_001A4BE0.w25C4 != 1 && D_001A4BE0.w25C4 != 29) D_001A4BE0.w16B0 = 0;
    if (!D_001A4BE0.b25E4 && D_001A4BE0.w16B0 == 2) func_L01_0050F410();
}
/* localdecomp:end func_L01_0050EE90 */
