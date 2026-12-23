#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_11.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L11_0039C3D0 */
typedef struct { s32 f0; u8 f4; u8 f5; } CuboidSaveFlagVars;
extern s32 cuboid_save_flag_offsets_obani[2];   /* the next $gp slot read in level 11 is 0x1DE008 */
extern u8 story_flags[];
extern u8 hero_position[];
extern void moby_remove(void *);
extern s32 point_in_cuboid(void *, s32, s32);

/* A one-shot save flag: removes the moby if its flag bit is already set, and sets the bit when
   the hero is inside its cuboid. */
void cuboid_save_flag_update(u8 *moby)
{
    CuboidSaveFlagVars *pvars = *(CuboidSaveFlagVars **)(moby + 0x68);
    u8 flag_bit = 1 << pvars->f5;

    if (story_flags[cuboid_save_flag_offsets_obani[pvars->f4]] & flag_bit) {
        moby_remove(moby);
        return;
    }
    if (point_in_cuboid(hero_position, pvars->f0, 0) != 0) {
        story_flags[cuboid_save_flag_offsets_obani[pvars->f4]] |= flag_bit;
    }
}
/* localdecomp:end func_L11_0039C3D0 */
