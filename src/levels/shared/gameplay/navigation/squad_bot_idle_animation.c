#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_003EFD50 */
/* log: first draft MATCH with the file flags (and with -mvu0-use-vf0-vf2 --as ps2as). */
extern s32 squad_bot_idle_variant_odds;
extern s32 rand_below_mp(s32);
extern void moby_anim_blend(void *, s32, s32, s32);

/* squad_bot_idle_animation: Picks the next idle animation of a squad bot when the current one has ended: usually animation 0, now and then animation 1.
 * @param a0 the bot moby.
 */
void squad_bot_idle_animation(u8 *moby) {
    if (moby[0x42] < 2 && (moby[0x60] & 2)) {
        if (rand_below_mp(squad_bot_idle_variant_odds - 1) == 0) {
            moby_anim_blend(moby, 1, 0, 0x11);
        } else if (moby[0x42] != 0) {
            moby_anim_blend(moby, 0, 0, 0x11);
        }
    }
}
/* localdecomp:end func_L40_003EFD50 */
