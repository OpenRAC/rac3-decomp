#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/gui_text_get_edges_handler.h"
#include "structs/gui.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 front_gui_text_get_edges_handler(struct GuiElement *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4);

extern s32 gui_text_type_id;
extern GuiSpriteBoundsCopy gui_root_rect;
/* localdecomp:start func_003EB628 */
s32 front_gui_text_get_edges_handler(struct GuiElement *element, f32 *out_left, f32 *out_top, f32 *out_right, f32 *out_bottom) {
    GuiSpriteBoundsCopy screen_rect;
    f32 bounds[4];
    if (element->methods->is_kind(element, gui_text_type_id) != 0) {
        /* A text element's rectangle within `gui_root_rect` (probably the whole screen), written out
           edge by edge. */
        screen_rect = gui_root_rect;
        element->methods->get_bounds(element, &screen_rect, bounds, 1);
        *out_left = bounds[0];
        *out_top = bounds[1];
        *out_right = bounds[2];
        *out_bottom = bounds[3];
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EB628 */
