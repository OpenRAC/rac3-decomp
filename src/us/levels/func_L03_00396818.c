/* NTSC-U counterpart of func_L03_00397E90 (src/levels/shared/L03_00397E90.c). */
#include "common.h"
/* localdecomp:start func_L03_00396818 */
typedef int Q_00397E90 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x4D8];
    s32 id;
    f32 speed;
    f32 target;
    s32 timer;
    s32 effect;
} V_00397E90;

extern void func_L03_00396E88(u8 *);
extern void func_L01_0044C1D0(void *, void *);
extern u8 *D_L03_001DFB00;
extern u8 D_001426E8[], D_001A30B0[], D_001A4C60[];
extern s32 D_L03_002D09F0[];
extern u8 *D_001D52FC;
extern s16 D_001A4DF2[];
extern u16 D_001A801C[], D_001A8538[];
extern s32 D_001A74A4[];
extern u8 D_001D5530[] __attribute__((section(".sdata")));
extern u8 D_00142660[], D_001426E0[], D_001426F4[];
extern s32 func_0039FE80(s32, s32, void *);
extern void func_0039FB08(s32);
extern s32 func_0037E0F0(void *, s32, s32);
extern void func_L01_00441FB8(void *, s32, s32);
extern void func_L03_003977B8(u8 *, s32, s32);
extern void func_L03_00397998(u8 *, s32, s32);
extern s32 func_L01_0044F2E8(s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_004FC518(s32, s32);
extern s32 func_L01_00452EC8(void *);
extern void func_L01_003F15C8(s32);
extern void func_L01_003F15F0(s32);
extern s32 func_00388398(void *);
extern void func_L01_00417F60(s32, s32);
extern f32 func_003BEC60(f32 *, void *, f32, f32, f32, f32);
extern s32 func_00399F90(void);
extern void func_L01_00419718(s32, s32);
extern void func_L03_00397288(u8 *);
extern void func_L03_00397400(u8 *);
extern void func_L03_003976D8(u8 *);

void func_L03_00396818(u8 *a) {
    V_00397E90 *d;
    s32 i;
    func_L03_00396E88(a);
    d = *(V_00397E90 **)(a + 0x68);
    func_L01_0044C1D0(a, d);
    *(Q_00397E90 *)(D_L03_001DFB00 + (d->id << 7) + 0x30) = *(Q_00397E90 *)(a + 0x10);
    switch (a[0x20]) {
    case 1:
        if (D_001426E8[0]) {
            { s32 h = d->effect; u8 *p;
            if (h == -1 || ((p = D_001A30B0 + (h << 7)), (*(u8 **)(p + 0xDC) != a || p[0xD0] == 0)))
                d->effect = func_0039FE80(1, 4, a); }
            func_L01_00441FB8(a, 2, -1);
        }
        break;
    case 2:
        func_L03_003977B8(a, 0, 3);
        break;
    case 3:
        if (func_0037E0F0(D_001A4C60, d->id, 0)) func_L01_00441FB8(a, 4, -1);
        break;
    case 4:
        if (!func_0037E0F0(D_001A4C60, d->id, 0)) {
            func_L01_00441FB8(a, 3, -1);
            break;
        }
        func_L01_0044F2E8(0, 11, 0xA26, 1, 0, 0, 0);
        if (D_L03_002D09F0[0] == 11 && (*(s32 *)(D_001D52FC + 0x1A4) & 0x10)) {
            *(s32 *)(D_001A4C60 + 0x2844) = 1;
            func_L01_004FC518(0x74, 1);
            { s32 h = d->effect; u8 *p;
            if (h == -1 || ((p = D_001A30B0 + (h << 7)), (*(u8 **)(p + 0xDC) != a || p[0xD0] == 0)))
                d->effect = func_0039FE80(1, 4, a); }
            func_L01_00441FB8(a, 5, -1);
        }
        break;
    case 5:
        func_L03_00397998(a, 0, 6);
        break;
    case 6:
        if (func_L01_00452EC8(a)) {
            func_L01_003F15C8(0);
            d->timer = 150;
        }
        D_001A4DF2[0] = 4;
        if (func_00388398(&d->timer) && !D_001A801C[0]) func_L01_00417F60(0xB88, 0x2B);
        func_003BEC60((f32 *)(a + 0x14), &d->speed, 325.0f, 0.00222222228f, 0.00222222228f, 0.266666681f);
        if (*(f32 *)(a + 0x14) == 325.0f) {
            { s32 h = d->effect; u8 *p;
            if (h != -1 && ((p = D_001A30B0 + (h << 7)), (*(u8 **)(p + 0xDC) == a && p[0xD0]))) func_0039FB08(h); }
            d->effect = -1;
            d->effect = func_0039FE80(1, 4, a);
            func_L01_003F15F0(0);
            func_L01_00441FB8(a, 7, -1);
        }
        break;
    case 7:
        func_L03_003977B8(a, 1, 9);
        break;
    case 9:
        if (func_0037E0F0(D_001A4C60, d->id, 0)) func_L01_00441FB8(a, 10, -1);
        break;
    case 10: {
        s32 on = 1;
        func_L01_0044F2E8(0, 11, 0xA27, on, 0, 0, 0);
        if (D_L03_002D09F0[0] == 11 && (*(s32 *)(D_001D52FC + 0x1A4) & 0x10)) {
            D_001A74A4[0] = on;
            func_L01_004FC518(0x74, 1);
            { s32 h = d->effect; u8 *p;
            if (h == -1 || ((p = D_001A30B0 + (h << 7)), (*(u8 **)(p + 0xDC) != a || p[0xD0] == 0)))
                d->effect = func_0039FE80(1, 4, a); }
            func_L01_00441FB8(a, 11, -1);
        } else if (!func_0037E0F0(D_001A4C60, d->id, 0)) {
            func_L01_00441FB8(a, 9, -1);
        }
        break;
    }
    case 11:
        func_L03_00397998(a, 1, 12);
        break;
    case 12:
        if (func_L01_00452EC8(a)) func_L01_003F15C8(0);
        if (D_001D5530[4] && !D_001A8538[0]) func_L01_00417F60(0xCF1, 0x98);
        D_001A4DF2[0] = 4;
        func_003BEC60((f32 *)(a + 0x14), &d->speed, d->target, 0.00222222228f, 0.00222222228f, 0.266666681f);
        if (*(f32 *)(a + 0x14) == d->target) {
            u8 *gs = D_00142660;
            for (i = 1; i < 5; i++) {
                if ((u32)i < 8 && ((D_001426E0[0x3E] >> i) & 1)
                    && ((u32)i >= 8 || (((D_001426E0[0x75] >> i) ^ 1) & 1))
                    && *(s16 *)(gs + 0x40) < i) {
                    if ((u32)i < 8) D_001426E0[0x75] |= 1 << i;
                    func_00399F90();
                    func_L01_00417F60(0xC9A, 0x5D);
                    switch (i) {
                    case 2: func_L01_00419718(0x15FA, 0x131); break;
                    case 3: func_L01_00419718(0x15FB, 0x132); break;
                    }
                }
            }
            { s32 h = d->effect; u8 *p;
            if (h != -1 && ((p = D_001A30B0 + (h << 7)), (*(u8 **)(p + 0xDC) == a && p[0xD0]))) func_0039FB08(h); }
            d->effect = -1;
            d->effect = func_0039FE80(1, 4, a);
            func_L01_00441FB8(a, 2, -1);
            func_L01_003F15F0(0);
        }
        break;
    case 13:
        if (D_001426F4[0]) {
            func_L03_00397288(a);
            func_L03_00397400(a);
            func_L03_003976D8(a);
            func_L01_00441FB8(a, 9, -1);
        }
        break;
    }
}
/* localdecomp:end func_L03_00396818 */
