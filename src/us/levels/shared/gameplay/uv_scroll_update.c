#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_0031D010 */
typedef struct {
    u8 pad00[0x30];
    f32 unk_30;
    f32 unk_34;
    u8 pad38[8];
} UvScrollEntry;

typedef struct {
    s32 index;
    f32 unk_04;
    f32 unk_08;
} UvScrollVars;

extern UvScrollEntry *uv_scroll_entries_us;

/* Scrolls the texture offsets of a table entry: in state 0 sets alpha to 0xFF, in state 1 adds
 * per-second rates to its two offsets each frame and wraps them. */
void uv_scroll_update_us(struct Moby *object) {
    struct UvScrollVars *state = object->pvar;

    switch (object->state) {
    case 0:
        object->update_dist = 0xFF;
        object->state = 1;
        break;
    case 1:
        if (state->speed_u != 0.0f) {
            uv_scroll_entries_us[state->index].unk_30 += state->speed_u * 0.0166666675f;
            while (uv_scroll_entries_us[state->index].unk_30 > 1.0f)
                uv_scroll_entries_us[state->index].unk_30 -= 1.0f;
            while (uv_scroll_entries_us[state->index].unk_30 < -1.0f)
                uv_scroll_entries_us[state->index].unk_30 += 1.0f;
        }
        if (state->speed_v != 0.0f) {
            uv_scroll_entries_us[state->index].unk_34 += state->speed_v * 0.0166666675f;
            while (uv_scroll_entries_us[state->index].unk_34 > 1.0f)
                uv_scroll_entries_us[state->index].unk_34 -= 1.0f;
            while (uv_scroll_entries_us[state->index].unk_34 < 1.0f)
                uv_scroll_entries_us[state->index].unk_34 += 1.0f;
        }
        break;
    }
}
/* localdecomp:end func_L07_0031D010 */
