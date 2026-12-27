#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/gui_frame_set_thickness.h"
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

/* declarations of 3EAC98.c's earlier functions */
extern void gui_element_get_position_front();
extern void gui_element_set_flags_front(void *, s32, s32);
extern s32 gui_element_test_flags();
extern void gui_element_set_alignment_front(void *, s32, s32);
extern void gui_element_get_alignment_front();
extern s32 gui_outline_type_id[];

/* localdecomp:start func_003ED030 */
/* If the element is a frame, sets how thick its bars are: the side bars' width and the top and
   bottom bars' height. Returns 1 if it was, else 0. */
s32 gui_frame_set_thickness_front(struct GuiModelElement *element, f32 thickness_x, f32 thickness_y) {
    if ((element->methods)->is_kind(element, gui_outline_type_id[0])) {
        *(f32 *)&element->on_update = thickness_x;
        *(f32 *)&element->unk_38 = thickness_y;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED030 */

/* localdecomp:start func_003ED098 */
extern s32 gui_model_type_id[];
/* If the element is a model, sets its position to (x, y), in fractions of the parent rectangle.
   Returns 1 if it was, else 0. */
s32 gui_model_set_position(struct GuiModelElement *element, f32 x, f32 y) {
    if (element->methods->is_kind(element, gui_model_type_id[0])) {
        element->x = x;
        element->y = y;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED098 */

/* localdecomp:start func_003ED100 */
extern s32 gui_model_type_id_g;
/* If the element is a model, writes its position through the two pointers. Returns 1 if it was,
   else 0. */
s32 gui_model_get_position(struct GuiElement *element, s32 out_x, s32 out_y) {
    if (element->methods->is_kind(element, gui_model_type_id_g)) {
        gui_element_get_position_front(element, out_x, out_y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED100 */

/* localdecomp:start func_003ED168 */
/* If the element is a model, sets its width and height. Returns 1 if it was, else 0. */
s32 gui_model_set_size(struct GuiModelElement *element, f32 width, f32 height) {
    if (element->methods->is_kind(element, gui_model_type_id[0])) {
        element->width = width;
        element->height = height;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED168 */

/* localdecomp:start func_003ED1D0 */
/* If the element is a model, sets its color. Returns 1 if it was, else 0. */
s32 gui_model_set_colour(struct GuiModelElement *element, s32 color) {
    if ((element->methods)->is_kind(element, gui_model_type_id_g)) {
        element->unk_38 = color;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED1D0 */

/* localdecomp:start func_003ED220 */
extern s32 gui_model_type_id_003ED220;
/*
 * If the element is a model element, stores model and variant, the pair its draw looks the model
 * up with (`widget3d_archive_find`). Returns 1 if it was, else 0.
 */
s32 gui_model_set_source(GuiModelElementView *element, s32 model, s32 variant) {
    if (element->vt->is_kind(element, gui_model_type_id_003ED220) != 0) {
        element->d = model;
        element->c = variant;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED220 */

/* localdecomp:start func_003ED280 */
extern u8 gui_handlers_removed_model;
extern void *gui_handlers_find_model(GuiHandlerTable *, u32);
/* Registers handler for an element type in an 8-slot open-addressed hash table of set-model
   handlers. Fails (returns 0) when the table is full or already has the type; returns 1 once
   stored. */
s32 gui_handlers_add_model_front(GuiHandlerTable *table, u32 type_id, void *handler) {
    s32 i;
    if (table->count >= 8 || gui_handlers_find_model(table, type_id) != 0) return 0;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *occupant = table->slots[slot].handler;
        if (occupant == 0 || occupant == &gui_handlers_removed_model) {
            table->slots[slot].handler = handler;
            table->slots[slot].key = type_id;
            table->count++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003ED280 */

/* localdecomp:start func_003ED350 */
/* If the element is a model, sets the flag bits in mask when set is nonzero and clears them
   otherwise. Returns 1 if it was, else 0. */
s32 gui_model_set_flags(struct GuiModelElement *element, s32 mask, s32 set) {
    if (element->methods->is_kind(element, gui_model_type_id_g)) {
        gui_element_set_flags_front(element, mask, set != 0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED350 */

/* localdecomp:start func_003ED3B8 */
/* If the element is a model, writes 1 or 0 to out: whether it has any of the flag bits in mask.
   Returns 1 if it was, else 0. */
s32 gui_model_get_flag(struct GuiElement *element, s32 mask, u8 *out) {
    if (element->methods->is_kind(element, gui_model_type_id_g)) {
        *out = gui_element_test_flags(element, mask);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED3B8 */

/* localdecomp:start func_003ED420 */
/* If the element is a model, sets its horizontal and vertical alignment. Returns 1 if it was,
   else 0. */
s32 gui_model_set_alignment(struct GuiElement *element, s32 horizontal, s32 vertical) {
    if (element->methods->is_kind(element, gui_model_type_id_g)) {
        gui_element_set_alignment_front(element, horizontal, vertical);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED420 */

/* localdecomp:start func_003ED488 */
/* If the element is a model, writes its horizontal and vertical alignment through the two
   pointers. Returns 1 if it was, else 0. */
s32 gui_model_get_alignment(struct GuiElement *element, s32 out_horizontal, s32 out_vertical) {
    if (element->methods->is_kind(element, gui_model_type_id_g)) {
        gui_element_get_alignment_front(element, out_horizontal, out_vertical);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED488 */

/* localdecomp:start func_003ED4F0 */
/* If the element is a model, sets how far its drop shadow is offset. Returns 1 if it was, else
   0. */
s32 gui_model_set_shadow_offset(struct GuiModelElement *element, f32 offset_x, f32 offset_y) {
    if (element->methods->is_kind(element, gui_model_type_id[0])) {
        element->shadow_x = offset_x;
        element->shadow_y = offset_y;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED4F0 */

/* localdecomp:start func_003ED558 */
/* If the element is a model element, sets its animation frame. Returns 1 if it was, else 0. */
s32 gui_model_set_anim_frame(struct GuiModelElement *element, f32 frame) {
    if ((element->methods)->is_kind(element, gui_model_type_id[0])) {
        element->frame = frame;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED558 */
