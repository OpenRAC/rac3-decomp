#include "common.h"

/* localdecomp:start func_L03_003C6888 */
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
extern f32 D_L03_001DEE00;
__asm__(".extern D_L03_001DEE00, 4");
extern s32 D_L03_001DF2DC;
__asm__(".extern D_L03_001DF2DC, 4");
extern u8 D_00142797[];
__asm__(".extern D_00142797, 16");
extern f32 D_L03_001E9228[];
__asm__(".extern D_L03_001E9228, 16");
extern s32 D_L03_001DF6B8;
__asm__(".extern D_L03_001DF6B8, 16");
extern u8 D_001A4C60[];
#include "structs/phoenix_class.h"
extern u16 D_001A7E18[];

extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
extern f32 func_00382538(void);
extern void func_L01_004450F0(void *, s32, s32);
extern f32 func_0038CF00(void *, void *);
extern void func_L03_003C6388(u8 *);
extern f32 func_0038DAB8(f32, f32);
extern void func_L03_003C60B8();
extern void func_L01_0044EAE0(void *, void *, void *, f32, f32, f32);
extern void func_003A1798(void);
extern void func_L03_003C6680();
extern s32 func_00382468(s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_0050FB40(s32, s32, f32);
extern s32 func_0038CAD0(void *);
extern void func_L01_004F50C8(void *, void *, s32, s32);
extern void func_L01_003EB5E0(s32, s32);
extern void func_003A52A0(s32, s32, void *);
extern void func_L03_003C6D28(void *, s32);
extern void func_L01_00451F60(s32, s32, s32);
extern void func_0039EF28(void);
extern s32 func_0039EC28(s32, s32);
extern void func_L01_0041A5B0(s32, s32);
extern void func_L01_004AA7E8(void *, s32);
extern void func_003C2880(void *);

/* Updates one of a set of spinning, bobbing collectibles that are also put on show on the
   Starship Phoenix (level 3), probably trophies; D_00142797 records that this one was taken. In
   a level it starts the pickup (func_L03_003C6388) when the hero is near, then holds itself to
   the hero, shows message 0x12AE and deletes itself; on the Phoenix it only appears once taken. */
void func_L03_003C6888(u8 *moby) {
    u8 *pvars;
    u8 *help_slots;
    vu0_v4 probe_bottom;
    vu0_v4 probe_top;
    f32 k;
    s32 i;
    s32 one;

    pvars = *(u8 **)(moby + 0x68);
    if (pvars != 0) {
        if (D_001D545C_sda != 3) {
            if (moby[0x20] == 0) {
                if (D_00142797[0] != 0) {
                    goto kill;
                }
                k = 1.0f;
                *(vu0_v4 *)(pvars + 0x20) = *(vu0_v4 *)(moby + 0x10);
                *(f32 *)(pvars + 0x2C) = *(f32 *)(moby + 0xF8);
                probe_bottom = *(vu0_v4 *)(moby + 0x10);
                probe_top = *(vu0_v4 *)(moby + 0x10);
                probe_top.z += k;
                probe_bottom.z -= k;
                if (func_003D3CB0(&probe_top, &probe_bottom, 2, moby, 0) != 0) {
                    *(f32 *)(moby + 0x18) = D_L03_001E9228[0] + k;
                }
                *(f32 *)(moby + 0xF0) = func_00382538();
                *(f32 *)(moby + 0xF4) = func_00382538();
                *(f32 *)(moby + 0xF8) = func_00382538();
                *(f32 *)(moby + 0xFC) = func_00382538();
                *(f32 *)(pvars + 8) = *(f32 *)(moby + 0x18);
                func_L01_004450F0(moby, 1, -1);
            } else if (moby[0x20] == 1) {
                if (func_0038CF00(D_001A4C60, moby + 0x10) <= D_L03_001DEE00) {
                    func_L03_003C6388(moby);
                }
            }
            if (moby[0x20] == 1) {
                *(f32 *)(moby + 0xF0) = func_0038DAB8(*(f32 *)(moby + 0xF0), 0.041887905f);
                *(f32 *)(moby + 0xF4) = func_0038DAB8(*(f32 *)(moby + 0xF4), 0.013962635f);
                *(f32 *)(moby + 0xF8) = func_0038DAB8(*(f32 *)(moby + 0xF8), 0.0069813174f);
                *(f32 *)(moby + 0xFC) = func_0038DAB8(*(f32 *)(moby + 0xFC), 0.03141593f);
                func_L03_003C60B8((void *)moby);
                func_L01_0044EAE0(moby, pvars, pvars + 4, 0.25f, 0.02792527f, *(f32 *)(pvars + 8));
                *(u16 *)(moby + 0x96) = 0;
            } else if (moby[0x20] == 2) {
                if (D_001CCFD0.h76 == 0 && D_001CCFD0.h9E == 3 && D_001CCFD0.h98 < 0x1B58) {
                    func_003A1798();
                }
                one = 1;
                D_L03_001DF6B8 = one;
                ((Hero_3C4A08 *)D_001A4BE0)->f1DC = 3;
                func_L03_003C6680((void *)moby);
                *(vu0_v4 *)(moby + 0x10) = ((Hero_3C4A08 *)D_001A4BE0)->f80;
                *(vu0_v4 *)(moby + 0xF0) = ((Hero_3C4A08 *)D_001A4BE0)->f90;
                if (moby[0x42] == one) {
                    if (func_00382468(10) == 0) {
                        func_L03_003C60B8((void *)moby);
                    }
                    if (moby[0x60] & 2) {
                        if (moby[0x43] != 0) {
                            func_003C3A10(moby, 0, 0, 0);
                        }
                        moby[0x31] = 0;
                        *(u16 *)(moby + 0x34) |= 1;
                        for (i = 3; i >= 0; i--) {
                            func_L03_003C60B8((void *)moby);
                        }
                    }
                }
                if (((Hero_3C4A08 *)D_001A4BE0)->fC08 & 2) {
                    func_L01_0050FB40(0, 0, 25.0f);
                }
                if (moby[0x42] == 0) {
                    if (func_0038CAD0(pvars + 0x7C) != 0) {
                        D_L03_001DF2DC = 0;
                        func_L01_004F50C8(&((Hero_3C4A08 *)D_001A4BE0)->f80, &((Hero_3C4A08 *)D_001A4BE0)->f90, 0, 0);
                        func_L01_003EB5E0(0, 0);
                        func_003A52A0(0, 0, moby);
                        func_L03_003C6D28(moby + 0x10, 10);
                        func_L01_00451F60(0x12AE, 417, 0);
                        D_00142797[0] = 1;
                        func_0039EF28();
                        func_0039EC28(0, -1);
                        help_slots = (u8 *)D_001A7E18;
                        if (*(u16 *)(help_slots + 0xC540) == 0) {
                            func_L01_0041A5B0(0x1070, 0xDF);
                        }
                        *(s32 *)(moby + 0x98) = 0;
                        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
                        func_L01_004AA7E8(moby, 1);
                    kill:
                        func_003C2880(moby);
                    }
                }
            }
        } else if (moby[0x20] == 0) {
            moby[0x20] = 1;
            if (D_00142797[0] == 0) {
                *(s32 *)(moby + 0x98) = 0;
                *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
                func_L01_004AA7E8(moby, 1);
            } else {
                *(f32 *)(moby + 0xF4) = func_0038DAB8(*(f32 *)(moby + 0xF4), 1.5707964f);
                *(f32 *)(moby + 0x18) = *(f32 *)(moby + 0x18) + 0.35f;
                *(u16 *)(moby + 0x34) &= 0xFFBE;
                *(u16 *)(moby + 0x34) |= *(u16 *)(*(u8 **)(moby + 0x24) + 0x44) & 0x1000;
                *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
            }
        }
    }
}
/* localdecomp:end func_L03_003C6888 */
