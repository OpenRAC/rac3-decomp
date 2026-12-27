#include "common.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_0031D4C8 */
typedef struct {
    u8 pad00[0x30];
    f32 offset_u;
    f32 offset_v;
    u8 pad38[8];
} UvScrollEntry;

typedef struct {
    s32 index;
    f32 speed_u;
    f32 speed_v;
} UvScrollVars;

extern UvScrollEntry *uv_scroll_entries;

/* Moby update that scrolls entry state->index of the table `uv_scroll_entries` (probably texture
   offsets) by the two speeds in its pvars each frame, wrapping the offsets. */
void uv_scroll_update(struct Moby *moby) {
    struct UvScrollVars *vars = moby->pvar;

    switch (moby->state) {
    case 0:
        moby->update_dist = 0xFF;
        moby->state = 1;
        break;
    case 1:
        if (vars->speed_u != 0.0f) {
            uv_scroll_entries[vars->index].offset_u += vars->speed_u * 0.020000001f;
            while (uv_scroll_entries[vars->index].offset_u > 1.0f)
                uv_scroll_entries[vars->index].offset_u -= 1.0f;
            while (uv_scroll_entries[vars->index].offset_u < -1.0f)
                uv_scroll_entries[vars->index].offset_u += 1.0f;
        }
        if (vars->speed_v != 0.0f) {
            uv_scroll_entries[vars->index].offset_v += vars->speed_v * 0.020000001f;
            while (uv_scroll_entries[vars->index].offset_v > 1.0f)
                uv_scroll_entries[vars->index].offset_v -= 1.0f;
            while (uv_scroll_entries[vars->index].offset_v < 1.0f)
                uv_scroll_entries[vars->index].offset_v += 1.0f;
        }
        break;
    }
}
/* localdecomp:end func_L07_0031D4C8 */
