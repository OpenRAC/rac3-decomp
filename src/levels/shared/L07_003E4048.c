#include "common.h"

/* localdecomp:start func_L07_003E4048 */
extern void func_003C2F58(u8 *a0, s32 a1, u8 *a2);
extern void func_L01_00409B08(u8 *a0, s32 a1, s32 a2);
extern void func_L01_00409E70(u8 *a0, u8 *a1, s32 a2, s32 a3, f32 f12, f32 f13);
/* Draw callback of the shot: draws a glow at its point 0 and an arc back to a point of its trail
   history. */
void func_L07_003E4048(u8 *moby) {
    u8 point[16];
    u8 *vars;
    if (moby != 0 && moby[32] != 254 && moby[32] != 253) {
        vars = *(u8 **)(moby + 104);
        if (vars != 0) {
            func_003C2F58(moby, 0, point);
            func_L01_00409B08(point, 0x103080, 0);
            func_L01_00409E70(point, vars + 64, 0x103080, 4, 0.0f, 0.25f);
        }
    }
}
/* localdecomp:end func_L07_003E4048 */
