#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00533210 */
extern void spinning_decals_draw_mp(f32, u8 *, u8 *, s32, s32);

/* Draws the target marker for the vehicle's gun when it has an auto-aim target. */
void vehicle_type3_draw_target(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 104);
    if (*(s32 *)(pvars + 356) != 0) {
        spinning_decals_draw_mp(1.0f, pvars + 288, pvars + 304, 0, 1);
    }
}
/* localdecomp:end func_L39_00533210 */
