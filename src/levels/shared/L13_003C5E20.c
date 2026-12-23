#include "common.h"

/* localdecomp:start func_L13_003C5E20 */
extern void func_003C2F58(u8 *a0, s32 a1, u8 *a2);
extern void func_L01_00409B08(u8 *a0, s32 a1, s32 a2);
extern void func_L01_00409E70(u8 *a0, u8 *a1, s32 a2, s32 a3, f32 f12, f32 f13);
/* Draw callback of the homing projectile: draws a glowing arc from joint 0 back along the stored
   trail points. */
void func_L13_003C5E20(u8 *moby) {
    u8 tip_pos[16];
    u8 *pvars;
    if (moby != 0 && moby[32] != 254 && moby[32] != 253) {
        pvars = *(u8 **)(moby + 104);
        if (pvars != 0) {
            func_003C2F58(moby, 0, tip_pos);
            func_L01_00409B08(tip_pos, 0x103080, 0);
            func_L01_00409E70(tip_pos, pvars + 48, 0x103080, 4, 0.0f, 0.25f);
        }
    }
}
/* localdecomp:end func_L13_003C5E20 */
