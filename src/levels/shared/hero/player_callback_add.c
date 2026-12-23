#include "common.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L03_003E0F30 */
extern s32 player_callback_count[2];
extern s32 player_callback_list[2];

/* Adds a callback to the player's list of up to 16, unless it is already there. */
void player_callback_add(s32 player, s32 callback) {
    s32 count = player_callback_count[player];
    s32 i;
    if (count >= 16) {
        return;
    }
    for (i = 0; i < count; i++) {
        if (callback == ((s32 (*)[16])player_callback_list)[player][i]) {
            return;
        }
    }
    *(s32 *)((u8 *)player_callback_list + (player * 64 + player_callback_count[player] * 4)) = callback;
    player_callback_count[player]++;
}
/* localdecomp:end func_L03_003E0F30 */
