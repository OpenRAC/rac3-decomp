#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_11.h"
#include "pvars/obani_moons.h"
#include "structs/moby.h"

/* localdecomp:start func_L11_0039C3D0 */
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 unk_05;
} CuboidSaveFlagVars;
extern s32 cuboid_save_flag_offsets_obani[2];   /* the next $gp slot read in level 11 is 0x1DE008 */
extern u8 story_flags[];
extern u8 hero_position[];
extern void moby_remove(void *);
extern s32 point_in_cuboid(void *, s32, s32);

/* A one-shot save flag: removes the moby if its flag bit is already set, and sets the bit when
   the hero is inside its cuboid. */
void cuboid_save_flag_update(struct Moby *moby)
{
    struct CuboidSaveFlagVars *pvars = moby->pvar;
    u8 flag_bit = 1 << pvars->unk_05;

    if (story_flags[cuboid_save_flag_offsets_obani[pvars->unk_04]] & flag_bit) {
        moby_remove(moby);
        return;
    }
    if (point_in_cuboid(hero_position, pvars->cuboid_index, 0) != 0) {
        story_flags[cuboid_save_flag_offsets_obani[pvars->unk_04]] |= flag_bit;
    }
}
/* localdecomp:end func_L11_0039C3D0 */
