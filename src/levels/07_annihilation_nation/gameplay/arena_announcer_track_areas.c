#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"


/* localdecomp:start func_L07_003BB360 */
extern u8 hero_position[];
s32 point_in_cuboid(void *, s32, s32);

/*
 * Records in pvars +0xA0 which of the 16 cuboids the hero has entered for the first time this
 * frame, and adds them to the seen mask.
 */
void arena_announcer_track_areas(struct Moby *moby) {
    struct ArenaAnnouncerVars *vars;
    s32 *cuboid_id;
    s32 i;

    vars = moby->pvar;
    vars->new_areas = 0;
    cuboid_id = (s32 *)vars->cuboid_id;
    i = 0;
    do {
        do {
            if (((((vars->unk_A2) >> i) ^ 1) & 1) != 0) {
                if (point_in_cuboid(hero_position, *cuboid_id, 0) != 0) {
                    vars->new_areas |= (1 << i);
                }
            }
        } while (0);
        i++;
        cuboid_id++;
    } while (i < 16);
    vars->unk_A2 |= vars->new_areas;
}
/* localdecomp:end func_L07_003BB360 */
