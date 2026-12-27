#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/gui_handlers_add_corner_colors.h"
#include "structs/boot_elf_records.h"
#include "structs/shared_ui_records.h"
#include "structs/frontbin_records.h"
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

/* declarations of 3EAC98.c's earlier functions */
extern void gui_element_get_position_front();
extern void gui_element_set_flags_front(void *, s32, s32);
extern s32 gui_element_test_flags();
extern void gui_element_set_alignment_front(void *, s32, s32);
extern void gui_element_get_alignment_front();
extern s32 gui_sprite_type_id[];
extern void image_widget_set_colors();

/* localdecomp:start func_003EC948 */
extern void image_widget_set_colors(void *, s32, s32, s32, s32);
extern s32 gui_sprite_type_id_003EC948;
/* If the element is a sprite, sets the color of each of its four corners. Returns 1 if it was,
   else 0. */
s32 gui_sprite_set_corner_colors_handler(struct GuiSpriteElement *element, s32 color0, s32 color1, s32 color2, s32 color3) {
    if (element->methods->is_kind(element, gui_sprite_type_id_003EC948) != 0) {
        image_widget_set_colors(element, color0, color1, color2, color3);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC948 */

/* localdecomp:start func_003EC9D0 */
extern u8 gui_handlers_removed_corner_colors;
extern void *gui_handlers_find_corner_colors(GuiHandlerTable *, u32);
/* Registers handler for an element type in an 8-slot open-addressed hash table of four-color
   handlers. Fails (returns 0) when the table is full or already has the type; returns 1 once
   stored. */
s32 gui_handlers_add_corner_colors_front(GuiHandlerTable *table, u32 type_id, void *handler) {
    s32 i;
    if (table->count >= 8 || gui_handlers_find_corner_colors(table, type_id) != 0) return 0;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *occupant = table->slots[slot].handler;
        if (occupant == 0 || occupant == &gui_handlers_removed_corner_colors) {
            table->slots[slot].handler = handler;
            table->slots[slot].key = type_id;
            table->count++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003EC9D0 */

/* localdecomp:start func_003ECAA0 */
/* If the element is a sprite, sets its rotation angle (radians). Returns 1 if it was, else 0. */
s32 gui_sprite_set_rotation(struct GuiSpriteElement *element, f32 angle) {
    if ((element->methods)->is_kind(element, gui_sprite_type_id[0])) {
        *(f32 *)&element->children = angle;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECAA0 */

/* localdecomp:start func_003ECAF8 */
extern u8 gui_handlers_removed_f32;
extern void *gui_handlers_find_f32(GuiHandlerTable *, u32);
/* Registers handler for an element type in an 8-slot open-addressed hash table of one-float
   (rotation, frame) handlers. Fails (returns 0) when the table is full or already has the type;
   returns 1 once stored. */
s32 gui_handlers_add_f32_front(GuiHandlerTable *table, u32 type_id, void *handler) {
    s32 i;
    if (table->count >= 8 || gui_handlers_find_f32(table, type_id) != 0) return 0;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *occupant = table->slots[slot].handler;
        if (occupant == 0 || occupant == &gui_handlers_removed_f32) {
            table->slots[slot].handler = handler;
            table->slots[slot].key = type_id;
            table->count++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003ECAF8 */

/* localdecomp:start func_003ECBC8 */
extern s32 gui_outline_type_id[];
/* If the element is a frame, sets its position to (x, y), in fractions of the parent rectangle.
   Returns 1 if it was, else 0. */
s32 gui_outline_set_position(struct GuiElement *element, f32 x, f32 y) {
    if (element->methods->is_kind(element, gui_outline_type_id[0])) {
        element->x = x;
        element->y = y;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECBC8 */

/* localdecomp:start func_003ECC30 */
extern s32 gui_outline_type_id_g;
/* If the element is a frame, writes its position through the two pointers. Returns 1 if it was,
   else 0. */
s32 gui_outline_get_position(struct GuiElement *element, s32 out_x, s32 out_y) {
    if (element->methods->is_kind(element, gui_outline_type_id_g)) {
        gui_element_get_position_front(element, out_x, out_y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECC30 */

/* localdecomp:start func_003ECC98 */
/* If the element is a frame, sets its width and height. Returns 1 if it was, else 0. */
s32 gui_outline_set_size(struct GuiSpriteElement *element, f32 width, f32 height) {
    if (element->methods->is_kind(element, gui_outline_type_id[0])) {
        element->width = width;
        element->height = height;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECC98 */

/* localdecomp:start func_003ECD00 */
/* If the element is a frame, sets its color. Returns 1 if it was, else 0. */
s32 gui_outline_set_color(struct GuiSpriteElement *element, s32 color) {
    if ((element->methods)->is_kind(element, gui_outline_type_id_g)) {
        element->unk_30 = color;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECD00 */

/* localdecomp:start func_003ECD50 */
/* If the element is a frame, sets the flag bits in mask when set is nonzero and clears them
   otherwise. Returns 1 if it was, else 0. */
s32 gui_outline_set_flags(struct GuiElement *element, s32 mask, s32 set) {
    if (element->methods->is_kind(element, gui_outline_type_id_g)) {
        gui_element_set_flags_front(element, mask, set != 0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECD50 */

/* localdecomp:start func_003ECDB8 */
/* If the element is a frame, writes 1 or 0 to out: whether it has any of the flag bits in mask.
   Returns 1 if it was, else 0. */
s32 gui_outline_get_flag(struct GuiElement *element, s32 mask, u8 *out) {
    if (element->methods->is_kind(element, gui_outline_type_id_g)) {
        *out = gui_element_test_flags(element, mask);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECDB8 */

/* localdecomp:start func_003ECE20 */
/* If the element is a frame, sets its horizontal and vertical alignment. Returns 1 if it was,
   else 0. */
s32 gui_outline_set_alignment(struct GuiElement *element, s32 horizontal, s32 vertical) {
    if (element->methods->is_kind(element, gui_outline_type_id_g)) {
        gui_element_set_alignment_front(element, horizontal, vertical);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECE20 */

/* localdecomp:start func_003ECE88 */
/* If the element is a frame, writes its horizontal and vertical alignment through the two
   pointers. Returns 1 if it was, else 0. */
s32 gui_outline_get_alignment(struct GuiElement *element, s32 out_horizontal, s32 out_vertical) {
    if (element->methods->is_kind(element, gui_outline_type_id_g)) {
        gui_element_get_alignment_front(element, out_horizontal, out_vertical);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECE88 */

/* localdecomp:start func_003ECEF0 */
/* If the element is a frame, sets how far its drop shadow is offset. Returns 1 if it was, else
   0. */
s32 gui_outline_set_shadow_offset(struct GuiElement *element, f32 offset_x, f32 offset_y) {
    if (element->methods->is_kind(element, gui_outline_type_id[0])) {
        element->shadow_x = offset_x;
        element->shadow_y = offset_y;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECEF0 */
