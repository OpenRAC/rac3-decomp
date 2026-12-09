#include "common.h"

/* NTSC-U counterpart of func_L03_003C6888 (src/levels/shared/L03_003C6888.c), a Phoenix state
 * handler: its C with NTSC's 60 Hz values (25.0f -> 30.0f, 417 -> 500, and five turn rates
 * five-sixths of PAL's). Compiled after its class's functions (config/us/joins.txt). */

/* localdecomp:start func_L03_003C4A08 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x80];
    vu0_v4 f80;
    vu0_v4 f90;
    u8 padA0[0x1DC - 0xA0];
    s16 f1DC;
    u8 pad1DE[0xC08 - 0x1DE];
    u32 fC08;
} Hero_3C4A08;

extern u8 D_001A4BE0[];
extern s32 D_001D545C_sda;
__asm__(".extern D_001D545C_sda, 4");
extern f32 D_L03_001DEE40;
__asm__(".extern D_L03_001DEE40, 4");
extern s32 D_L03_001DF35C;
__asm__(".extern D_L03_001DF35C, 4");
extern u8 D_00142797[];
__asm__(".extern D_00142797, 16");
extern f32 D_L03_001E92A8[];
__asm__(".extern D_L03_001E92A8, 16");
extern s32 D_L03_001DF738;
__asm__(".extern D_L03_001DF738, 16");
extern u8 D_001A4C60[];
#include "structs/phoenix_class.h"
extern u16 D_001A7E18[];

extern s32 fe_func_003D3CB0(void *, void *, s32, void *, void *);
extern f32 fe_func_00382538(void);
extern void func_L01_00441FB8(void *, s32, s32);
extern f32 fe_func_0038CF00(void *, void *);
extern void func_L03_003C4508(u8 *);
extern f32 fe_func_0038DAB8(f32, f32);
extern void func_L03_003C4250();
extern void func_L01_0044B860(void *, void *, void *, f32, f32, f32);
extern void fe_func_003A1798(void);
extern void func_L03_003C4800();
extern s32 fe_func_00382468(s32);
extern void fe_func_003C3A10(void *, s32, s32, s32);
extern void func_L01_0050BB98(s32, s32, f32);
extern s32 fe_func_0038CAD0(void *);
extern void func_L01_004F12C0(void *, void *, s32, s32);
extern void func_L01_003E9730(s32, s32);
extern void fe_func_003A52A0(s32, s32, void *);
extern void func_L03_003C4EA8(void *, s32);
extern void func_L01_0044ECE0(s32, s32, s32);
extern void fe_func_0039EF28(void);
extern s32 fe_func_0039EC28(s32, s32);
extern void func_L01_00417F60(s32, s32);
extern void func_L01_004A6DF8(void *, s32);
extern void fe_func_003C2880(void *);

void func_L03_003C4A08(u8 *o) {
    u8 *st;
    u8 *sv;
    vu0_v4 v0;
    vu0_v4 v10;
    f32 k;
    s32 i;
    s32 one;

    st = *(u8 **)(o + 0x68);
    if (st != 0) {
        if (D_001D545C_sda != 3) {
            if (o[0x20] == 0) {
                if (D_00142797[0] != 0) {
                    goto kill;
                }
                k = 1.0f;
                *(vu0_v4 *)(st + 0x20) = *(vu0_v4 *)(o + 0x10);
                *(f32 *)(st + 0x2C) = *(f32 *)(o + 0xF8);
                v0 = *(vu0_v4 *)(o + 0x10);
                v10 = *(vu0_v4 *)(o + 0x10);
                v10.z += k;
                v0.z -= k;
                if (fe_func_003D3CB0(&v10, &v0, 2, o, 0) != 0) {
                    *(f32 *)(o + 0x18) = D_L03_001E92A8[0] + k;
                }
                *(f32 *)(o + 0xF0) = fe_func_00382538();
                *(f32 *)(o + 0xF4) = fe_func_00382538();
                *(f32 *)(o + 0xF8) = fe_func_00382538();
                *(f32 *)(o + 0xFC) = fe_func_00382538();
                *(f32 *)(st + 8) = *(f32 *)(o + 0x18);
                func_L01_00441FB8(o, 1, -1);
            } else if (o[0x20] == 1) {
                if (fe_func_0038CF00(D_001A4C60, o + 0x10) <= D_L03_001DEE40) {
                    func_L03_003C4508(o);
                }
            }
            if (o[0x20] == 1) {
                *(f32 *)(o + 0xF0) = fe_func_0038DAB8(*(f32 *)(o + 0xF0), 0.03490659f);
                *(f32 *)(o + 0xF4) = fe_func_0038DAB8(*(f32 *)(o + 0xF4), 0.011635529f);
                *(f32 *)(o + 0xF8) = fe_func_0038DAB8(*(f32 *)(o + 0xF8), 0.0058177644f);
                *(f32 *)(o + 0xFC) = fe_func_0038DAB8(*(f32 *)(o + 0xFC), 0.026179941f);
                func_L03_003C4250((void *)o);
                func_L01_0044B860(o, st, st + 4, 0.25f, 0.023271058f, *(f32 *)(st + 8));
                *(u16 *)(o + 0x96) = 0;
            } else if (o[0x20] == 2) {
                if (D_001CCFD0.h76 == 0 && D_001CCFD0.h9E == 3 && D_001CCFD0.h98 < 0x1B58) {
                    fe_func_003A1798();
                }
                one = 1;
                D_L03_001DF738 = one;
                ((Hero_3C4A08 *)D_001A4BE0)->f1DC = 3;
                func_L03_003C4800((void *)o);
                *(vu0_v4 *)(o + 0x10) = ((Hero_3C4A08 *)D_001A4BE0)->f80;
                *(vu0_v4 *)(o + 0xF0) = ((Hero_3C4A08 *)D_001A4BE0)->f90;
                if (o[0x42] == one) {
                    if (fe_func_00382468(10) == 0) {
                        func_L03_003C4250((void *)o);
                    }
                    if (o[0x60] & 2) {
                        if (o[0x43] != 0) {
                            fe_func_003C3A10(o, 0, 0, 0);
                        }
                        o[0x31] = 0;
                        *(u16 *)(o + 0x34) |= 1;
                        for (i = 3; i >= 0; i--) {
                            func_L03_003C4250((void *)o);
                        }
                    }
                }
                if (((Hero_3C4A08 *)D_001A4BE0)->fC08 & 2) {
                    func_L01_0050BB98(0, 0, 30.0f);
                }
                if (o[0x42] == 0) {
                    if (fe_func_0038CAD0(st + 0x7C) != 0) {
                        D_L03_001DF35C = 0;
                        func_L01_004F12C0(&((Hero_3C4A08 *)D_001A4BE0)->f80, &((Hero_3C4A08 *)D_001A4BE0)->f90, 0, 0);
                        func_L01_003E9730(0, 0);
                        fe_func_003A52A0(0, 0, o);
                        func_L03_003C4EA8(o + 0x10, 10);
                        func_L01_0044ECE0(0x12AE, 500, 0);
                        D_00142797[0] = 1;
                        fe_func_0039EF28();
                        fe_func_0039EC28(0, -1);
                        sv = (u8 *)D_001A7E18;
                        if (*(u16 *)(sv + 0xC540) == 0) {
                            func_L01_00417F60(0x1070, 0xDF);
                        }
                        *(s32 *)(o + 0x98) = 0;
                        *(u16 *)(o + 0x34) = (*(u16 *)(o + 0x34) | 0x41) & 0xEFFF;
                        func_L01_004A6DF8(o, 1);
                    kill:
                        fe_func_003C2880(o);
                    }
                }
            }
        } else if (o[0x20] == 0) {
            o[0x20] = 1;
            if (D_00142797[0] == 0) {
                *(s32 *)(o + 0x98) = 0;
                *(u16 *)(o + 0x34) = (*(u16 *)(o + 0x34) | 0x41) & 0xEFFF;
                func_L01_004A6DF8(o, 1);
            } else {
                *(f32 *)(o + 0xF4) = fe_func_0038DAB8(*(f32 *)(o + 0xF4), 1.5707964f);
                *(f32 *)(o + 0x18) = *(f32 *)(o + 0x18) + 0.35f;
                *(u16 *)(o + 0x34) &= 0xFFBE;
                *(u16 *)(o + 0x34) |= *(u16 *)(*(u8 **)(o + 0x24) + 0x44) & 0x1000;
                *(s32 *)(o + 0x98) = *(s32 *)(*(u8 **)(o + 0x24) + 0x10);
            }
        }
    }
}
/* localdecomp:end func_L03_003C4A08 */
