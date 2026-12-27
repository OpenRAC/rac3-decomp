#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"

/* localdecomp:start func_L01_0050B3C0 */
extern struct Hero hero_us;
extern s32 hero_back_pick(s32, s32 *, s32 *);
extern void moby_anim_blend_us(void *, s32, s32, s32);

/*
 * Blends the two back-item mobys on the hero to the animation values chosen by hero_back_pick,
 * using moby_anim_blend; does nothing unless both exist and the first is in the expected state.
 */
void clank_fidget_us(void) {
    struct Hero *base = &hero_us;
    u8 *first = base->item_slots[3].moby;
    u8 *second = base->item_slots[3].moby2;
    s32 values[2];
    if (first == 0 || second == 0 || first[67] != 1) {
        return;
    }
    if (hero_back_pick(0, values, values + 1) == 0) {
        return;
    }
    moby_anim_blend_us(first, values[0], 0, 7);
    moby_anim_blend_us(second, values[1], 0, 7);
}
/* localdecomp:end func_L01_0050B3C0 */
