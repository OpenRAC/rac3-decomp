#include "common.h"
#include "names/levels/data_20.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "structs/final_boss_records.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L20_003F09D0 */
typedef struct {
    u8 pad0[0x10];
    s32 collision;
    u8 pad14[0x44 - 0x14];
    u16 unk_44;
} MobySwapClass;
extern struct Moby *moby_array;
__asm__(".extern D_L20_001E029C, 16");
extern struct CuboidTable *cuboid_table;
__asm__(".extern D_L20_001E0380, 16");
extern void moby_sounds_stop(void *, s32);
extern void moby_set_triggered(void *, s32);
extern void hero_teleport(void *, void *, s32, s32);

/* Controller for a scripted change in the level. On its first update it hides two mobys named by
   its pvars (no collision or sounds); once a third moby is gone it triggers another, teleports
   the hero to a cuboid and brings the two hidden mobys back. */
void final_boss_moby_swap_update(struct Moby *moby) {
    struct FinalBossMobyVars *pvars = moby->pvar;

    if (moby->state == 0) {
        struct Moby *first_hidden;
        struct Moby *second_hidden;
        moby->update_dist = 0xFF;
        first_hidden = &moby_array[pvars->moby_index3];
        first_hidden->collision = 0;
        first_hidden->mode_flags = (first_hidden->mode_flags | 0x41) & ~0x1000;
        moby_sounds_stop(first_hidden, 1);
        first_hidden->mode_flags |= 2;
        second_hidden = &moby_array[pvars->moby_index4];
        second_hidden->collision = 0;
        second_hidden->mode_flags = (second_hidden->mode_flags | 0x41) & ~0x1000;
        moby_sounds_stop(second_hidden, 1);
        second_hidden->mode_flags |= 2;
        moby->state = 1;
    }
    if (moby->state == 1) {
        struct Moby *watched = &moby_array[pvars->moby_index];
        if (watched == 0 || watched->state == 0xFE || watched->state == 0xFD) {
            struct Moby *first_hidden;
            struct Moby *second_hidden;
            struct CuboidTable *cuboid;
            moby_set_triggered(&moby_array[pvars->moby_index2], 1);
            cuboid = &cuboid_table[pvars->cuboid_index];
            hero_teleport((&cuboid->pos), (&cuboid->angles_x), 0, 1);
            first_hidden = &moby_array[pvars->moby_index3];
            first_hidden->mode_flags &= ~0x41;
            first_hidden->mode_flags |= ((MobySwapClass *)first_hidden->pclass)->unk_44 & 0x1000;
            first_hidden->collision = ((MobySwapClass *)first_hidden->pclass)->collision;
            first_hidden->mode_flags &= ~2;
            second_hidden = &moby_array[pvars->moby_index4];
            second_hidden->mode_flags &= ~0x41;
            second_hidden->mode_flags |= ((MobySwapClass *)second_hidden->pclass)->unk_44 & 0x1000;
            second_hidden->collision = ((MobySwapClass *)second_hidden->pclass)->collision;
            second_hidden->mode_flags &= ~2;
            moby->state = 2;
        }
    }
}
/* localdecomp:end func_L20_003F09D0 */
