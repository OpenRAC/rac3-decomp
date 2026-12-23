#include "common.h"

/* localdecomp:start func_L23_003A59A8 */
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB48(f32);
/* Spins the moby about its vertical axis: on the first frame converts the pvars turn speed from
   degrees per second to radians per frame and sets the starting yaw from degrees. */
void func_L23_003A59A8(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 0) {
        *(f32 *)vars = *(f32 *)vars * 0.017453293f * 0.020000001f;
        *(f32 *)(moby + 0xF8) = func_0038DB48(*(f32 *)(vars + 4) * 0.017453293f);
        moby[0x20] = 1;
    }
    *(f32 *)(moby + 0xF8) = func_0038DAB8(*(f32 *)(moby + 0xF8), *(f32 *)vars);
}
/* localdecomp:end func_L23_003A59A8 */
