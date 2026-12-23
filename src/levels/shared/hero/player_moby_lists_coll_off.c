#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005FFE78 */
typedef struct PlayerListMoby { u8 pad[0x98]; s32 f98; } PlayerListMoby;
extern PlayerListMoby *player_moby_lists_mp[8][4];
/* Removes collision from every moby in the per-player lists (8 players, 4 each). */
void player_moby_lists_coll_off(void)
{
    s32 i, j;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 4; j++) {
            PlayerListMoby *moby = player_moby_lists_mp[i][j];
            if (moby != 0) moby->f98 = 0;
        }
    }
}
/* localdecomp:end func_L39_005FFE78 */
