#include "common.h"
#include "names/levels/data_19.h"
#include "names/levels/level_19.h"

typedef struct SpatialTriggerActions {
    u8 pad[0x7C];
    s8 x;
    s8 y;
    s8 z;
    s8 w;
} SpatialTriggerActions;
typedef struct SpatialTriggerMobySlot {
    u8 pad[0x100];
} SpatialTriggerMobySlot;

/* localdecomp:start func_L19_00302700 */
extern SpatialTriggerMobySlot *moby_array;

/* Applies a spatial trigger's on or off actions to the moby at index. Each settings byte is
   positive, negative or zero (leave alone): x sets or clears flag bit 1, y shows or hides the
   moby and w restores or removes its collision; when enable is 0, all three act the opposite
   way. Classes of category 18 are left alone by y, and by x when enable is 0. */
void func_L19_00302700(int index, SpatialTriggerActions *settings, int enable) {
    u8 *moby = (u8 *)(moby_array + index);

    if (!moby)
        return;
    if (enable) {
        if (settings->x > 0)
            *(u16 *)(moby + 0x34) &= ~2;
        else if (settings->x < 0)
            *(u16 *)(moby + 0x34) |= 2;
        if (settings->y > 0 && (!moby || !*(u8 **)(moby + 0x24) ||
            *(u8 *)(*(u8 **)(moby + 0x24) + 0x46) != 18)) {
            moby[0x31] = 1;
            *(u16 *)(moby + 0x34) &= ~1;
        } else if (settings->y < 0 && (!moby || !*(u8 **)(moby + 0x24) ||
                   *(u8 *)(*(u8 **)(moby + 0x24) + 0x46) != 18)) {
            moby[0x31] = 0;
            *(u16 *)(moby + 0x34) |= 1;
        }
        if (settings->w > 0 && *(u8 **)(moby + 0x24))
            *(int *)(moby + 0x98) = *(int *)(*(u8 **)(moby + 0x24) + 0x10);
        else if (settings->w < 0 && *(u8 **)(moby + 0x24))
            *(int *)(moby + 0x98) = 0;
    } else {
        if (settings->x > 0 && (!*(u8 **)(moby + 0x24) ||
            *(u8 *)(*(u8 **)(moby + 0x24) + 0x46) != 18))
            *(u16 *)(moby + 0x34) |= 2;
        else if (settings->x < 0 && (!moby || !*(u8 **)(moby + 0x24) ||
                 *(u8 *)(*(u8 **)(moby + 0x24) + 0x46) != 18))
            *(u16 *)(moby + 0x34) &= ~2;
        if (settings->y > 0 && (!moby || !*(u8 **)(moby + 0x24) ||
            *(u8 *)(*(u8 **)(moby + 0x24) + 0x46) != 18)) {
            moby[0x31] = 0;
            *(u16 *)(moby + 0x34) |= 1;
        } else if (settings->y < 0 && (!moby || !*(u8 **)(moby + 0x24) ||
                   *(u8 *)(*(u8 **)(moby + 0x24) + 0x46) != 18)) {
            moby[0x31] = 1;
            *(u16 *)(moby + 0x34) &= ~1;
        }
        if (settings->w > 0)
            *(int *)(moby + 0x98) = 0;
        else if (settings->w < 0)
            *(int *)(moby + 0x98) = *(int *)(*(u8 **)(moby + 0x24) + 0x10);
    }
}
/* localdecomp:end func_L19_00302700 */
