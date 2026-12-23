#include "common.h"
#include "names/levels/data_41.h"
#include "names/levels/level_41.h"
#include "names/levels/shared.h"

typedef struct {
    u8 pad0[0x10];
    f32 x, y, z;
    u8 pad1c[0x34 - 0x1C];
    u16 flags;
} TiePlacedMoby;
typedef struct {
    u8 pad0[0x30];
    f32 x, y, z;
    u8 pad3c[4];
} TiePositionRow;
typedef struct {
    u8 pad0[0x10];
    u16 w;
    u8 pad12[0x0E];
} TieValueSlot;

/* localdecomp:start func_L41_0048B8C0 */
extern s32 tie_nearest(void *);
extern void instance_update_bounds(s32, s32);
__asm__(".extern D_L41_002490FC, 16");
extern TiePositionRow *tie_instances;
__asm__(".extern D_L41_002490F4, 16");
extern TieValueSlot *tie_bounds;
extern TieValueSlot *tie_bounds_views[];
__asm__(".extern D_L41_00241120, 16");
extern s32 *mp_local_player_count;

/* tie_place_at_moby_mp: finds the tie nearest a moby (`tie_nearest`), makes the moby visible, copies its position into the tie's matrix, sets the tie's colour word to 0x7F80 for every local player and updates its bounds (`instance_update_bounds`). The twin of tie_hide_nearest.
 * @param o the moby.
 */
void tie_place_at_moby_mp(TiePlacedMoby *moby)
{
    s32 tie;
    s32 i;
    TiePositionRow *position_row;
    s32 *players;

    tie = tie_nearest(moby);
    if (tie == -1) {
        return;
    }
    moby->flags |= 0x41;
    position_row = &tie_instances[tie];
    position_row->x = moby->x;
    position_row->y = moby->y;
    position_row->z = moby->z;
    tie_bounds[tie].w = 0x7F80;
    players = mp_local_player_count;
    if (*players >= 2) {
        for (i = 1; i < *players; i++) {
            tie_bounds_views[i][tie].w = 0x7F80;
        }
    }
    instance_update_bounds(tie, 1);
}
/* localdecomp:end func_L41_0048B8C0 */
