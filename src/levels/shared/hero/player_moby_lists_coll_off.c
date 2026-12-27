#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L39_005FFE78 */
extern struct Moby *player_moby_lists_mp[8][4];
/* Removes collision from every moby in the per-player lists (8 players, 4 each). */
void player_moby_lists_coll_off(void)
{
    s32 i, j;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 4; j++) {
            struct Moby *moby = player_moby_lists_mp[i][j];
            if (moby != 0) moby->collision = 0;
        }
    }
}
/* localdecomp:end func_L39_005FFE78 */
