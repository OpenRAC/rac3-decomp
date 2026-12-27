#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"


/* localdecomp:start func_L19_003BED90 */
extern struct Hero hero;
extern void lure_follower_init(void *);
extern void moby_reenter_state(void *);

/* Moves a moby to the given position and rotation and calls `lure_follower_init` on it; also
   restarts the state of the moby held at hero +0x1A50 and drops that reference. */
void clank_section_moby_place_thran(struct Moby *moby, vu0_q *position, vu0_q *rotation) {
    *(vu0_q *)&moby->position = *position;
    *(vu0_q *)&moby->rotation = *rotation;
    lure_follower_init(moby);
    if (hero.charge_shot_moby != 0) {
        moby_reenter_state(hero.charge_shot_moby);
        hero.charge_shot_moby = 0;
    }
}
/* localdecomp:end func_L19_003BED90 */
