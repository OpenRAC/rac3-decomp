#include "common.h"

/* localdecomp:start func_L21_0039DC38 */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    f32 f10;
    s32 f14;
} V_0039DC38;

extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_0038CAD0(void *);
extern f32 func_0038CF00(void *, void *);
extern void func_L21_003B2A40(void *, s32);
extern void func_L01_0046B458(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern u8 D_1A4C60[];
__asm__(".extern D_L21_001D66B0, 16");
extern u8 D_L21_001D66B0;
extern u16 *D_L21_0021B860[];
extern u8 *D_L21_001DED9C;
__asm__(".extern D_L21_001DED9C, 16");
extern s32 D_L21_001DEDD8;

/* Timed hazard cycle: waits, then, if the hero is at least a set distance away, sets off effects
   on this moby or on every group member of the same class. State 1 then hands the timer over to
   a partner moby. */
void func_L21_0039DC38(u8 *moby) {
    u8 state = moby[0x20];
    V_0039DC38 *pvars = *(V_0039DC38 **)(moby + 0x68);
    u8 *member;
    u16 *member_ref;

    switch (state) {
    case 0:
        if (pvars->f4 == -1) {
            func_L01_004450F0(moby, 2, -1);
        } else if (pvars->fC == -1) {
            pvars->f0 = (pvars->f4 * 5 + 2) / 6;
            func_L01_004450F0(moby, 3, -1);
        } else {
            pvars->f0 = (pvars->f4 * 5 + 2) / 6;
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    case 1:
        if (func_0038CAD0(pvars)) {
            func_L01_004450F0(moby, 2, -1);
            if (pvars->f10 < func_0038CF00(moby + 0x10, D_1A4C60)) {
                func_L21_003B2A40(moby, pvars->f14);
                func_L01_0046B458(moby + 0x10, 0x21, 10.0f, 15.0f, 0xAF076007, 0, 2, &D_L21_001D66B0, 0.0f, 0);
                func_L01_0046B458(moby + 0x10, 0x21, 8.0f, 12.0f, 0x7F7F7F7F, 0, 2, &D_L21_001D66B0, 0.0f, 0);
            }
            {
                u8 *partner = D_L21_001DED9C + (pvars->fC << 8);
                (*(V_0039DC38 **)(partner + 0x68))->f0 = (pvars->f8 * 5 + 2) / 6;
                partner[0x20] = state;
            }
        }
        break;
    case 3:
        if (func_0038CAD0(pvars)) {
            if (pvars->f10 < func_0038CF00(moby + 0x10, D_1A4C60)) {
                member_ref = D_L21_0021B860[moby[0x21]];
                while (moby[0x21] != 0xFF && moby[0x21] <= D_L21_001DEDD8 && member_ref != 0 &&
                       ((s16)member_ref[-1] >= 0 || member_ref == D_L21_0021B860[moby[0x21]])) {
                    member = D_L21_001DED9C + ((*member_ref & 0x7FFF) << 8);
                    if (member == 0) break;
                    if (*(s16 *)(member + 0xAA) == *(s16 *)(moby + 0xAA)) {
                        func_L21_003B2A40(member, pvars->f14);
                        func_L01_0046B458(member + 0x10, 0x21, 2.0f, 7.0f, 0xAF076007, 0, 2, &D_L21_001D66B0, 0.0f, 0);
                        func_L01_0046B458(member + 0x10, 0x21, 0.5f, 3.0f, 0x7F7F7F7F, 0, 2, &D_L21_001D66B0, 0.0f, 0);
                    }
                    member_ref++;
                }
            }
            pvars->f0 = (pvars->f4 * 5 + 2) / 6;
        }
        break;
    }
}
/* localdecomp:end func_L21_0039DC38 */
