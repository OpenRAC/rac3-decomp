#include "common.h"
#include "names/levels/data_19.h"
#include "names/levels/level_19.h"
#include "structs/moby.h"

typedef struct SpatialTriggerActions {
    u8 pad[0x7C];
    s8 x;
    s8 y;
    s8 z;
    s8 w;
} SpatialTriggerActions;

/* localdecomp:start func_L19_00302700 */
extern struct Moby *moby_array;

/* Applies a spatial trigger's on or off actions to the moby at index. Each settings byte is
   positive, negative or zero (leave alone): x sets or clears flag bit 1, y shows or hides the
   moby and w restores or removes its collision; when enable is 0, all three act the opposite
   way. Classes of category 18 are left alone by y, and by x when enable is 0. */
void apply_spatial_trigger_object_settings(int index, SpatialTriggerActions *settings, int enable) {
    struct Moby *moby = (moby_array + index);

    if (!moby)
        return;
    if (enable) {
        if (settings->x > 0)
            moby->mode_flags &= ~2;
        else if (settings->x < 0)
            moby->mode_flags |= 2;
        if (settings->y > 0 && (!moby || !moby->pclass ||
            moby->pclass->kind != 18)) {
            moby->in_view = 1;
            moby->mode_flags &= ~1;
        } else if (settings->y < 0 && (!moby || !moby->pclass ||
                   moby->pclass->kind != 18)) {
            moby->in_view = 0;
            moby->mode_flags |= 1;
        }
        if (settings->w > 0 && moby->pclass)
            moby->collision = moby->pclass->collision;
        else if (settings->w < 0 && moby->pclass)
            moby->collision = 0;
    } else {
        if (settings->x > 0 && (!moby->pclass ||
            moby->pclass->kind != 18))
            moby->mode_flags |= 2;
        else if (settings->x < 0 && (!moby || !moby->pclass ||
                 moby->pclass->kind != 18))
            moby->mode_flags &= ~2;
        if (settings->y > 0 && (!moby || !moby->pclass ||
            moby->pclass->kind != 18)) {
            moby->in_view = 0;
            moby->mode_flags |= 1;
        } else if (settings->y < 0 && (!moby || !moby->pclass ||
                   moby->pclass->kind != 18)) {
            moby->in_view = 1;
            moby->mode_flags &= ~1;
        }
        if (settings->w > 0)
            moby->collision = 0;
        else if (settings->w < 0)
            moby->collision = moby->pclass->collision;
    }
}
/* localdecomp:end func_L19_00302700 */
