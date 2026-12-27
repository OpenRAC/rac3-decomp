#include "common.h"
#include "names/levels/shared.h"
#include "structs/levels_records.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"

/* localdecomp:start func_L39_005B81C0 */
extern struct MpHero *hero_local_get(s32 a0);
/* Copies the 8 bytes of local hero 0's moby to the given moby, if the hero has one. */
void mp_moby_copy_hero_light(struct Moby *moby) {
    struct MpHero *ratchet = hero_local_get(0);
    if (ratchet) {
        struct Moby *ratchet_moby = (struct Moby *)ratchet->body_moby;
        if (ratchet_moby) {
            moby->light = ratchet_moby->light;
        }
    }
}
/* localdecomp:end func_L39_005B81C0 */
