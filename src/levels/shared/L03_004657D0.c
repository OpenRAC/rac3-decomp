#include "common.h"

/* localdecomp:start func_L03_004657D0 */
extern s32 D_L03_0021D8C0[];
extern void func_L01_00477998(s32);
/* Passes spline i to the spline sampler func_L01_00477998 and returns 0; returns -1 when i is -1
   or has no spline. The sampler's other arguments are whatever the caller left in registers. */
s32 func_L03_004657D0(s32 index) {
    if (index != -1 && D_L03_0021D8C0[index] != 0) {
        func_L01_00477998(D_L03_0021D8C0[index]);
        return 0;
    }
    return -1;
}
/* localdecomp:end func_L03_004657D0 */
