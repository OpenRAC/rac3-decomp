#include "common.h"

/* localdecomp:start func_L39_005E2B30 */
extern u8 D_L39_002439C5;
extern s32 func_L39_006121B0();
/* Stop callback of the match timer HUD: clears its open flag and releases GUI slot 22. */
void func_L39_005E2B30(void) {
    D_L39_002439C5 = 0;
    func_L39_006121B0(22);
}
/* localdecomp:end func_L39_005E2B30 */
