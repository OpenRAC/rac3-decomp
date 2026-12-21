#include "common.h"

/* localdecomp:start func_L39_005D8DB8 */
/*
 * Part of the per-player GUI setup (see func_L39_0067C408). If D_001D7F1C is set it selects GUI
 * context 0 (when the player count at *D_L39_00241120 is below 2) or 4, then sets flags 0x70000
 * on (func_L01_00516AA0). Returns 1 if it did, else 0.
 */
__asm__(".extern D_L39_00241120, 16");
extern u8 D_001D7F1C_sda;
extern s32 *D_L39_00241120;
extern void func_003E82F8(s32);
extern s32 func_L01_00516AA0(s32, s32, s32);

s32 func_L39_005D8DB8(void) {
    if (D_001D7F1C_sda != 0) {
        func_003E82F8(*D_L39_00241120 < 2 ? 0 : 4);
        func_L01_00516AA0(0x70000, 1, 0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_005D8DB8 */
