/* NTSC-U draft of func_L03_003C3B00, the counterpart of func_L03_003C5968
 * (src/levels/shared/L03_003C5460.c), the eighth Phoenix state handler. Native form: NTSC-U names.
 *
 * The C is PAL's with NTSC's 60 Hz values (25.0f -> 30.0f, 417 -> 500, five turn rates five-sixths of
 * PAL's). Compiled alone as src/us/levels/func_L03_003C3B00.c it gives 183 differences, all one pattern:
 * retail keeps the state byte in $a1 and masks it again before each compare (`andi $v1, $a1, 0xff`), as
 * its seven sibling handlers do.
 *
 * Compiled in one unit after the two functions before it (the text of src/us/levels/func_L03_003C35F8.c,
 * then PAL's func_L03_003C5760, whose NTSC-U twin func_L03_003C38F8 matches), tools/check.py --native
 * prints MATCH (measured 2026-12-09 with the two pasted above this function under other names; that
 * file is not kept). So it needs config/us/joins.txt, which refuses it: "its PAL counterpart
 * (func_L03_003C5968) is not in a file config/levels/joins.txt lists" (tools/version_map.py,
 * native_joined_context). PAL needs no join here because the same two functions are in its own file. */
/* localdecomp:start func_L03_003C3B00 */
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
typedef struct { s32 pad[0x14 / 4]; s32 i14; s32 i18; } S_003C38F8;
typedef struct { u8 pad[0x42]; u8 f42; u8 pad43[0x25]; S_003C38F8 *p68; } O_003C38F8;
extern void func_L03_003C38F8(O_003C38F8 *o);
extern u8 D_001CCFD0[];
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
extern s32 fe_func_003D3CB0(void *, void *, s32, void *, s32);
extern f32 fe_func_00382538(void);
extern void func_L01_00441FB8(void *, s32, s32);
extern f32 fe_func_0038CF00(void *, void *);
extern f32 fe_func_0038DAB8(f32, f32);
extern void func_L03_003C3340(void *);
extern void func_L01_0044B860(void *, void *, void *, f32, f32, f32);
extern void fe_func_003A1798(void);
extern s32 fe_func_00382468(s32);
extern void fe_func_003C3A10(void *, s32, s32, s32);
extern void func_L01_0050BB98(s32, s32, f32);
extern s32 fe_func_0038CAD0(void *);
extern void func_L01_004F12C0(void *, void *, s32, s32);
extern void func_L01_003E9730(s32, s32);
extern void func_L03_003C3FA8(void *, s32);
extern void func_L01_0044ECE0(s32, s32, s32);
extern void fe_func_0039EF28(void);
extern s32 fe_func_0039EC28(s32, s32);
extern void func_L01_00417F60(s32, s32);
extern void func_L01_004A6DF8(void *, s32);
extern void fe_func_003C2880(void *);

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
                fe_func_003C2880(self);
                return;
            }
            *(u128_t *)(s3 + 0x20) = *(u128_t *)(self + 0x10);
            *(f32 *)(s3 + 0x2C) = *(f32 *)(self + 0xF8);
            tt[0] = *(u128_t *)(self + 0x10);
            tt[1] = tt[0];
            ((f32 *)&tt[1])[2] = ((f32 *)&tt[1])[2] + 1.0f;
            ((f32 *)&tt[0])[2] = ((f32 *)&tt[0])[2] - 1.0f;
            if (fe_func_003D3CB0(&tt[1], &tt[0], 2, self, 0) != 0) {
                *(f32 *)(self + 0x18) = D_L03_001E92A8[0] + 0.5f;
            }
            *(f32 *)(self + 0xF0) = fe_func_00382538();
            *(f32 *)(self + 0xF4) = fe_func_00382538();
            *(f32 *)(self + 0xF8) = fe_func_00382538();
            *(f32 *)(self + 0xFC) = fe_func_00382538();
            *(f32 *)(s3 + 8) = *(f32 *)(self + 0x18);
            func_L01_00441FB8(self, 1, -1);
        } else if (self[0x20] == 1) {
            if (fe_func_0038CF00(D_001A4C60, self + 0x10) <= D_L03_001DEDF0) {
                func_L03_003C35F8(self);
            }
        }
        if (self[0x20] == 1) {
            *(f32 *)(self + 0xF0) = fe_func_0038DAB8(*(f32 *)(self + 0xF0), 0.0349065885f);
            *(f32 *)(self + 0xF4) = fe_func_0038DAB8(*(f32 *)(self + 0xF4), 0.0116355289f);
            *(f32 *)(self + 0xF8) = fe_func_0038DAB8(*(f32 *)(self + 0xF8), 0.00581776444f);
            *(f32 *)(self + 0xFC) = fe_func_0038DAB8(*(f32 *)(self + 0xFC), 0.0261799414f);
            func_L03_003C3340(self);
            func_L01_0044B860(self, s3, s3 + 4, 0.25f, 0.0232710578f, *(f32 *)(s3 + 8));
            *(s16 *)(self + 0x96) = 0;
        } else if (self[0x20] == 2) {
            u8 *a = (u8 *)&D_001CCFD0;
            u8 *h1;
            u8 *h2;
            if (*(s16 *)(a + 0x76) == 0) {
                if (*(s16 *)(a + 0x9E) == 3 && *(s16 *)(a + 0x98) < 0x1B58) {
                    fe_func_003A1798();
                }
            }
            D_L03_001DF738 = 1;
            h1 = D_001A4BE0;
            *(s16 *)(h1 + 0x1DC) = 3;
            func_L03_003C38F8((O_003C38F8 *)self);
            *(u128_t *)(self + 0x10) = *(u128_t *)(h1 + 0x80);
            *(u128_t *)(self + 0xF0) = *(u128_t *)(h1 + 0x90);
            if (self[0x42] == 1) {
                if (fe_func_00382468(10) == 0) {
                    func_L03_003C3340(self);
                }
                if (self[0x60] & 2) {
                    if (self[0x43] != 0) {
                        fe_func_003C3A10(self, 0, 0, 0);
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
                if (fe_func_0038CAD0(s3 + 0x7C) != 0) {
                    D_L03_001DF35C = 0;
                    func_L01_004F12C0(h2 + 0x80, h2 + 0x90, 0, 0);
                    func_L01_003E9730(0, 0);
                    fe_func_003A52A0(0, 0, self);
                    func_L03_003C3FA8(self + 0x10, 10);
                    func_L01_0044ECE0(0x12AD, 0x1F4, 0);
                    D_00142796[0] = 1;
                    fe_func_0039EF28();
                    fe_func_0039EC28(0, -1);
                    if (D_001A7E18[(0x8000 + 0x4540) / 2] == 0) {
                        func_L01_00417F60(0x1070, 0xDF);
                    }
                    *(s32 *)(self + 0x98) = 0;
                    *(u16 *)(self + 0x34) = (*(u16 *)(self + 0x34) | 0x41) & 0xEFFF;
                    func_L01_004A6DF8(self, 1);
                    fe_func_003C2880(self);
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
            *(f32 *)(self + 0xF4) = fe_func_0038DAB8(*(f32 *)(self + 0xF4), 1.5707964f);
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
