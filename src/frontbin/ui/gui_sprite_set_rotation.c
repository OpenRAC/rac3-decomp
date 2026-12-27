#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/gui_sprite_set_rotation.h"
#include "structs/frontbin_records.h"
#include "structs/shared_ui_records.h"
#include "structs/boot_elf_records.h"
#include "structs/gui.h"
#include "structs/ui_types.h"
#include "structs/gui_handlers.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 gui_sprite_set_corner_colors_handler(struct GuiSpriteElement *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern s32 gui_sprite_set_rotation(struct GuiSpriteElement *p, f32 a);
extern s32 gui_outline_set_position(struct GuiElement *p, f32 a, f32 b);
extern s32 gui_outline_get_position(struct GuiElement *, s32 a, s32 b);
extern s32 gui_outline_set_size(struct GuiSpriteElement *p, f32 a, f32 b);
extern s32 gui_outline_set_color(struct GuiSpriteElement *p, s32 a);
extern s32 gui_outline_set_flags(struct GuiElement *p, s32 a, s32 b);
extern s32 gui_outline_get_flag(struct GuiElement *, s32 a, u8 *out);
extern s32 gui_outline_set_alignment(struct GuiElement *, s32 a, s32 b);
extern s32 gui_outline_get_alignment(struct GuiElement *, s32 a, s32 b);
extern s32 gui_outline_set_shadow_offset(struct GuiElement *p, f32 a, f32 b);

/* declarations of 3EA8E0.c's earlier functions */
extern void gui_element_get_position_front();
extern void gui_element_set_flags_front(void *, s32, s32);
extern s32 gui_element_test_flags();
extern void gui_element_set_alignment_front(void *, s32, s32);
extern void gui_element_get_alignment_front();
extern s32 gui_sprite_class_id[];
extern void image_widget_set_colors();

/* localdecomp:start func_003EC590 */
extern void image_widget_set_colors(void *, s32, s32, s32, s32);
extern s32 gui_sprite_class_id_003EC590;
/* If the element is a sprite, sets its four corner colors and returns 1; otherwise returns 0. */
s32 gui_sprite_set_corner_colors_handler(struct GuiSpriteElement *element, s32 colour0, s32 colour1, s32 colour2, s32 colour3) {
    if (element->methods->is_kind(element, gui_sprite_class_id_003EC590) != 0) {
        image_widget_set_colors(element, colour0, colour1, colour2, colour3);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC590 */

/* localdecomp:start func_003EC618 */
extern u8 gui_handlers_removed_corner_colors;
extern void *gui_handlers_find_corner_colors(GuiHandlerTable *, u32);
/* Registers a handler for an element type in a 8-entry open-addressed hash table. Returns 1 when
   stored, 0 when the table is full or the type is already there. */
s32 gui_handlers_add_corner_colors_front(GuiHandlerTable *table, u32 type_id, void *handler) {
    s32 i;
    if (table->count >= 8 || gui_handlers_find_corner_colors(table, type_id) != 0) return 0;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *current = table->slots[slot].handler;
        if (current == 0 || current == &gui_handlers_removed_corner_colors) {
            table->slots[slot].handler = handler;
            table->slots[slot].key = type_id;
            table->count++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003EC618 */

/* localdecomp:start func_003EC6E8 */
/* If the element is a sprite, stores its rotation angle and returns 1; otherwise returns 0. */
s32 gui_sprite_set_rotation(struct GuiSpriteElement *element, f32 angle) {
    if ((element->methods)->is_kind(element, gui_sprite_class_id[0])) {
        *(f32 *)&element->children = angle;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC6E8 */

/* localdecomp:start func_003EC740 */
extern u8 gui_handlers_removed_f32;
extern void *gui_handlers_find_f32(GuiHandlerTable *, u32);
/* Registers a handler for an element type in a 8-entry open-addressed hash table. Returns 1 when
   stored, 0 when the table is full or the type is already there. */
s32 gui_handlers_add_f32_front(GuiHandlerTable *table, u32 type_id, void *handler) {
    s32 i;
    if (table->count >= 8 || gui_handlers_find_f32(table, type_id) != 0) return 0;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *current = table->slots[slot].handler;
        if (current == 0 || current == &gui_handlers_removed_f32) {
            table->slots[slot].handler = handler;
            table->slots[slot].key = type_id;
            table->count++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003EC740 */

/* localdecomp:start func_003EC810 */
extern s32 gui_outline_class_id[];
/* If the element is an outline, sets its position and returns 1; otherwise returns 0. */
s32 gui_outline_set_position(struct GuiElement *element, f32 x, f32 y) {
    if (element->methods->is_kind(element, gui_outline_class_id[0])) {
        element->x = x;
        element->y = y;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC810 */

/* localdecomp:start func_003EC878 */
extern s32 gui_outline_class_id_g;
/* If the element is an outline, returns its position and returns 1; otherwise returns 0. */
s32 gui_outline_get_position(struct GuiElement *element, s32 out_x, s32 out_y) {
    if (element->methods->is_kind(element, gui_outline_class_id_g)) {
        gui_element_get_position_front(element, out_x, out_y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC878 */

/* localdecomp:start func_003EC8E0 */
/* If the element is an outline, sets its width and height and returns 1; otherwise returns 0. */
s32 gui_outline_set_size(struct GuiSpriteElement *element, f32 width, f32 height) {
    if (element->methods->is_kind(element, gui_outline_class_id[0])) {
        element->width = width;
        element->height = height;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC8E0 */

/* localdecomp:start func_003EC948 */
/* If the element is an outline, sets its color and returns 1; otherwise returns 0. */
s32 gui_outline_set_color(struct GuiSpriteElement *element, s32 colour) {
    if ((element->methods)->is_kind(element, gui_outline_class_id_g)) {
        element->unk_30 = colour;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC948 */

/* localdecomp:start func_003EC998 */
/* If the element is an outline, sets (b nonzero) or clears the mask a in its flags and returns
   1; otherwise returns 0. */
s32 gui_outline_set_flags(struct GuiElement *element, s32 mask, s32 set) {
    if (element->methods->is_kind(element, gui_outline_class_id_g)) {
        gui_element_set_flags_front(element, mask, set != 0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC998 */

/* localdecomp:start func_003ECA00 */
/* If the element is an outline, writes whether any of the given flag bits is set to the output
   byte and returns 1; otherwise returns 0. */
s32 gui_outline_get_flag(struct GuiElement *element, s32 mask, u8 *out_set) {
    if (element->methods->is_kind(element, gui_outline_class_id_g)) {
        *out_set = gui_element_test_flags(element, mask);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECA00 */

/* localdecomp:start func_003ECA68 */
/* If the element is an outline, sets its horizontal and vertical alignment and returns 1;
   otherwise returns 0. */
s32 gui_outline_set_alignment(struct GuiElement *element, s32 horizontal, s32 vertical) {
    if (element->methods->is_kind(element, gui_outline_class_id_g)) {
        gui_element_set_alignment_front(element, horizontal, vertical);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECA68 */

/* localdecomp:start func_003ECAD0 */
/* If the element is an outline, returns its horizontal and vertical alignment and returns 1;
   otherwise returns 0. */
s32 gui_outline_get_alignment(struct GuiElement *element, s32 out_horizontal, s32 out_vertical) {
    if (element->methods->is_kind(element, gui_outline_class_id_g)) {
        gui_element_get_alignment_front(element, out_horizontal, out_vertical);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECAD0 */

/* localdecomp:start func_003ECB38 */
/* If the element is an outline, sets its drop shadow offset and returns 1; otherwise returns 0. */
s32 gui_outline_set_shadow_offset(struct GuiElement *element, f32 x_offset, f32 y_offset) {
    if (element->methods->is_kind(element, gui_outline_class_id[0])) {
        element->shadow_x = x_offset;
        element->shadow_y = y_offset;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECB38 */
