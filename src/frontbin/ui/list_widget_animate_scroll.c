#include "common.h"
#include "names/frontbin.h"
#include "structs/frontbin_records.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_003BA608 */
/*
 * Advances the list's scroll offset by one frame in the direction and at the speed given by the
 * scroll state: 1 and 3 scroll one way, 2 and 4 the other, and 3 and 4 are four times as fast.
 */
void list_widget_animate_scroll(struct ListWidgetRecord2 *list) {
    f32 speed;
    f32 direction;
    s32 scroll_state;

    scroll_state = (list->scroll_state);
    speed = 0.0048076925f;
    switch (scroll_state) {                              /* irregular */
    case 1:
        direction = -1.0f;
        break;
    case 3:
        direction = -1.0f;
        speed = 0.01923077f;
        break;
    case 2:
        direction = 1.0f;
        break;
    case 4:
        direction = 1.0f;
        speed = 0.01923077f;
        break;
    default:
        direction = 0.0f;
        break;
    }
    (list->offset) = (f32) ((list->offset) + (direction * speed));
}
/* localdecomp:end func_003BA608 */
