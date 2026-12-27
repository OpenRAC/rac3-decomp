#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_14.h"
#include "structs/moby.h"

/* localdecomp:start func_L14_003CF628 */
s32 point_in_cuboid(void *, s32, s32);
extern s8 D_00142760[];
extern u8 hero_position[];

/* Sets the byte at D_00142760 while the hero is inside the cuboid named by the first pvar word. */
void cuboid_flag_trigger_update_koros(struct Moby *moby) {
    if (point_in_cuboid(hero_position, *((s32 *)moby->pvar), 0) != 0) {
        D_00142760[0] = 1;
    }
}
/* localdecomp:end func_L14_003CF628 */
