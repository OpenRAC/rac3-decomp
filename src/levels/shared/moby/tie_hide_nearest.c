#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ u8 unk_12[0xC];
    /* 0x1E */ u8 unk_1E;
    /* 0x1F */ u8 unk_1F;
} TieBoundsFlags;

/* localdecomp:start func_L40_004897A8 */
extern s32 tie_nearest_in_group(void *, void *);
extern s32 tie_nearest(void *, void *);
__asm__(".extern D_L40_00241120, 16");
extern s32 *mp_local_player_count;
extern TieBoundsFlags *tie_bounds;
extern TieBoundsFlags *tie_bounds_views[];

/*
 * Finds the tie nearest a moby (`tie_nearest_in_group` in its group, else `tie_nearest`), sets bit
 * 4 of its flags and its value to 0x7F80, in the main table and in every extra local player's
 * copy.
 * @param moby the moby.
 * @param group the group.
 */
void tie_hide_nearest(struct Moby *moby, void *group) {
    s32 tie;
    s32 i, j;
    s32 *players;

    tie = tie_nearest_in_group(moby, group);
    if (tie == -1) {
        tie = tie_nearest(moby, group);
    }
    if (tie >= 0) {
        tie_bounds[tie].unk_1E |= 4;
        if (*mp_local_player_count >= 2) {
            for (i = 1; i < *mp_local_player_count; i++) {
                tie_bounds_views[i][tie].unk_1E = tie_bounds[tie].unk_1E;
            }
        }
        tie_bounds[tie].unk_10 = 0x7F80;
        players = mp_local_player_count;
        if (*players >= 2) {
            for (j = 1; j < *players; j++) {
                tie_bounds_views[j][tie].unk_10 = 0x7F80;
            }
        }
    }
}
/* localdecomp:end func_L40_004897A8 */
