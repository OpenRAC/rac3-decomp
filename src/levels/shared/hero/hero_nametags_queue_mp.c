#include "common.h"

/* localdecomp:start func_L39_00634F38 */
extern u8 func_L39_00635270[];
extern void func_L01_00404A10(void *a0, s32 a1);
/* Queues func_L39_00635270 as a draw callback on the hero's body moby, once, when the byte at
   +0x1A14 is set. */
void func_L39_00634F38(u8 *hero) {
    if (hero[6676] && *(s16 *)(hero + 6626) == 0) {
        *(s16 *)(hero + 6626) = 1;
        func_L01_00404A10(func_L39_00635270, *(s32 *)(hero + 9508));
    }
}
/* localdecomp:end func_L39_00634F38 */
