#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/hero/morphed_player_list_clear.h"

/* localdecomp:start func_L39_00556C10 */
extern s32 morphed_player_list_mp[];

/* from rac4-decomp's func_004F4E58 */
/* Empties the 16-slot list of player animals. */
void morphed_player_list_clear(void) {
    s32 i;
    for (i = 15; i >= 0; i--) {
        morphed_player_list_mp[i] = 0;
    }
}
/* localdecomp:end func_L39_00556C10 */

/* localdecomp:start func_L39_00556C40 */
extern s32 morphed_player_list_mp[];

/* Returns 1 when all 16 slots of the player animal list are taken, else 0. */
s32 morphed_player_list_full(void) {
    s32 i;
    for (i = 0; i < 16; i++) {
        if (morphed_player_list_mp[i] == 0) {
            return 0;
        }
    }
    return 1;
}
/* localdecomp:end func_L39_00556C40 */

/* localdecomp:start func_L39_00556C78 */
extern s32 morphed_player_count_mp[];
extern s32 morphed_player_list_mp[];
extern s32 morphed_player_count_mp_b;
/* Removes a moby from the player animal list and stores the count, one lower if it was found. */
void morphed_player_list_remove(s32 moby) {
    s32 count = morphed_player_count_mp[0];
    s32 i = 0;
    s32 *slot = morphed_player_list_mp;
    do {
        if (*slot == moby) {
            *slot = 0;
            count--;
            break;
        }
        i++;
        slot++;
    } while (i < 16);
    morphed_player_count_mp_b = count;
}
/* localdecomp:end func_L39_00556C78 */
