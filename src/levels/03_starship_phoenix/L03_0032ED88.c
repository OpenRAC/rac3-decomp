#include "common.h"

/* localdecomp:start func_L03_0032ED88 */
extern u8 *D_L03_001DF99C;
extern void func_L03_00399CE0(u8 *);

/* Resets all eight enemy spawners of the challenge console. */
void func_L03_0032ED88(u8 *console) {
    s32 *spawner_index = (s32 *)(*(u8 **)(console + 0x68) + 0x60);
    s32 i;

    for (i = 7; i >= 0; i--) {
        func_L03_00399CE0(D_L03_001DF99C + (*spawner_index++ << 8));
    }
}
/* localdecomp:end func_L03_0032ED88 */
