#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L33_003BD2E8 */
extern void vidcomic_exit_request_completion();
extern void vidcomic_exit_fade_hero(u8 *);
extern void vidcomic_exit_wait_after_fade(u8 *);
extern void vidcomic_exit_init(u8 *);
extern void vidcomic_exit_child_fade(u8 *);
extern void vidcomic_exit_wait_hero(u8 *);
extern void moby_set_state(u8 *, s32, s32);

/* Update of the vidcomic moby that fades the hero out and in (probably a teleporter or level
   exit): runs the handler for its state, and in state 0 initializes it and moves to state 5. */
void vidcomic_exit_update(u8 *moby) {
    switch (moby[0x20]) {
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
