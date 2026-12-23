#include "common.h"
#include "names/levels/data_20.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L20_003F09D0 */
typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x44 - 0x14];
    u16 f44;
} MobySwapClass;
typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[3];
    MobySwapClass *pclass;
    u8 pad28[0x30 - 0x28];
    u8 f30;
    u8 pad31[3];
    u16 flags;
    u8 pad36[0x68 - 0x36];
    s32 *pvar;
    u8 pad6c[0x98 - 0x6C];
    s32 f98;
    u8 pad9c[0x100 - 0x9C];
} MobySwapMoby;
typedef struct {
    u8 pad[0x30];
    u8 a[0x40];
    u8 b[0x10];
} MobySwapCuboid;
extern MobySwapMoby *moby_array;
__asm__(".extern D_L20_001E029C, 16");
extern MobySwapCuboid *cuboid_table;
__asm__(".extern D_L20_001E0380, 16");
extern void moby_sounds_stop(void *, s32);
extern void moby_set_triggered(void *, s32);
extern void hero_teleport(void *, void *, s32, s32);

/* Controller for a scripted change in the level. On its first update it hides two mobys named by
   its pvars (no collision or sounds); once a third moby is gone it triggers another, teleports
   the hero to a cuboid and brings the two hidden mobys back. */
void final_boss_moby_swap_update(MobySwapMoby *moby) {
    s32 *pvars = moby->pvar;

    if (moby->state == 0) {
        MobySwapMoby *first_hidden;
        MobySwapMoby *second_hidden;
        moby->f30 = 0xFF;
        first_hidden = &moby_array[pvars[3]];
        first_hidden->f98 = 0;
        first_hidden->flags = (first_hidden->flags | 0x41) & ~0x1000;
        moby_sounds_stop(first_hidden, 1);
        first_hidden->flags |= 2;
        second_hidden = &moby_array[pvars[4]];
        second_hidden->f98 = 0;
        second_hidden->flags = (second_hidden->flags | 0x41) & ~0x1000;
        moby_sounds_stop(second_hidden, 1);
        second_hidden->flags |= 2;
        moby->state = 1;
    }
    if (moby->state == 1) {
        MobySwapMoby *watched = &moby_array[pvars[0]];
        if (watched == 0 || watched->state == 0xFE || watched->state == 0xFD) {
            MobySwapMoby *first_hidden;
            MobySwapMoby *second_hidden;
            MobySwapCuboid *cuboid;
            moby_set_triggered(&moby_array[pvars[1]], 1);
            cuboid = &cuboid_table[pvars[2]];
            hero_teleport(cuboid->a, cuboid->b, 0, 1);
            first_hidden = &moby_array[pvars[3]];
            first_hidden->flags &= ~0x41;
            first_hidden->flags |= first_hidden->pclass->f44 & 0x1000;
            first_hidden->f98 = first_hidden->pclass->f10;
            first_hidden->flags &= ~2;
            second_hidden = &moby_array[pvars[4]];
            second_hidden->flags &= ~0x41;
            second_hidden->flags |= second_hidden->pclass->f44 & 0x1000;
            second_hidden->f98 = second_hidden->pclass->f10;
            second_hidden->flags &= ~2;
            moby->state = 2;
        }
    }
}
/* localdecomp:end func_L20_003F09D0 */
