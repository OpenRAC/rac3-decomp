#include "common.h"

/* localdecomp:start func_L39_005A5B10 */
typedef struct { u8 pad0[0x15C]; s32 state; s32 step; s32 queued_state; s32 queued_port; s32 error_code; } S_005A5B10;
extern S_005A5B10 D_001A43E0;
extern s32 D_L39_002403FC;
extern s32 D_L39_002403F8;
/* Waits for the load to finish (save screen state 23): goes to the load failed message (22) on
   an error, otherwise to state 2. */
void func_L39_005A5B10(void) {
    D_L39_002403FC &= ~4;
    if (D_001A43E0.state == 2 && D_001A43E0.queued_state < 0) {
        if (D_001A43E0.error_code != 0) {
            D_L39_002403FC |= 0x40;
            D_L39_002403F8 = 0x16;
        } else {
            D_L39_002403F8 = 2;
        }
    }
}
/* localdecomp:end func_L39_005A5B10 */
