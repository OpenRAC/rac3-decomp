#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/gui_l01_model_get_position.h"
#include "structs/shared_ui_records.h"
#include "structs/gui.h"


/* localdecomp:start func_L01_0051C5E8 */
extern s32 gui_l01_model_set_position(struct GuiElement *p, f32 a, f32 b);

extern s32 gui_l01_model_type_id_0051C5E8[];
/*
 * Sets the element's position if it is an element of type `gui_l01_model_type_id`. Returns 1 then,
 * else 0.
 */
s32 gui_l01_model_set_position(struct GuiElement *element, f32 x, f32 y) {
    if (element->methods->is_kind(element, gui_l01_model_type_id_0051C5E8[0])) {
        element->x = x;
        element->y = y;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051C5E8 */

/* localdecomp:start func_L01_0051C650 */
extern s32 gui_l01_model_type_id_0051C650;
extern void gui_element_get_position_front();
extern s32 gui_l01_model_get_position(struct GuiElement *, s32 a, s32 b);

/* Reads the element's position into the two outputs if it is an element of type `gui_l01_model_type_id`.
   Returns 1 then, else 0. */
s32 gui_l01_model_get_position(struct GuiElement *element, s32 x_out, s32 y_out) {
    if (element->methods->is_kind(element, gui_l01_model_type_id_0051C650)) {
        gui_element_get_position_front(element, x_out, y_out);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051C650 */

/* localdecomp:start func_L01_0051C6B8 */
extern s32 gui_l01_model_set_size(struct GuiElement *p, f32 a, f32 b);
extern s32 gui_l01_model_type_id_0051C6B8[];

/* Sets the element's width and height if it is an element of type `gui_l01_model_type_id`. Returns 1
   then, else 0. */
s32 gui_l01_model_set_size(struct GuiElement *element, f32 width, f32 height) {
    if (element->methods->is_kind(element, gui_l01_model_type_id_0051C6B8[0])) {
        element->width = width;
        element->height = height;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051C6B8 */
