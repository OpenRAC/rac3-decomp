#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L40_003EFD50 */
extern s32 squad_bot_idle_variant_odds;
extern s32 rand_below_mp(s32);
extern void moby_anim_blend(void *, s32, s32, s32);

/*
 * Picks the next idle animation of a squad bot when the current one has ended: usually animation
 * 0, now and then animation 1.
 * @param a0 the bot moby.
 */
void squad_bot_idle_animation(struct Moby *moby) {
    if (moby->prev_seq < 2 && (moby->anim_flags & 2)) {
        if (rand_below_mp(squad_bot_idle_variant_odds - 1) == 0) {
            moby_anim_blend(moby, 1, 0, 0x11);
        } else if (moby->prev_seq != 0) {
            moby_anim_blend(moby, 0, 0, 0x11);
        }
    }
}
/* localdecomp:end func_L40_003EFD50 */
