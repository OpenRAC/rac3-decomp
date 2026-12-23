#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/walker_below_zone_height.h"

/* localdecomp:start func_L01_0045D158 */
extern s32 moby_reaction_vars(u8 *);
extern f32 gravity_height_at(u8 *);
extern s32 level_custom_gravity __attribute__((section(".sdata")));

/* Returns 1 when the moby, while above its ground, is more than 0.5 below the height of its zone
   (probably the water surface). */
s32 walker_below_zone_height(u8 *moby, u8 *walker) {
    u8 *zone;
    s32 submerged;
    f32 height;
    if (*(f32 *)(moby + 0x18) <= *(f32 *)(walker + 0x90)) {
        return 0;
    }
    zone = moby_reaction_vars(moby);
    if (zone == 0) {
        return 0;
    }
    submerged = 0;
    if (level_custom_gravity != 0) {
        height = gravity_height_at(moby + 0x10);
        if (height < *(f32 *)(zone + 0x40) - 0.5f) {
            submerged = 1;
        }
    } else {
        height = *(f32 *)(moby + 0x18);
        if (height < *(f32 *)(zone + 0x40) - 0.5f) {
            submerged = 1;
        }
    }
    return submerged;
}
/* localdecomp:end func_L01_0045D158 */
