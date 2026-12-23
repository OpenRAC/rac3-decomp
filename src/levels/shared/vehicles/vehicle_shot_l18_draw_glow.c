#include "common.h"

/* localdecomp:start func_L18_00323B20 */
extern void func_L01_00409B08(u8 *, s32, s32);

/* Draw callback: draws a glow at the moby's position unless it is being removed. */
void func_L18_00323B20(u8 *moby) {
    if (moby != 0 && moby[32] != 254 && moby[32] != 253) {
        func_L01_00409B08(moby + 16, 0x305080, 1);
    }
}
/* localdecomp:end func_L18_00323B20 */
