#include "common.h"

/* localdecomp:start func_L39_0066DD30 */
extern s32 func_L39_0061D7B0(void *);
extern void *func_L39_00662678(void *, s32, s32);
/* Returns the pending guber event of the given type for a moby's guber, or 0. A nonzero flag
   accepts only events whose byte +0x55 is set. */
void *func_L39_0066DD30(void *moby, s32 type, s32 flag) {
    void *guber = func_L39_0061D7B0(moby);
    if (guber != 0) {
        return func_L39_00662678(guber, type, flag);
    }
    return 0;
}
/* localdecomp:end func_L39_0066DD30 */
