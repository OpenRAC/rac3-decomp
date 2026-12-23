#include "common.h"

/* localdecomp:start func_L30_00358618 */
extern void func_L01_004450F0(void *, s32, s32);
extern u8 D_001426E0[];
/* Takes a pending level request from the byte at D_001426E0 + 0x52 and clears it: 1, 2 or 3 put
   the controller in state 5 (completion), 4 or 2. */
void func_L30_00358618(void *controller) {
    u8 *progress = D_001426E0;
    if (progress[82] == 1) {
        func_L01_004450F0(controller, 5, -1);
    }
    if (progress[82] == 2) {
        func_L01_004450F0(controller, 4, -1);
    }
    if (progress[82] == 3) {
        func_L01_004450F0(controller, 2, -1);
    }
    progress[82] = 0;
}
/* localdecomp:end func_L30_00358618 */
