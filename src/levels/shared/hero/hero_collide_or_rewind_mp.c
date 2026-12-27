#include "common.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L39_0062AD60 */


extern s32 hero_collision_pass_mp(HeroCollisionPassView *, s32);

/* Runs the hero's collision pass, and while it fails (up to 16 tries) steps back through his
   position history and tries from there. */
void hero_collide_or_rewind_mp(HeroCollisionPassView *ratchet) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (hero_collision_pass_mp(ratchet, i) == 1) {
            return;
        }
        if (ratchet->count >= 2) {
            ratchet->count--;
            ratchet->pos = (ratchet->pos + 31) % 32;
        }
        ratchet->cur = ((HeroCollisionPassView *)((char *)ratchet + ratchet->pos * 16))->hist[0];
    }
}
/* localdecomp:end func_L39_0062AD60 */
