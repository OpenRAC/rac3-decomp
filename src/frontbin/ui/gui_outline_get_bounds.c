#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/gui_outline_get_bounds.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 gui_outline_get_bounds(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4);
/* --- end of declarations from other files --- */

typedef struct { u8 b[16]; } GuiFrameBoundsCopy;
extern s32 gui_outline_class_id;
extern GuiFrameBoundsCopy gui_root_rect;
/* localdecomp:start func_003ECBA0 */
/* If the element is an outline, returns its left, top, right and bottom inside the full screen
   and returns 1; otherwise returns 0. */
s32 gui_outline_get_bounds(void *element, f32 *out_left, f32 *out_top, f32 *out_right, f32 *out_bottom) {
    GuiFrameBoundsCopy screen_rect;
    f32 bounds[4];
    if ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, gui_outline_class_id) != 0) {
        screen_rect = gui_root_rect;
        (*(s32 (**)(void *, void *, f32 *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x20))(element, &screen_rect, bounds, 1);
        *out_left = bounds[0];
        *out_top = bounds[1];
        *out_right = bounds[2];
        *out_bottom = bounds[3];
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECBA0 */
