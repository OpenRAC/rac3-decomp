#include "common.h"

/* localdecomp:start func_L30_00321070 */
/* Stores a value in the float at pvars +0xF4 of the moby, if it and its pvars exist. */
void func_L30_00321070(void *moby, f32 value) {
    void *pvars;

    if (moby != 0) {
        pvars = *(void **)((u8 *)moby + 0x68);
        if (pvars != 0) {
            *(f32 *)((u8 *)pvars + 0xF4) = value;
        }
    }
}
/* localdecomp:end func_L30_00321070 */
