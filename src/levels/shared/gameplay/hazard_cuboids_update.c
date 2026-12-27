#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/gameplay_types.h"


/* localdecomp:start func_L04_003460F8 */
extern struct Hero hero;
extern u8 hero_position[];
extern s32 point_in_cuboid(void *, s32, s32);
extern void fade_to_black(s32);
extern void hero_death_done(void);
extern void hero_change_state_marcadia(s32, s32);

/* Update of a hazard volume moby. Its pvars list up to 32 cuboids that put the hero in state
   0x79 (or kill him when hero +0x25E4 is set, or only write 0.25 to hero +0x284C when the count
   is nonzero), and 32 more that kill him outright. */
void hazard_cuboids_update(struct Moby *moby)
{
    HazardCuboidTable *table = moby->pvar;
    s32 *kill_entries;
    struct Hero *hero_base;
    struct HazardCuboidsHeroBlock *hero_block;
    s32 i;
    s32 j;
    s32 cuboid;

    switch (moby->state) {
    case 0:
        moby->state = 1;
        moby->update_dist = 0xFF;
        break;
    case 1:
        hero_base = &hero;
        kill_entries = table->entries + 32;
        for (i = 0; i < 32; i++) {
            cuboid = table->entries[i];
            if (cuboid < 0)
                continue;
            if (point_in_cuboid(hero_position, cuboid, 0) == 0)
                continue;
            if (table->count != 0) {
                hero_base->sink_override = 0.25f;
                continue;
            }
            hero_block = hero_position - 0x80;
            if (hero_block->body_kind != 0) {
                fade_to_black(8);
                hero_death_done();
            } else if (hero_block->state != 0x79) {
                hero_change_state_marcadia(0x79, 1);
            }
        }
        for (j = 0; j < 32; j++) {
            cuboid = kill_entries[j];
            if (cuboid < 0)
                continue;
            if (point_in_cuboid(hero_position, cuboid, 0) == 0)
                continue;
            fade_to_black(8);
            hero_death_done();
        }
        break;
    }
}
/* localdecomp:end func_L04_003460F8 */
