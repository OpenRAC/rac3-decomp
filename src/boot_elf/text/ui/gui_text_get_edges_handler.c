#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/gui_text_get_edges_handler.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern s32 front_gui_text_get_edges_handler(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4);
/* --- end of declarations from other files --- */

typedef struct { u8 b[16]; } GuiTextBoundsCopy;
extern s32 gui_text_type_id;
extern GuiTextBoundsCopy gui_root_rect;
/* localdecomp:start func_003EB628 */
/* from the US draft (nonmatching/boot_elf/`front_gui_text_get_edges_handler`.c); V16_func_003E5D08, `gui_text_type_id`
   and `gui_root_rect` are declared by the source file right above the marker. */
s32 front_gui_text_get_edges_handler(void *element, f32 *out_left, f32 *out_top, f32 *out_right, f32 *out_bottom) {
    GuiTextBoundsCopy screen_rect;
    f32 bounds[4];
    if ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, gui_text_type_id) != 0) {
        /* A text element's rectangle within `gui_root_rect` (probably the whole screen), written out
           edge by edge. */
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
/* localdecomp:end func_003EB628 */
