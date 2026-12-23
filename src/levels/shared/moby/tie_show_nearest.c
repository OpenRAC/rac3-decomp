#include "common.h"
#include "names/levels/data_41.h"
#include "names/levels/level_41.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L41_0048B4B8 */
extern s32 *local_player_count_ptr;
extern u8 *tie_bounds;
extern u8 *tie_bounds_views[];
extern s32 tie_nearest_in_group(void *, s32);
extern s32 tie_nearest(void *, s32);

/* tie_show_nearest: finds the tie nearest a moby (of its group, else of all: `tie_nearest`), clears its hidden flag (+0x1E bit 2) and its colour word (+0x10 = 0x7F80) in the main table and in every split-screen copy.
 * @param moby the moby
 * @param point the model point or group */
void tie_show_nearest(void *moby, s32 point) {
    s32 tie = tie_nearest_in_group(moby, point);
    s32 j;
    s32 k;
    if (tie == -1) {
        tie = tie_nearest(moby, point);
    }
    if (tie >= 0) {
        tie_bounds[(tie << 5) + 0x1E] &= 0xFB;
    }
    if (*local_player_count_ptr >= 2) {
        for (j = 1; j < *local_player_count_ptr; j++) {
            tie_bounds_views[j][(tie << 5) + 0x1E] = tie_bounds[(tie << 5) + 0x1E];
        }
    }
    {
    s32 *cnt = local_player_count_ptr;
    *(s16 *)&tie_bounds[(tie << 5) + 0x10] = 0x7F80;
    if (*cnt >= 2) {
        for (k = 1; k < *cnt; k++) {
            *(s16 *)&tie_bounds_views[k][(tie << 5) + 0x10] = 0x7F80;
        }
    }
    }
}
/* localdecomp:end func_L41_0048B4B8 */
