#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_003F3378 */
extern f32 camera_arm_drag_blends[2];
/* Sets a player's entry of the float table at `camera_arm_drag_blends` (camera setup puts 0.85 there) and
   returns the entry's address. */
f32 *camera_arm_drag_blend_set(int player, f32 value) {
    f32 *entry = &camera_arm_drag_blends[player];
    *entry = value;
    return entry;
}
/* localdecomp:end func_L01_003F3378 */

LINKER_REMNANT("asm/levels", func_L01_003F3390);
