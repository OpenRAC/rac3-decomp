#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"
#include "pvars/obani_draco.h"
#include "structs/moby.h"

/* localdecomp:start func_L21_0031BCB8 */
extern u8 hero_position[];
s32 point_in_cuboid(void *, s32, s32);
s32 point_in_shape_group(void *, s32);
void help_show_throttled(s32, s32);

/* Trigger moby: when the hero is inside the shape group given by its third pvar, calls
   `help_show_throttled`. It also tests the hero against two cuboids without using the result. */
void obani_help_zone_trigger_update(struct Moby *moby)
{
    struct ObaniHelpZoneTriggerVars *pvars = moby->pvar;

    if (moby->state == 0) {
        moby->state = 1;
        moby->update_dist = 0xFF;
    }
    if (point_in_cuboid(hero_position, pvars->cuboid_index, 0) == 0) {
        point_in_cuboid(hero_position, pvars->cuboid_index2, 0);
    }
    if (point_in_shape_group(hero_position, pvars->zone) != 0) {
        help_show_throttled(0xCD8, 0x1770);
    }
}
/* localdecomp:end func_L21_0031BCB8 */
