#include "common.h"
#include "names/levels/data_14.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L14_003CF8A0 */
extern s32 game_mode_current;
extern void moby_sounds_stop(struct Moby *a0, s32 a1);

/* Hides the moby and turns its collision off while the word at `game_mode_current` is 2, and restores
   both from its class otherwise. */
void moby_hide_by_game_mode(struct Moby *moby) {
    if (game_mode_current == 2) {
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & ~0x1000;
        moby_sounds_stop(moby, 1);
    } else {
        struct MobyClass *moby_class = moby->pclass;
        moby->mode_flags &= ~0x41;
        moby->mode_flags |= moby_class->mode_flags & 0x1000;
        moby->collision = moby_class->collision;
    }
}
/* localdecomp:end func_L14_003CF8A0 */
