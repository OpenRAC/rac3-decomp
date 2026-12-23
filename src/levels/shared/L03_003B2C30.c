#include "common.h"

/* localdecomp:start func_L03_003B2C30 */
typedef int u128_003B2C30 __attribute__((mode(TI)));
extern u8 D_00142700[];
extern void func_003C2880(void *);
extern void func_0038D308(void *, void *);
extern void func_L03_003B2E38(u8 *);
extern void func_L01_004450F0(void *, s32, s32);
extern f32 func_L01_00448890(void *, f32, void *, f32, f32, f32, s32);
extern f32 func_0038DBA0(f32, f32);

/* Update of a moby that turns between two headings: state 1 swings back to its home yaw, state 2
   swings to the yaw at pvars+8 and sets pvars+4 once there. It removes itself if D_00142700 is
   set. */
void func_L03_003B2C30(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        if (D_00142700[0] != 0) {
            func_003C2880(moby);
            return;
        }
        func_0038D308(moby + 0xC0, moby + 0xF0);
        *(u128_003B2C30 *)(vars + 0x20) = *(u128_003B2C30 *)(moby + 0xC0);
        *(f32 *)(vars + 0xC) = *(f32 *)(moby + 0xF8);
        func_L03_003B2E38(moby);
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        func_L01_00448890(moby + 0xF8, *(f32 *)(vars + 0xC), vars, 0.00125663716f, 0.00251327432f, 0.146607667f, 0);
        func_0038D308(moby + 0xC0, moby + 0xF0);
        *(s32 *)(vars + 4) = 0;
        break;
    case 2:
        func_L01_00448890(moby + 0xF8, *(f32 *)(vars + 8), vars, 0.00125663716f, 0.00251327432f, 0.146607667f, 0);
        func_0038D308(moby + 0xC0, moby + 0xF0);
        *(s32 *)(vars + 4) = func_0038DBA0(*(f32 *)(moby + 0xF8), *(f32 *)(vars + 8)) < 0.05f;
        break;
    }
}
/* localdecomp:end func_L03_003B2C30 */
