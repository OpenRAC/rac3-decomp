#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/gui_l01_frame_set_shadow_offset.h"
#include "structs/shared_ui_records.h"
#include "structs/gui.h"


/* localdecomp:start func_L01_0051C440 */

extern s32 gui_l01_frame_set_shadow_offset(struct GuiElement *p, f32 a, f32 b);
extern s32 gui_l01_frame_type_id[];

/*
 * Sets the element's drop shadow offset if it is an element of type `gui_l01_frame_type_id`.
 * Returns 1 then, else 0.
 */
s32 gui_l01_frame_set_shadow_offset(struct GuiElement *element, f32 x, f32 y) {
    if (element->methods->is_kind(element, gui_l01_frame_type_id[0])) {
        element->shadow_x = x;
        element->shadow_y = y;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051C440 */
