#include "common.h"

/* NTSC-U counterpart of func_L07_003BD1E8 (src/levels/07_annihilation_nation/L07_003BCDD0.c): 37 -> 45 and 250 -> 300 frames, per-frame rates x 5/6 or (5/6)^2, frame count not scaled by 5/6 */
extern f32 fe_func_0038D0B0(f32);
extern f32 fe_func_0038D0B0(f32);

/* localdecomp:start func_L07_003BB8B8 */
#include "vu0.h"
typedef int Quad_003BD1E8 __attribute__((mode(TI)));
extern u8 *D_L07_001DF41C;
extern u8 *D_L07_001DF500;
extern s32 *D_L07_0021D2C0[];

void func_L07_003BB8B8(u8 *obj) {
    extern void func_L07_003BC088(u8 *);
    extern void func_L07_003BC2C0(u8 *);
    extern void func_L07_003BC670(u8 *, f32 *);
    extern s32 func_L07_003BCC28(void *);
    extern void func_L07_003BCA60(void *, s32);
    extern void func_L07_003BCCB0(void *);
    extern void func_L07_003BCD30(void *);
    extern void func_L07_003BCD78(char *);
    extern void func_U_L07_003BCDC0(void *);
    extern void func_L07_003BCE08(void *);
    extern void func_L07_003BCE80(void *);
    extern void func_L07_003BCED0(void *);
    extern void func_L07_003BCF28(u8 *);
    extern void func_L07_003BD070(u8 *);
    extern void func_L07_003BD178(void *);
    extern s32 func_L01_00452EC8(u8 *);
    extern s32 fe_func_0038CB00(void *);
    extern void func_L01_00407180(void *, void *, void *, s32, s32, s32, s32, s32, s32, s32);
    extern s32 func_L06_00455BC0(void *, s32 *, s32);
    extern s32 func_L01_00458AE0(void *, s32);
    extern s32 func_L01_004576E8(void *);
    extern s32 func_L01_00451078(void *, void *);
    extern s32 func_L01_00457440(void *, void *);
    extern f32 func_L01_0040C040(void *, void *);
    extern f32 func_L01_00436500(void *);
    extern void func_L01_00402498(void (*)(void *), void *);
    extern f32 fe_func_0038D098(f32);
    extern f32 fe_func_0038D0B0(f32);
    extern f32 fe_func_00382538(void);
    u8 *s;
    union { Quad_003BD1E8 q; vu0_v4 v; } saved;
    union { Quad_003BD1E8 q; vu0_v4 v; } tmp;
    f32 d;

    if (obj[0x20] == 0) {
        func_L07_003BC088(obj);
    }
    func_L07_003BC2C0(obj);
    saved.q = *(Quad_003BD1E8 *)(obj + 0x10);
    s = *(u8 **)(obj + 0x68);

    switch (obj[0x20]) {
    case 2:
        if (func_L01_00452EC8(obj) != 0) {
            *(s16 *)(s + 0x4F6) = *(s16 *)(s + 0x4F4);
        }
        if (func_L07_003BCC28(obj) != 0) {
            if (fe_func_0038CB00(s + 0x4F6) != 0) {
                func_L07_003BCA60(obj, 3);
            }
        }
        break;
    case 3: {
        u8 *base = D_L07_001DF41C + (*(s32 *)(s + 0x3AC) << 8);
        func_L01_00407180(obj, base + 0x10, base + 0xF0, 0, 2, 3, 0x2D, 0x2D, 0xFF8040, 0x8F1010);
        func_L07_003BCCB0(obj);
        break;
    }
    case 4:
        if (func_L01_00452EC8(obj) != 0) {
            s32 *p = D_L07_0021D2C0[*(s32 *)(s + 0x398)];
            s32 v;
            *(s32 **)(s + 0x214) = p;
            tmp.q = *(Quad_003BD1E8 *)(obj + 0x10);
            v = func_L06_00455BC0(&tmp, p, 0);
            *(s16 *)(s + 0x218) = v;
            if ((p[0] >> 1) < (s16)v) {
                *(s16 *)(s + 0x21A) = 0;
            } else {
                *(s16 *)(s + 0x21A) = *(u16 *)p - 1;
            }
        }
        if (func_L07_003BCC28(obj) != 0) {
            func_L07_003BCA60(obj, 0xA);
        } else if (func_L01_00458AE0(obj, *(s32 *)(s + 0x398)) != 0) {
            func_L07_003BCA60(obj, 4);
        }
        break;
    case 5:
        func_L01_004576E8(obj);
        if (func_L07_003BCC28(obj) != 0) {
            func_L07_003BCA60(obj, 0xA);
        }
        break;
    case 10:
        func_L01_004576E8(obj);
        if (obj[0x60] & 2) {
            func_U_L07_003BCDC0(obj);
        }
        break;
    case 6:
        if (func_L01_00452EC8(obj) != 0) {
            s32 *p = D_L07_0021D2C0[*(s32 *)(s + 0x39C)];
            s32 v;
            *(s32 **)(s + 0x214) = p;
            tmp.q = *(Quad_003BD1E8 *)(obj + 0x10);
            v = func_L06_00455BC0(&tmp, p, 1);
            *(s16 *)(s + 0x218) = v;
            *(s16 *)(s + 0x21A) = 0;
        }
        if (func_L07_003BCC28(obj) != 0) {
            func_L07_003BCA60(obj, 0xB);
        } else if (func_L01_00458AE0(obj, *(s32 *)(s + 0x39C)) != 0) {
            func_L07_003BCD30(obj);
        }
        break;
    case 7:
        if (func_L07_003BCC28(obj) != 0) {
            func_L07_003BCED0(obj);
        }
        break;
    case 8:
        func_L01_004576E8(obj);
        if ((func_L01_00451078(obj, s + 0x70) & 2) != 0) {
            if (*(long *)(s + 0x3A0) == -1) {
                func_L07_003BCA60(obj, 9);
            } else {
                func_L07_003BCED0(obj);
            }
        }
        break;
    case 9:
        if (func_L01_00452EC8(obj) != 0) {
            *(s16 *)(s + 0x4F6) = 0x12C;
        }
        if (func_L07_003BCC28(obj) != 0) {
            func_U_L07_003BCDC0(obj);
        } else if (fe_func_0038CB00(s + 0x4F6) != 0) {
            func_L07_003BCD78(obj);
        }
        break;
    case 11:
        if (func_L01_00452EC8(obj) != 0) {
            s32 *p = D_L07_0021D2C0[*(s32 *)(s + 0x39C)];
            s32 v;
            *(s32 **)(s + 0x214) = p;
            tmp.q = *(Quad_003BD1E8 *)(obj + 0x10);
            v = func_L06_00455BC0(&tmp, p, 1);
            *(s16 *)(s + 0x218) = v;
            *(s16 *)(s + 0x21A) = *(u16 *)p - 1;
        }
        if (func_L07_003BCC28(obj) == 0) {
            func_L07_003BCA60(obj, 9);
        } else if (func_L01_00458AE0(obj, *(s32 *)(s + 0x39C)) != 0) {
            func_L07_003BCA60(obj, 0xC);
        }
        break;
    case 12:
        if (func_L01_00452EC8(obj) != 0) {
            u8 *q = s + 0x150;
            *(u32 *)(q + 0x38) |= 0x10;
        }
        func_L01_00457440(obj, s + 0x130);
        if (func_L07_003BCC28(obj) == 0) {
            func_L07_003BCA60(obj, 9);
        } else if (fe_func_0038CB00(s + 0x4F8) != 0) {
            d = func_L01_0040C040(obj + 0x10, s + 0x130);
            if (d < 6.25f) {
                func_L07_003BCE08(obj);
            }
        }
        break;
    case 13:
    case 14:
        func_L01_004576E8(obj);
        d = func_L01_00436500(obj);
        if (d > 10.0f) {
            *(u16 *)(s + 0x4F6) += 1;
            if (*(u16 *)(s + 0x4F6) % 2 == 0) {
                func_L07_003BD070(obj);
            }
            func_L01_00402498(func_L07_003BD178, obj);
        }
        if (d > 13.0f && d < 16.0f) {
            func_L07_003BCF28(obj);
        }
        func_L01_004576E8(obj);
        if (obj[0x60] & 2) {
            func_L07_003BCE80(obj);
        }
        break;
    case 15:
        func_L01_004576E8(obj);
        if (obj[0x60] & 2) {
            func_L07_003BCA60(obj, 0xC);
        }
        break;
    case 16:
        if (func_L01_00452EC8(obj) != 0) {
            u8 *q = s + 0x150;
            s32 *p;
            s32 v;

            *(u32 *)(q + 0x38) |= 0x10;
            *(f32 *)(q + 0x20) = 0.0022222223f;
            *(f32 *)(q + 0x28) = 0.083333336f;
            *(f32 *)(q + 0x14) = 0.0034906587f;
            *(f32 *)(q + 0x24) = 0.0022222223f;
            *(f32 *)(q + 0x1C) = 0.104719765f;
            *(f32 *)(q + 0x18) = 0.0034906587f;
            p = D_L07_0021D2C0[*(s32 *)(s + 0x3A0)];
            *(s32 **)(s + 0x214) = p;
            tmp.q = *(Quad_003BD1E8 *)(obj + 0x10);
            v = func_L06_00455BC0(&tmp, p, 0);
            *(s16 *)(s + 0x218) = v;
            if ((p[0] >> 1) < (s16)v) {
                *(s16 *)(s + 0x21A) = 0;
            } else {
                *(s16 *)(s + 0x21A) = *(u16 *)p - 1;
            }
        }
        if (func_L07_003BCC28(obj) != 0) {
            *(u16 *)(s + 0x4F6) += 1;
            if (*(u16 *)(s + 0x4F6) % 2 == 0) {
                func_L07_003BD070(obj);
            }
            func_L01_00402498(func_L07_003BD178, obj);
            func_L07_003BCF28(obj);
            if (func_L01_00458AE0(obj, *(s32 *)(s + 0x3A0)) != 0) {
                func_L07_003BCA60(obj, 0x10);
            }
        } else {
            func_L07_003BCA60(obj, 7);
        }
        break;
    case 17:
        if (func_L01_00452EC8(obj) != 0) {
            u8 *q = s + 0x150;
            f32 ang;
            *(u32 *)(q + 0x38) |= 0x10;
            *(f32 *)(q + 0x20) = 0.1388889f;
            *(f32 *)(q + 0x28) = 0.16666667f;
            *(f32 *)(q + 0x14) = 0.0069813174f;
            *(f32 *)(q + 0x24) = 0.1388889f;
            *(f32 *)(q + 0x1C) = 0.41887906f;
            *(f32 *)(q + 0x18) = 0.0069813174f;
            ang = fe_func_00382538();
            tmp.v.x = fe_func_0038D098(ang) * *(f32 *)(s + 0x3A8);
            tmp.v.y = fe_func_0038D0B0(ang) * *(f32 *)(s + 0x3A8);
            tmp.v.z = 0.0f;
            vec_add_ba((vu0_v4 *)(s + 0x360), (vu0_v4 *)(D_L07_001DF500 + (*(s32 *)(s + 0x3A4) << 7) + 0x30), &tmp.v);
        }
        if (func_L07_003BCC28(obj) != 0) {
            *(u16 *)(s + 0x4F6) += 1;
            if (*(u16 *)(s + 0x4F6) % 2 == 0) {
                func_L07_003BD070(obj);
            }
            func_L01_00402498(func_L07_003BD178, obj);
            func_L07_003BCF28(obj);
            if ((func_L01_00457440(obj, s + 0x360) & 0x80) != 0) {
                func_L07_003BCA60(obj, 0x11);
            }
        } else {
            func_L07_003BCA60(obj, 7);
        }
        break;
    case 1:
    default:
        break;
    }
    func_L07_003BC670(obj, (f32 *)&saved);
}
/* localdecomp:end func_L07_003BB8B8 */
