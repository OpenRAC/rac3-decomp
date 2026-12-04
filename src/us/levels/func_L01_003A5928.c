/* NTSC-U counterpart of func_L01_003A70A8 (src/levels/shared/L01_003A4970.c). */
#include "common.h"

/* localdecomp:start func_L01_003A5928 */
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
#include "vu0.h"
extern u8 D_001A4BE0[];
extern u8 D_001425C0[];
extern u8 D_00142A60[];
typedef struct { u8 x0; u8 x1; u8 pad2[0x6A]; f32 f6C; u8 pad70[0x80]; } Row_003A70A8;
extern Row_003A70A8 D_L01_002C5640[];
extern u8 D_L01_002BAF00[];
extern u8 *D_001D52FC;
extern s32 D_L01_001D6694;
extern s32 D_L01_001E2180;
extern s32 D_L01_001E2184;
extern s32 D_L01_001E21A0;
extern u8 D_L01_001DB030;
extern u8 D_L01_001E2A40_003A5928[];
extern u8 D_L01_001E2A60[];
extern s32 D_L01_001DE3A0_003A5928;
__asm__(".extern D_L01_001DE3A0_003A5928, 4");
extern s32 D_L01_001DE380;
__asm__(".extern D_L01_001DE380, 4");
extern u8 D_L01_001DE340[8];
__asm__(".extern D_L01_001DE340, 8");
extern u8 D_L01_001DE350[8];
__asm__(".extern D_L01_001DE350, 8");

extern void func_00388830(u8 *, Vec4 *, f32);
extern s32 func_00388398(s32 *);
extern f32 func_0037E250(f32, f32);
extern s32 func_0039FE80(s32, s32, void *);

static __inline__ u8 *hero_003A70A8(void) {
    return D_001A4BE0;
}

void func_L01_003A5928(u8 *obj) {
    extern void func_L01_004FC518_003A5928(s32, s32);
    extern void func_L01_00441E00(u8 *, s32, s32, s32, s32);
    extern void func_003888C8(void *, void *, void *);
    extern f32 func_003887C8(void *, void *);
    extern f32 func_00389380(f32, f32);
    extern u8 *func_L01_0044D930(void *, void *, f32, f32, f32, f32, f32, s32);
    extern void func_L01_004C74C0(void *, void *, s32);
    extern void func_L01_003F4D78(s32, void *, s32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
    extern s32 func_L01_004C7588(f32, f32);
    extern s32 func_L01_0050D8F8(s32, s32);
    extern void func_L01_004E6A08(s32);
    extern s32 func_L01_003F0118(void *, s32);
    extern void func_L01_0035B240(u8 *, void *, void *, s32, s32, f32, f32);
    extern void func_L01_004026A0(void *, void *);
    extern void func_L01_003A6168(u8 *);
    extern void func_L01_003A63B8(u8 *);
    extern void func_L01_004E6CB0(void);
    extern s32 func_L01_0050DA08(s32);
    extern void func_L01_003F0338(s32, s32);
    extern s32 func_L01_003F0080(s32, s32);
    u128_t a, b, c;
    u8 *v = *(u8 **)(obj + 0x68);
    u8 *target;
    u8 *p10;
    s32 t;
    f32 d;
    f32 ang;
    f32 w;
    f32 f13;

    if (obj[0x20] == 0) {
        obj[0x30] = 0xFF;
        D_L01_001E2184 = 0;
        *(s32 *)(v + 0x58) = -1;
        obj[0x20] = 1;
    }
    if (D_L01_002C5640[D_001425C0[0x2F]].x1 >= 2) D_00142A60[0x2F] |= 0x20;
    if (D_L01_002C5640[D_001425C0[0x2F]].x1 >= 3) D_00142A60[0x2F] |= 2;
    t = D_L01_002C5640[D_001425C0[0x2F]].x1;
    if (t == 2) {
        *(s16 *)(obj + 0x7C) = 3;
    } else if (t == 1) {
        *(s16 *)(obj + 0x7C) = 1;
    }
    if (*(s32 *)(hero_003A70A8() + 0x25C4) == 1) func_L01_004FC518_003A5928(0x1D, 1);
    if (obj[0x42] == obj[0x43] && (obj[0x60] & 2)) {
        func_L01_00441E00(obj, 1, 0, 2, 0);
    }
    func_003888C8(&a, D_L01_001DE340, obj + 0xC0);
    vec_add_ab(&a, &a, obj + 0x10);
    *(u128_t *)(v + 0x10) = a;
    func_003888C8(&b, D_L01_001DE350, obj + 0xC0);
    vec_add_ab(&b, &b, obj + 0x10);
    *(u128_t *)(v + 0x20) = b;
    p10 = v + 0x10;
    func_00388830(v + 0x40, (Vec4 *)(obj + 0xD0), -20.0f);
    func_00388830(v + 0x30, (Vec4 *)(*(u8 **)(hero_003A70A8() + 0x25C0) + 0xC0), 1.0f);
    if (D_L01_001DB030 != 0) {
        target = func_L01_0044D930(p10, v + 0x30, 0.34906584f, 0.17453292f, 50.0f, 0.78539819f, 0.78539819f, 0);
    } else {
        target = func_L01_0044D930(p10, v + 0x30, 0.052359879f, 0.10471976f, 35.0f, 0.78539819f, 0.78539819f, 0);
    }
    if (*(u8 **)(hero_003A70A8() + 0x1430) != 0) {
        *(u8 **)(hero_003A70A8() + 0xBD8) = *(u8 **)(hero_003A70A8() + 0x1430);
        target = *(u8 **)(hero_003A70A8() + 0x1430);
    }
    if (target != 0) {
        func_L01_004C74C0(&c, target, 0);
        vec_sub_ba(v + 0x30, &c, v + 0x10);
        func_00388830(v + 0x30, (Vec4 *)(v + 0x30), 20.0f);
        vec_add_ab(v, v + 0x30, &a);
        if (*(s32 *)(hero_003A70A8() + 0x25C4) != 0x1D && *(s32 *)(hero_003A70A8() + 0x16B0) == 0) {
            d = func_003887C8(D_L01_001E2A40_003A5928, &c) / 150.0f;
            ang = func_00389380(*(f32 *)(v + 0x5C), 0.034906585f);
            *(f32 *)(v + 0x5C) = ang;
            w = fabs_asm(0.9f - d * 0.65f);
            func_L01_003F4D78(0, obj, 0xFF0FFF0F, &c, 0x26, -1, 4, w, -ang, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
            *(u8 **)(hero_003A70A8() + 0xBD8) = target;
        }
    }
    if (*(s16 *)(hero_003A70A8() + 0x2874) != 0 && *(s32 *)(hero_003A70A8() + 0x25C4) != 0x1D &&
        (*(s32 *)(hero_003A70A8() + 0x16B0) == 0 || *(s32 *)(hero_003A70A8() + 0x1430) != 0)) {
        func_00388830(v + 0x30, (Vec4 *)(obj + 0xD0), -20.0f);
        vec_add_ab(v, v + 0x30, &a);
        *(s32 *)(hero_003A70A8() + 0x16D4) = 0;
        *(s32 *)(hero_003A70A8() + 0x16D8) = 0;
    } else if (*(s32 *)(hero_003A70A8() + 0x25C4) == 0x1D ||
               (*(s32 *)(hero_003A70A8() + 0x16B0) != 0 && *(s32 *)(hero_003A70A8() + 0x1430) == 0)) {
        func_00388830(v + 0x30, (Vec4 *)D_L01_001E2A60, 20.0f);
        vec_add_ba(v, v + 0x30, &a);
        func_L01_003F4D78(0, obj, func_L01_004C7588(0.99f, 150.0f), 0, 0x56, -1, 4, 0.75f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        *(u8 **)(hero_003A70A8() + 0xBD8) = target;
    } else if (*(s32 *)(hero_003A70A8() + 0x25C4) == 0x1D ||
               (*(s32 *)(hero_003A70A8() + 0x16B0) != 0 && *(s32 *)(hero_003A70A8() + 0x1430) != 0)) {
        func_L01_004C74C0(&c, target, 0);
        vec_sub_ba(v + 0x30, &c, v + 0x10);
        func_00388830(v + 0x30, (Vec4 *)(v + 0x30), 20.0f);
        vec_add_ab(v, v + 0x30, &a);
        *(s32 *)(hero_003A70A8() + 0x16D4) = 0;
        *(s32 *)(hero_003A70A8() + 0x16D8) = 0;
    } else if (target == 0) {
        func_00388830(v + 0x30, (Vec4 *)(*(u8 **)(hero_003A70A8() + 0x25C0) + 0xC0), 20.0f);
        vec_add_ab(v, v + 0x30, &a);
        *(s32 *)(hero_003A70A8() + 0x16D4) = 0;
        *(s32 *)(hero_003A70A8() + 0x16D8) = 0;
    }
    if ((hero_003A70A8()[0x25ED] == 0 && D_L01_001D6694 == 0 && *(s32 *)(hero_003A70A8() + 0x1220) >= 23 &&
         (*(s32 *)(D_001D52FC + 0x1A0) & *(s32 *)(hero_003A70A8() + 0x1210)) != 0) ||
        ((*(s32 *)(D_001D52FC + 0x1A0) & 8) != 0 && *(s32 *)(hero_003A70A8() + 0x25C4) == 0x1D)) {
        /* the same two statements in a do { } while (0) block as the matched twin
           func_L01_00322F80 (src/levels/shared/L01_00322F80.c); rac2 precedent for the block as a
           scheduler barrier: src/core/00124568.c cd_shutdown */
        do {
            D_L01_001E2184 = D_L01_001E2184 + 1;
            *(s32 *)(v + 0x54) = 20;
        } while (0);
        if (func_00388398(&D_L01_001E2180) != 0) {
            if (func_L01_0050D8F8(-1, 1) != 0) {
                func_L01_004E6A08(-1);
                D_L01_001E21A0 = 1;
                *(s32 *)(v + 0x58) = func_L01_003F0118(D_L01_002BAF00, 0);
                func_00388830((u8 *)&c, (Vec4 *)(v + 0x30), func_0037E250(60.0f, 80.0f) * 0.016666668f);
                func_0039FE80(3, 0, obj);
                f13 = 0.75f;
                if (target != 0) f13 = 0.0f;
                if (D_L01_001DE3A0_003A5928 != 0) {
                    func_L01_0035B240(obj, v + 0x20, &c, 0x10000, D_L01_001DE380, (D_L01_002C5640 + D_001425C0[0x2F])->f6C, f13);
                    D_L01_001DE3A0_003A5928 = 0;
                } else {
                    func_L01_0035B240(obj, v + 0x10, &c, 0x10000, D_L01_001DE380, (D_L01_002C5640 + D_001425C0[0x2F])->f6C, f13);
                    D_L01_001DE3A0_003A5928 = 1;
                }
                D_L01_001E2180 = 14;
                func_L01_004026A0(func_L01_003A63B8, obj);
                func_L01_003A6168(obj);
            } else if ((*(s32 *)(D_001D52FC + 0x1A4) & *(s32 *)(hero_003A70A8() + 0x1210)) != 0 || D_L01_001E21A0 == 1) {
                func_0039FE80(4, 0, obj);
                D_L01_001E21A0 = 0;
            }
        }
    } else {
        s32 n;
        func_L01_004E6CB0();
        n = *(s32 *)(v + 0x54);
        D_L01_001E2180 = 0;
        if (n <= 0) D_L01_001E2184 = 0;
    }
    if (!((*(s32 *)(D_001D52FC + 0x1A0) & *(s32 *)(hero_003A70A8() + 0x1210)) != 0 && func_L01_0050DA08(-1) != 0 &&
          hero_003A70A8()[0x25E9] != 0)) {
        if (*(s32 *)(v + 0x58) < 0) return;
        func_L01_003F0338(*(s32 *)(v + 0x58), 0);
        *(s32 *)(v + 0x58) = -1;
    }
    if (*(s32 *)(v + 0x58) > 0) {
        if (func_L01_003F0080(*(s32 *)(v + 0x58) - 1, 0) == 0) {
            *(s32 *)(v + 0x58) = -1;
        }
    }
}
/* localdecomp:end func_L01_003A5928 */
