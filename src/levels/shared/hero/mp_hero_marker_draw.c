#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* declared by functions of L39_0055B418.c, which this file was cut from */
extern s32 mp_last_local_player_index[];

/* localdecomp:start func_L39_0055D790 */
extern s32 mp_last_local_player_index[];
extern s32 split_screen_view_index;
extern void moby_remove(void *);

/* Draw callback of the hero marker: when `mp_last_local_player_index` is set and the current view
   (`split_screen_view_index`) is its owner's own, calls the moby removal routine on it; otherwise clears
   its flags 0x41 so that it shows. */
void mp_hero_marker_draw(u8 *marker) {
    u8 **owner_slot = *(u8 ***)(marker + 104);
    if (mp_last_local_player_index[0] != 0 && owner_slot != 0 && (*owner_slot)[9417] == split_screen_view_index) {
        moby_remove(marker);
        return;
    }
    *(u16 *)(marker + 52) &= 0xFFBE;
}
/* localdecomp:end func_L39_0055D790 */
