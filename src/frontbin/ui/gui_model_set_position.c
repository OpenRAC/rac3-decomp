#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/gui_model_set_position.h"
#include "structs/frontbin_records.h"
#include "structs/boot_elf_records.h"
#include "structs/shared_ui_records.h"
#include "structs/gui.h"
#include "structs/ui_types.h"
#include "structs/gui_handlers.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 gui_model_set_source();
/* --- end of declarations from other files --- */

extern s32 gui_frame_set_thickness_front(struct GuiModelElement *p, f32 a, f32 b);
extern s32 gui_model_set_position(struct GuiModelElement *p, f32 a, f32 b);
extern s32 gui_model_get_position(struct GuiElement *, s32 a, s32 b);
extern s32 gui_model_set_size(struct GuiModelElement *p, f32 a, f32 b);
extern s32 gui_model_set_colour(struct GuiModelElement *p, s32 a);
extern s32 gui_model_set_flags(struct GuiModelElement *p, s32 a, s32 b);
extern s32 gui_model_get_flag(struct GuiElement *, s32 a, u8 *out);
extern s32 gui_model_set_alignment(struct GuiElement *, s32 a, s32 b);
extern s32 gui_model_get_alignment(struct GuiElement *, s32 a, s32 b);
extern s32 gui_model_set_shadow_offset(struct GuiModelElement *p, f32 a, f32 b);
extern s32 gui_model_set_anim_frame(struct GuiModelElement *p, f32 a);

/* declarations of 3EA8E0.c's earlier functions */
extern void gui_element_get_position_front();
extern void gui_element_set_flags_front(void *, s32, s32);
extern s32 gui_element_test_flags();
extern void gui_element_set_alignment_front(void *, s32, s32);
extern void gui_element_get_alignment_front();
extern s32 gui_outline_class_id[];

/* localdecomp:start func_003ECC78 */
/* If the element is an outline, sets the thickness of its bars and returns 1; otherwise returns
   0. */
s32 gui_frame_set_thickness_front(struct GuiModelElement *element, f32 bar_width, f32 bar_height) {
    if ((element->methods)->is_kind(element, gui_outline_class_id[0])) {
        *(f32 *)&element->on_update = bar_width;
        *(f32 *)&element->unk_38 = bar_height;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECC78 */

/* localdecomp:start func_003ECCE0 */
extern s32 gui_model_class_id[];
/* If the element is a model, sets its position and returns 1; otherwise returns 0. */
s32 gui_model_set_position(struct GuiModelElement *element, f32 x, f32 y) {
    if (element->methods->is_kind(element, gui_model_class_id[0])) {
        element->x = x;
        element->y = y;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECCE0 */

/* localdecomp:start func_003ECD48 */
extern s32 gui_model_class_id_g;
/* If the element is a model, returns its position and returns 1; otherwise returns 0. */
s32 gui_model_get_position(struct GuiElement *element, s32 out_x, s32 out_y) {
    if (element->methods->is_kind(element, gui_model_class_id_g)) {
        gui_element_get_position_front(element, out_x, out_y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECD48 */

/* localdecomp:start func_003ECDB0 */
/* If the element is a model, sets its width and height and returns 1; otherwise returns 0. */
s32 gui_model_set_size(struct GuiModelElement *element, f32 width, f32 height) {
    if (element->methods->is_kind(element, gui_model_class_id[0])) {
        element->width = width;
        element->height = height;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECDB0 */

/* localdecomp:start func_003ECE18 */
/* If the element is a model, sets its color and returns 1; otherwise returns 0. */
s32 gui_model_set_colour(struct GuiModelElement *element, s32 colour) {
    if ((element->methods)->is_kind(element, gui_model_class_id_g)) {
        element->unk_38 = colour;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECE18 */

/* localdecomp:start func_003ECE68 */
extern s32 gui_model_class_id_003ECE68;
/* If the element is a model, sets its model table and the model's index in it and returns 1;
   otherwise returns 0. */
s32 gui_model_set_source(GuiModelElementView *element, s32 model_table, s32 model_index) {
    if (element->vt->is_kind(element, gui_model_class_id_003ECE68) != 0) {
        element->d = model_table;
        element->c = model_index;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECE68 */

/* localdecomp:start func_003ECEC8 */
extern u8 gui_handlers_removed_model;
extern void *gui_handlers_find_model(GuiHandlerTable *, u32);
/* Registers a handler for an element type in a 8-entry open-addressed hash table. Returns 1 when
   stored, 0 when the table is full or the type is already there. */
s32 gui_handlers_add_model_front(GuiHandlerTable *table, u32 type_id, void *handler) {
    s32 i;
    if (table->count >= 8 || gui_handlers_find_model(table, type_id) != 0) return 0;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *current = table->slots[slot].handler;
        if (current == 0 || current == &gui_handlers_removed_model) {
            table->slots[slot].handler = handler;
            table->slots[slot].key = type_id;
            table->count++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003ECEC8 */

/* localdecomp:start func_003ECF98 */
/* If the element is a model, sets (b nonzero) or clears the mask a in its flags and returns 1;
   otherwise returns 0. */
s32 gui_model_set_flags(struct GuiModelElement *element, s32 mask, s32 set) {
    if (element->methods->is_kind(element, gui_model_class_id_g)) {
        gui_element_set_flags_front(element, mask, set != 0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECF98 */

/* localdecomp:start func_003ED000 */
/* If the element is a model, writes whether any of the given flag bits is set to the output byte
   and returns 1; otherwise returns 0. */
s32 gui_model_get_flag(struct GuiElement *element, s32 mask, u8 *out_set) {
    if (element->methods->is_kind(element, gui_model_class_id_g)) {
        *out_set = gui_element_test_flags(element, mask);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED000 */

/* localdecomp:start func_003ED068 */
/* If the element is a model, sets its horizontal and vertical alignment and returns 1; otherwise
   returns 0. */
s32 gui_model_set_alignment(struct GuiElement *element, s32 horizontal, s32 vertical) {
    if (element->methods->is_kind(element, gui_model_class_id_g)) {
        gui_element_set_alignment_front(element, horizontal, vertical);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED068 */

/* localdecomp:start func_003ED0D0 */
/* If the element is a model, returns its horizontal and vertical alignment and returns 1;
   otherwise returns 0. */
s32 gui_model_get_alignment(struct GuiElement *element, s32 out_horizontal, s32 out_vertical) {
    if (element->methods->is_kind(element, gui_model_class_id_g)) {
        gui_element_get_alignment_front(element, out_horizontal, out_vertical);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED0D0 */

/* localdecomp:start func_003ED138 */
/* If the element is a model, sets its drop shadow offset and returns 1; otherwise returns 0. */
s32 gui_model_set_shadow_offset(struct GuiModelElement *element, f32 x_offset, f32 y_offset) {
    if (element->methods->is_kind(element, gui_model_class_id[0])) {
        element->shadow_x = x_offset;
        element->shadow_y = y_offset;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED138 */

/* localdecomp:start func_003ED1A0 */
/* If the element is a model, sets its animation frame and returns 1; otherwise returns 0. */
s32 gui_model_set_anim_frame(struct GuiModelElement *element, f32 frame) {
    if ((element->methods)->is_kind(element, gui_model_class_id[0])) {
        element->frame = frame;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED1A0 */
