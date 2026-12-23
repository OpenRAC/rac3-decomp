#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"

/* localdecomp:start func_L23_003A59A8 */
extern f32 angle_add(f32, f32);
extern f32 angle_wrap_front(f32);
/* Spins the moby about its vertical axis: on the first frame converts the pvars turn speed from
   degrees per second to radians per frame and sets the starting yaw from degrees. */
void moby_spin_update_holostar(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 0) {
        *(f32 *)vars = *(f32 *)vars * 0.017453293f * 0.020000001f;
        *(f32 *)(moby + 0xF8) = angle_wrap_front(*(f32 *)(vars + 4) * 0.017453293f);
        moby[0x20] = 1;
    }
    *(f32 *)(moby + 0xF8) = angle_add(*(f32 *)(moby + 0xF8), *(f32 *)vars);
}
/* localdecomp:end func_L23_003A59A8 */
