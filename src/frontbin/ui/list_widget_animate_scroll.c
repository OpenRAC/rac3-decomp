#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/list_widget_animate_scroll.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003BA608 */
/* Advances the list's scroll offset (+0x58) by one frame in the direction and at the speed given
   by the scroll state at +0x1C: 1 and 3 scroll one way, 2 and 4 the other, and 3 and 4 are four
   times as fast. */
void list_widget_animate_scroll(void *list) {
    f32 speed;
    f32 direction;
    s32 scroll_state;

    scroll_state = (*(s32 *)((u8 *)(list) + 0x1C));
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
    (*(f32 *)((u8 *)(list) + 0x58)) = (f32) ((*(f32 *)((u8 *)(list) + 0x58)) + (direction * speed));
}
/* localdecomp:end func_003BA608 */
