#include "common.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct { s32 pad[0x14 / 4]; s32 i14; s32 i18; } S_003C5760;
typedef struct { u8 pad[0x42]; u8 f42; u8 pad43[0x25]; S_003C5760 *p68; } O_003C5760;

/* NTSC-U counterpart of func_L03_003C5968, class 0x1D53.
 * D_001CCFD0 is declared by the original initializer context (config/us/joins.txt). */
/* localdecomp:start func_L03_003C3B00 */
extern void func_L03_003C35F8(u8 *);
extern void func_L03_003C38F8(O_003C5760 *);
extern s32 func_0039FE80(s32, s32, void *);
extern s32 D_001D545C_sda;
extern f32 D_L03_001DEDF0;
__asm__(".extern D_L03_001DEDF0, 4");
extern s32 D_L03_001DF35C;
extern s32 D_L03_001DF738;
__asm__(".extern D_L03_001DF738, 16");
extern f32 D_L03_001E92A8[];
extern u8 D_00142796[];
extern u8 D_001A4C60[];
extern u8 D_001A4BE0[];
extern u16 D_001A7E18[];
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern f32 func_0037E2A8(void);
extern void func_L01_00441FB8(void *, s32, s32);
extern f32 func_003887C8(void *, void *);
extern f32 func_00389380(f32, f32);
extern void func_L03_003C3340(void *);
extern void func_L01_0044B860(void *, void *, void *, f32, f32, f32);
extern void func_0039C710(void);
extern s32 func_0037E1D8(s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void func_L01_0050BB98(s32, s32, f32);
extern s32 func_00388398(void *);
extern void func_L01_004F12C0(void *, void *, s32, s32);
extern void func_L01_003E9730(s32, s32);
extern void func_L03_003C3FA8(void *, s32);
extern void func_L01_0044ECE0(s32, s32, s32);
extern s32 func_00399F90(void);
extern s32 func_00399C90(s32, s32);
extern void func_L01_00417F60(s32, s32);
extern void func_L01_004A6DF8(void *, s32);
extern void func_003BD360(void *);

void func_L03_003C3B00(u8 *self) {
    u8 *s3 = *(u8 **)(self + 0x68);
    u128_t tt[2];
    s32 i;
    u16 fl;

    if (s3 == 0) {
        return;
    }
    if (D_001D545C_sda != 3) {
        if (self[0x20] == 0) {
            if (D_00142796[0] != 0) {
                func_003BD360(self);
                return;
            }
            *(u128_t *)(s3 + 0x20) = *(u128_t *)(self + 0x10);
            *(f32 *)(s3 + 0x2C) = *(f32 *)(self + 0xF8);
            tt[0] = *(u128_t *)(self + 0x10);
            tt[1] = tt[0];
            ((f32 *)&tt[1])[2] = ((f32 *)&tt[1])[2] + 1.0f;
            ((f32 *)&tt[0])[2] = ((f32 *)&tt[0])[2] - 1.0f;
            if (func_003CE740(&tt[1], &tt[0], 2, self, 0) != 0) {
                *(f32 *)(self + 0x18) = D_L03_001E92A8[0] + 0.5f;
            }
            *(f32 *)(self + 0xF0) = func_0037E2A8();
            *(f32 *)(self + 0xF4) = func_0037E2A8();
            *(f32 *)(self + 0xF8) = func_0037E2A8();
            *(f32 *)(self + 0xFC) = func_0037E2A8();
            *(f32 *)(s3 + 8) = *(f32 *)(self + 0x18);
            func_L01_00441FB8(self, 1, -1);
        } else if (self[0x20] == 1) {
            if (func_003887C8(D_001A4C60, self + 0x10) <= D_L03_001DEDF0) {
                func_L03_003C35F8(self);
            }
        }
        if (self[0x20] == 1) {
            *(f32 *)(self + 0xF0) = func_00389380(*(f32 *)(self + 0xF0), 0.0349065885f);
            *(f32 *)(self + 0xF4) = func_00389380(*(f32 *)(self + 0xF4), 0.0116355289f);
            *(f32 *)(self + 0xF8) = func_00389380(*(f32 *)(self + 0xF8), 0.00581776444f);
            *(f32 *)(self + 0xFC) = func_00389380(*(f32 *)(self + 0xFC), 0.0261799414f);
            func_L03_003C3340(self);
            func_L01_0044B860(self, s3, s3 + 4, 0.25f, 0.0232710578f, *(f32 *)(s3 + 8));
            *(s16 *)(self + 0x96) = 0;
        } else if (self[0x20] == 2) {
            u8 *a = (u8 *)&D_001CCFD0;
            u8 *h1;
            u8 *h2;
            if (*(s16 *)(a + 0x76) == 0) {
                if (*(s16 *)(a + 0x9E) == 3 && *(s16 *)(a + 0x98) < 0x1B58) {
                    func_0039C710();
                }
            }
            D_L03_001DF738 = 1;
            h1 = D_001A4BE0;
            *(s16 *)(h1 + 0x1DC) = 3;
            func_L03_003C38F8((O_003C5760 *)self);
            *(u128_t *)(self + 0x10) = *(u128_t *)(h1 + 0x80);
            *(u128_t *)(self + 0xF0) = *(u128_t *)(h1 + 0x90);
            if (self[0x42] == 1) {
                if (func_0037E1D8(10) == 0) {
                    func_L03_003C3340(self);
                }
                if (self[0x60] & 2) {
                    if (self[0x43] != 0) {
                        func_003BE4F0(self, 0, 0, 0);
                    }
                    self[0x31] = 0;
                    *(u16 *)(self + 0x34) |= 1;
                    for (i = 3; i >= 0; i--) {
                        func_L03_003C3340(self);
                    }
                }
            }
            h2 = D_001A4BE0;
            if (*(s32 *)(h2 + 0xC08) & 2) {
                func_L01_0050BB98(0, 0, 30.0f);
            }
            if (self[0x42] == 0) {
                if (func_00388398(s3 + 0x7C) != 0) {
                    D_L03_001DF35C = 0;
                    func_L01_004F12C0(h2 + 0x80, h2 + 0x90, 0, 0);
                    func_L01_003E9730(0, 0);
                    func_0039FE80(0, 0, self);
                    func_L03_003C3FA8(self + 0x10, 10);
                    func_L01_0044ECE0(0x12AD, 0x1F4, 0);
                    D_00142796[0] = 1;
                    func_00399F90();
                    func_00399C90(0, -1);
                    if (D_001A7E18[(0x8000 + 0x4540) / 2] == 0) {
                        func_L01_00417F60(0x1070, 0xDF);
                    }
                    *(s32 *)(self + 0x98) = 0;
                    *(u16 *)(self + 0x34) = (*(u16 *)(self + 0x34) | 0x41) & 0xEFFF;
                    func_L01_004A6DF8(self, 1);
                    func_003BD360(self);
                }
            }
        }
    } else {
        if (self[0x20] == 0) {
        self[0x20] = 1;
        if (D_00142796[0] == 0) {
            *(u16 *)(self + 0x34) = (*(u16 *)(self + 0x34) | 0x41) & 0xEFFF;
            *(s32 *)(self + 0x98) = 0;
            func_L01_004A6DF8(self, 1);
        } else {
            u8 *o;
            *(f32 *)(self + 0xF4) = func_00389380(*(f32 *)(self + 0xF4), 1.5707964f);
            *(f32 *)(self + 0x18) = *(f32 *)(self + 0x18) + 0.35f;
            fl = *(u16 *)(self + 0x34) & 0xFFBE;
            o = *(u8 **)(self + 0x24);
            *(u16 *)(self + 0x34) = fl;
            *(u16 *)(self + 0x34) = fl | (*(u16 *)(o + 0x44) & 0x1000);
            *(s32 *)(self + 0x98) = *(s32 *)(o + 0x10);
        }
        }
    }
}
/* localdecomp:end func_L03_003C3B00 */
