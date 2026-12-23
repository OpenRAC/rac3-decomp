#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L21_0031BCB8 */
extern u8 hero_position[];
s32 point_in_cuboid(void *, s32, s32);
s32 point_in_shape_group(void *, s32);
void help_show_throttled(s32, s32);

/* Trigger moby: when the hero is inside the shape group given by its third pvar, calls
   `help_show_throttled`. It also tests the hero against two cuboids without using the result. */
void obani_help_zone_trigger_update(u8 *moby)
{
    s32 *pvars = *(s32 **)(moby + 0x68);

    if (*(u8 *)(moby + 0x20) == 0) {
        *(u8 *)(moby + 0x20) = 1;
        *(u8 *)(moby + 0x30) = 0xFF;
    }
    if (point_in_cuboid(hero_position, pvars[0], 0) == 0) {
        point_in_cuboid(hero_position, pvars[1], 0);
    }
    if (point_in_shape_group(hero_position, pvars[2]) != 0) {
        help_show_throttled(0xCD8, 0x1770);
    }
}
/* localdecomp:end func_L21_0031BCB8 */
