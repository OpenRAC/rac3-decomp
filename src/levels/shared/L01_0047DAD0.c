#include "common.h"


/* localdecomp:start func_L01_0047DAD0 */
extern s32 D_L01_002EA00C[];
/* Sets what the pause menu does once it has closed (the action word at +0x74 of its state). */
void func_L01_0047DAD0(s32 action) {
    D_L01_002EA00C[0] = action;
}
/* localdecomp:end func_L01_0047DAD0 */
