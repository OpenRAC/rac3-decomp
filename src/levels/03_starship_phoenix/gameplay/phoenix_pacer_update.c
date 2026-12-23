#include "common.h"

/* localdecomp:start func_L03_003D0A28 */
#include "vu0.h"
typedef int u128_003D0A28 __attribute__((mode(TI)));
extern u8 D_00142CBE[];
extern s32 D_001D6694;
extern s32 D_001A71A4[];
extern s32 D_00142C10[];
extern u8 D_001D5470[8];
extern f32 D_001DEFC0_sda[] __attribute__((section(".sdata"))); __asm__(".extern D_001DEFC0_sda, 4");
extern f32 D_001DEFD0_sda[] __attribute__((section(".sdata"))); __asm__(".extern D_001DEFD0_sda, 4");
extern void func_003C2880(void *);
extern s32 func_L01_004BA800(void);
extern void func_L03_003D0E88(u8 *);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_004561B8(void *);
extern f32 func_003824E0(f32, f32);
extern void func_0038CDF8(f32 *, f32 *, f32 *, f32);
extern s32 func_L02_003E71A8(f32, void *, void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern void func_L01_0045AA10(void *, f32);
extern s32 func_L02_00431568(void *, void *, f32, s32, f32, f32, f32);
extern s32 func_00382498(s32, s32);
extern void func_L01_0045A9F0(void *);
extern s32 func_0038CAD0(void *);
extern void func_L03_00449C30(void *, s32, s32, s32);
extern s32 func_L01_0045BDE8(void *, s32);
extern void func_L01_0045BD10(void *, f32);
extern void func_L01_0044E850(void *, void *, s32, f32, f32);
/* Update of a walking character (removed while the flag at D_00142CBE is set). It waits until
   the progress bit 0x10000 is set, then walks to random points on a line between D_001DEFC0 and
   D_001DEFD0, pausing and facing 90 degrees between them; other states follow the path at
   pvars+0x130. */
void func_L03_003D0A28(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 to_point[4];
    f32 rest_yaw;
    if (D_00142CBE[0] != 0) {
        func_003C2880(moby);
        return;
    }
    if (func_L01_004BA800() != 0 || D_001A71A4[0] == 0x65) {
        if (D_001D6694 == 2) {
            moby[0x31] = 0;
            *(u16 *)(moby + 0x34) |= 1;
        }
        return;
    }
    moby[0x31] = 1;
    *(u16 *)(moby + 0x34) &= ~1;
    switch (moby[0x20]) {
    case 0:
        func_L03_003D0E88(moby);
        if (moby[0x43] != 2) {
            func_003C3A10(moby, 2, 0, 1);
        }
        func_L01_004450F0(moby, 4, -1);
        break;
    case 1:
        if (func_L01_004561B8(moby) != 0) {
            if (moby[0x43] != 0) {
                func_003C3A10(moby, 0, 0, 1);
            }
        }
        if (D_00142C10[0] & 0x10000) {
            *(u128_003D0A28 *)(moby + 0x10) = *(u128_003D0A28 *)D_001DEFC0_sda;
            *(f32 *)(moby + 0xF8) = 1.5707964f;
            *(s32 *)(pvars + 0x68) &= ~0x10;
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    case 2:
        if (func_L01_004561B8(moby) != 0) {
            func_0038CDF8((f32 *)(pvars + 0x120), D_001DEFC0_sda, D_001DEFD0_sda, func_003824E0(0.0f, 1.0f));
            if (func_L02_003E71A8(0.5f, pvars + 0x120, moby + 0x10) != 0) {
                func_L01_004450F0(moby, 3, -1);
                break;
            }
            if (moby[0x43] != 1) {
                func_003C3A10(moby, 1, 0, 12);
            }
            vec_sub_ab(to_point, pvars + 0x120, moby + 0x10);
            *(f32 *)(pvars + 0x138) = func_0038D160(to_point[0], to_point[1]);
        }
        if (func_0038DBA0(*(f32 *)(moby + 0xF8), *(f32 *)(pvars + 0x138)) > 0.017453292f) {
            func_L01_0045AA10(moby, *(f32 *)(pvars + 0x138));
        } else {
            func_L02_00431568(moby, pvars + 0x120, *(f32 *)(pvars + 0x138), *(s32 *)(pvars + 0x68), 0.040000003f, 0.0016000001f, 0.0032000002f);
        }
        if (func_L02_003E71A8(0.2f, moby + 0x10, pvars + 0x120) != 0) {
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    case 3:
        if (func_L01_004561B8(moby) != 0) {
            *(s32 *)(pvars + 0x134) = func_00382498(0x21, 0x64);
        }
        rest_yaw = 1.5707964f;
        if (func_0038DBA0(*(f32 *)(moby + 0xF8), rest_yaw) > 0.08726646f) {
            if (moby[0x43] != 1) {
                func_003C3A10(moby, 1, 0, 12);
            }
            func_L01_0045AA10(moby, rest_yaw);
        } else {
            if (moby[0x43] != 0) {
                func_003C3A10(moby, 0, 0, 12);
            }
            func_L01_0045A9F0(moby);
        }
        if (func_0038CAD0(pvars + 0x134) != 0) {
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    case 4:
        if (func_L01_004561B8(moby) != 0) {
            func_L03_00449C30(moby, *(s32 *)(pvars + 0x130), -1, 0);
        }
        if (func_L01_0045BDE8(moby, *(s32 *)(pvars + 0x130)) == 0 && !(D_00142C10[0] & 0x10000)) {
            func_L01_0045BD10(moby, func_0038D160(*(f32 *)(pvars + 0xD0), *(f32 *)(pvars + 0xD4)));
        } else {
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    }
    /* Scales one joint up to 2.75, probably a big-head cheat. */
    if (D_001D5470[1] != 0) {
        *(f32 *)(pvars + 0x1E0) = 2.75f;
    }
    func_L01_0044E850(moby, pvars + 0x170, 6, 0.0432f, 0.43200004f);
}
/* localdecomp:end func_L03_003D0A28 */
