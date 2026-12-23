#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L07_0031D010 */
typedef struct {
    u8 pad00[0x30];
    f32 f30;
    f32 f34;
    u8 pad38[8];
} UvScrollEntry;

typedef struct {
    s32 index;
    f32 f4;
    f32 f8;
} UvScrollVars;

extern UvScrollEntry *uv_scroll_entries_us;

/* Scrolls the texture offsets of a table entry: in state 0 sets alpha to 0xFF, in state 1 adds
 * per-second rates to its two offsets each frame and wraps them. */
void uv_scroll_update(char *object) {
    UvScrollVars *state = *(UvScrollVars **)(object + 0x68);

    switch (*(u8 *)(object + 0x20)) {
    case 0:
        *(u8 *)(object + 0x30) = 0xFF;
        *(u8 *)(object + 0x20) = 1;
        break;
    case 1:
        if (state->f4 != 0.0f) {
            uv_scroll_entries_us[state->index].f30 += state->f4 * 0.0166666675f;
            while (uv_scroll_entries_us[state->index].f30 > 1.0f)
                uv_scroll_entries_us[state->index].f30 -= 1.0f;
            while (uv_scroll_entries_us[state->index].f30 < -1.0f)
                uv_scroll_entries_us[state->index].f30 += 1.0f;
        }
        if (state->f8 != 0.0f) {
            uv_scroll_entries_us[state->index].f34 += state->f8 * 0.0166666675f;
            while (uv_scroll_entries_us[state->index].f34 > 1.0f)
                uv_scroll_entries_us[state->index].f34 -= 1.0f;
            while (uv_scroll_entries_us[state->index].f34 < 1.0f)
                uv_scroll_entries_us[state->index].f34 += 1.0f;
        }
        break;
    }
}
/* localdecomp:end func_L07_0031D010 */
