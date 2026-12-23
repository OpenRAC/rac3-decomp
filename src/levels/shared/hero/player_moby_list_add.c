#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00554D98 */
extern s32 player_moby_lists_mp[];

/* Puts a moby in the first free one of the player's four slots in `player_moby_lists_mp`; does nothing
   when all are taken. */
void player_moby_list_add(s32 moby, s32 player) {
    s32 *slot;
    s32 i;
    slot = player_moby_lists_mp + player * 4;
    for (i = 0; i < 4; i++) {
        if (*slot == 0) {
            *slot = moby;
            return;
        }
        slot++;
    }
}
/* localdecomp:end func_L39_00554D98 */

/* localdecomp:start func_L39_00554DD8 */
extern s32 player_moby_lists_mp[];

/* Returns 1 when all four of the player's moby slots are taken, else 0. */
s32 player_moby_list_full(s32 player) {
    s32 *slot;
    s32 i;
    slot = player_moby_lists_mp + player * 4;
    for (i = 0; i < 4; i++) {
        if (*slot == 0) {
            return 0;
        }
        slot++;
    }
    return 1;
}
/* localdecomp:end func_L39_00554DD8 */

/* localdecomp:start func_L39_00554E18 */
extern s32 player_moby_lists_mp[];

/* Removes a moby from the player's four slots. Returns 1 if it was there, else 0. */
s32 player_moby_list_remove(s32 moby, s32 player) {
    s32 *slot;
    s32 i;
    slot = player_moby_lists_mp + player * 4;
    for (i = 0; i < 4; i++) {
        if (*slot == moby) {
            *slot = 0;
            return 1;
        }
        slot++;
    }
    return 0;
}
/* localdecomp:end func_L39_00554E18 */
