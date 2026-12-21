#include "common.h"

/* localdecomp:start func_L39_00518830 */
void func_L01_003F1740(s32, s32, s32);
s32 func_L39_0051A3B8(s32);

/* level_hook_clear: Calls func_L39_0051A3B8(0) and func_L01_003F1740(0, 0, 0) and returns 0; a small hook used by the level code to clear a pair of state values. */
s32 func_L39_00518830(void) {
    func_L39_0051A3B8(0);
    func_L01_003F1740(0, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_00518830 */
