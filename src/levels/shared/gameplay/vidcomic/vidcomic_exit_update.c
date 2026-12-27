#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L33_003BD2E8 */
extern void vidcomic_exit_request_completion();
extern void vidcomic_exit_fade_hero(struct Moby *);
extern void vidcomic_exit_wait_after_fade(struct Moby *);
extern void vidcomic_exit_init(struct Moby *);
extern void vidcomic_exit_child_fade(struct Moby *);
extern void vidcomic_exit_wait_hero(struct Moby *);
extern void moby_set_state(struct Moby *, s32, s32);

/* Update of the vidcomic moby that fades the hero out and in (probably a teleporter or level
   exit): runs the handler for its state, and in state 0 initializes it and moves to state 5. */
void vidcomic_exit_update(struct Moby *moby) {
    switch (moby->state) {
    case 1:
        vidcomic_exit_request_completion(moby);
        break;
    case 2:
        vidcomic_exit_fade_hero(moby);
        break;
    case 3:
        vidcomic_exit_wait_after_fade(moby);
        break;
    case 0:
        vidcomic_exit_init(moby);
        moby_set_state(moby, 5, -1);
        break;
    case 4:
        vidcomic_exit_child_fade(moby);
        break;
    case 5:
        vidcomic_exit_wait_hero(moby);
        break;
    }
}
/* localdecomp:end func_L33_003BD2E8 */
