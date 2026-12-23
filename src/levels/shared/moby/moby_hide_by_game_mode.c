#include "common.h"
#include "names/levels/data_14.h"
#include "names/levels/level_14.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L14_003CF8A0 */
extern s32 game_mode_current;
extern void moby_sounds_stop(u8 *a0, s32 a1);

/* Hides the moby and turns its collision off while the word at `game_mode_current` is 2, and restores
   both from its class otherwise. */
void moby_hide_by_game_mode(u8 *moby) {
    if (game_mode_current == 2) {
        *(s32 *)(moby + 152) = 0;
        *(u16 *)(moby + 52) = (*(u16 *)(moby + 52) | 0x41) & ~0x1000;
        moby_sounds_stop(moby, 1);
    } else {
        u8 *moby_class = *(u8 **)(moby + 36);
        *(u16 *)(moby + 52) &= ~0x41;
        *(u16 *)(moby + 52) |= *(u16 *)(moby_class + 68) & 0x1000;
        *(s32 *)(moby + 152) = *(s32 *)(moby_class + 16);
    }
}
/* localdecomp:end func_L14_003CF8A0 */
