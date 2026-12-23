#include "common.h"

/* localdecomp:start func_L21_003AB440 */
void func_L01_004450F0(s32, s32, s32);
/* Unless the moby is in state 6, moves it to state variant + 1, keeping its substate. */
void func_L21_003AB440(void *moby, s32 variant) {
    if ((*(u8 *)((u8 *)moby + 0x20)) != 6) {
        func_L01_004450F0((s32) moby, variant + 1, -1);
    }
}
/* localdecomp:end func_L21_003AB440 */
