#include "common.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"

/* localdecomp:start func_L39_0063E9E8 */
/*
 * Returns one of the hero's mobys by slot: 0 his own, 1 the one, 2 the held item; 0 for any other
 * slot.
 */
s32 hero_part_moby_mp(struct MpHero *hero, s32 slot) {
    if (slot == 0) {
        return (s32)hero->body_moby;
    }
    if (slot == 1) {
        return hero->unk_544;
    }
    if (slot == 2) {
        return (s32)hero->item_moby;
    }
    return 0;
}
/* localdecomp:end func_L39_0063E9E8 */
