#include "common.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L03_003B2E38 */
extern void moby_set_state(void *, s32, s32);

/* Records the point ahead of the moby, resets its target yaw to the home yaw and enters state 1. */
void moby_reset_heading(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    vec_add_ab(vars + 0x10, moby + 0x10, vars + 0x20);
    *(f32 *)(vars + 8) = *(f32 *)(vars + 0xC);
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L03_003B2E38 */
