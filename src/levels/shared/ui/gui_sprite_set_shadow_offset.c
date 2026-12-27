#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/gui_sprite_set_shadow_offset.h"
#include "structs/shared_ui_records.h"
#include "structs/gui.h"


/* localdecomp:start func_L01_0051BD58 */

extern s32 gui_sprite_set_shadow_offset(struct GuiElement *p, f32 a, f32 b);
extern s32 gui_sprite_type_id_l01[];

/* Sets the element's drop shadow offset if it is a sprite element. Returns 1 then, else 0. */
s32 gui_sprite_set_shadow_offset(struct GuiElement *element, f32 x, f32 y) {
    if (element->methods->is_kind(element, gui_sprite_type_id_l01[0])) {
        element->shadow_x = x;
        element->shadow_y = y;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051BD58 */
