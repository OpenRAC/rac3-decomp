#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/gui_text_set_font.h"
#include "structs/frontbin_records.h"
#include "structs/shared_ui_records.h"
#include "structs/boot_elf_records.h"
#include "structs/gui.h"
#include "structs/ui_types.h"
#include "structs/gui_handlers.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 gui_text_set_font(struct GuiTextSetFontElement *p, s32 a);
extern s32 gui_text_box_set_position(struct GuiTextBoxElement *p, f32 a, f32 b);
extern s32 gui_text_box_get_position(struct GuiElement *, s32 a, s32 b);
extern s32 gui_text_box_set_text(struct GuiElement *, s32 a);
extern s32 gui_text_box_set_cursor_text_handler(struct GuiElement *, s32 a, s16 b, s16 c, s32 d);
extern s32 gui_text_box_set_size(struct GuiElement *, f32 a, f32 b);
extern s32 gui_text_box_set_colour(struct GuiElement *, s32 a);
extern s32 gui_text_box_set_flags(struct GuiTextBoxElement *p, s32 a, s32 b);
extern s32 gui_text_box_get_flag(struct GuiElement *, s32 a, u8 *out);
extern s32 gui_text_box_set_element_alignment(struct GuiElement *, s32 a, s32 b);
extern s32 gui_text_box_get_element_alignment(struct GuiElement *, s32 a, s32 b);
extern s32 gui_text_box_set_shadow_offset(struct GuiTextBoxElement *p, f32 a, f32 b);

/* declarations of 3EA8E0.c's earlier functions */
extern s32 gui_text_class_id;
extern void gui_element_get_position_front();
extern void gui_element_set_flags_front(void *, s32, s32);
extern s32 gui_element_test_flags();
extern void gui_element_set_alignment_front(void *, s32, s32);
extern void gui_element_get_alignment_front();

/* localdecomp:start func_003EB348 */
extern u8 gui_handlers_removed_get_bounds;
extern void *gui_handlers_find_get_bounds(GuiHandlerTable *, u32);
/* Registers a handler for an element type in a 8-entry open-addressed hash table. Returns 1 when
   stored, 0 when the table is full or the type is already there. */
s32 gui_handlers_add_get_bounds_front(GuiHandlerTable *table, u32 type_id, void *handler) {
    s32 i;
    if (table->count >= 8 || gui_handlers_find_get_bounds(table, type_id) != 0) return 0;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *current = table->slots[slot].handler;
        if (current == 0 || current == &gui_handlers_removed_get_bounds) {
            table->slots[slot].handler = handler;
            table->slots[slot].key = type_id;
            table->count++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003EB348 */

/* localdecomp:start func_003EB418 */
/* If the element is a text, sets its font and returns 1; otherwise returns 0. */
s32 gui_text_set_font(struct GuiTextSetFontElement *element, s32 font) {
    if ((element->unk_08)->is_kind(element, gui_text_class_id)) {
        element->font = font;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EB418 */

/* localdecomp:start func_003EB468 */

extern u8 gui_handlers_removed_small_value;
extern void *gui_small_handlers_find_value(void *, u32);

/* Registers a handler for an element type in a 3-entry open-addressed hash table. Returns 1 when
   stored, 0 when the table is full or the type is already there. */
s32 gui_small_handlers_add_value_front(GuiTextboxSetScrollTable *input_table, u32 input_key, void *input_value) {
    register GuiTextboxSetScrollTable *table __asm__("$17") = input_table;
    register u32 key __asm__("$16") = input_key;
    register void *value __asm__("$18") = input_value;

    if (table->count < 3 && gui_small_handlers_find_value(table, key) == 0) {
        register s32 iteration __asm__("$8") = 0;
        register s32 divisor __asm__("$6") = 3;
        register s32 parity __asm__("$11") = key & 1;
        register u8 *value_base __asm__("$9") = (u8 *)table + 0xC;
        register void *sentinel __asm__("$12") = &gui_handlers_removed_small_value;
        register u8 *key_base __asm__("$10") = (u8 *)table + 8;
        register s32 offset __asm__("$7") = 0;

        do {
            register s32 slot __asm__("$3") = ((key % divisor) + offset) % divisor;
            register s32 byte_offset __asm__("$2") = slot << 3;
            register void **selected __asm__("$5") = (void **)(value_base + byte_offset);
            register void *current __asm__("$4") = *selected;
            register s32 next_offset __asm__("$3");

            __asm__ volatile("" : "+r"(selected));
            if (current == 0) {
                goto found;
            }
            if (current != sentinel) {
                goto next;
            }
found:
            *selected = value;
            *(u32 *)(key_base + byte_offset) = key;
            table->count++;
            return 1;
next:
            iteration++;
            next_offset = offset + 1;
            offset = parity + next_offset;
        } while (iteration < 3);
    }
    return 0;
}
/* localdecomp:end func_003EB468 */

/* localdecomp:start func_003EB540 */
extern s32 gui_text_box_class_id[];
extern void gui_element_set_position_front(void *, f32, f32);
/* If the element is a text box, sets its position and returns 1; otherwise returns 0. */
s32 gui_text_box_set_position(struct GuiTextBoxElement *element, f32 x, f32 y) {
    if (element->methods->is_kind(element, gui_text_box_class_id[0])) {
        gui_element_set_position_front(element, x, y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EB540 */

/* localdecomp:start func_003EB5B0 */
extern s32 gui_text_box_class_id_g;
/* If the element is a text box, returns its position and returns 1; otherwise returns 0. */
s32 gui_text_box_get_position(struct GuiElement *element, s32 out_x, s32 out_y) {
    if (element->methods->is_kind(element, gui_text_box_class_id_g)) {
        gui_element_get_position_front(element, out_x, out_y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EB5B0 */

/* localdecomp:start func_003EB618 */
extern void text_box_widget_set_text();
/* If the element is a text box, sets the string it shows and returns 1; otherwise returns 0. */
s32 gui_text_box_set_text(struct GuiElement *element, s32 text) {
    if (element->methods->is_kind(element, gui_text_box_class_id_g)) {
        text_box_widget_set_text(element, text);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EB618 */

/* localdecomp:start func_003EB670 */
extern s32 gui_text_box_class_id_003EB670;
extern void text_box_widget_set_second_text(void *, s32, s16, s16, s32);
/*
 * If the element is a text box, stores the four values of its text data and returns 1; otherwise
 * returns 0.
 */
s32 gui_text_box_set_cursor_text_handler(struct GuiElement *element, s32 a, s16 b, s16 c, s32 d) {
    if (element->methods->is_kind(element, gui_text_box_class_id_003EB670)) {
        text_box_widget_set_second_text(element, a, b, c, d);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EB670 */

/* localdecomp:start func_003EB700 */
extern u8 gui_handlers_removed_s32_s16_s16_s32;
extern void *gui_handlers_find_s32_s16_s16_s32(GuiHandlerTable *, u32);
/* Registers a handler for an element type in a 8-entry open-addressed hash table. Returns 1 when
   stored, 0 when the table is full or the type is already there. */
s32 gui_handlers_add_s32_s16_s16_s32(GuiHandlerTable *table, u32 type_id, void *handler) {
    s32 i;
    if (table->count >= 8 || gui_handlers_find_s32_s16_s16_s32(table, type_id) != 0) return 0;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *current = table->slots[slot].handler;
        if (current == 0 || current == &gui_handlers_removed_s32_s16_s16_s32) {
            table->slots[slot].handler = handler;
            table->slots[slot].key = type_id;
            table->count++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003EB700 */

/* localdecomp:start func_003EB7D0 */
extern void gui_element_set_size_front(void *, f32, f32);
/* If the element is a text box, sets its width and height and returns 1; otherwise returns 0. */
s32 gui_text_box_set_size(struct GuiElement *element, f32 width, f32 height) {
    if (element->methods->is_kind(element, gui_text_box_class_id[0])) {
        gui_element_set_size_front(element, width, height);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EB7D0 */

/* localdecomp:start func_003EB840 */
extern void text_box_widget_set_color(void *, s32);
/* If the element is a text box, sets its color and returns 1; otherwise returns 0. */
s32 gui_text_box_set_colour(struct GuiElement *element, s32 colour) {
    if (element->methods->is_kind(element, gui_text_box_class_id_g)) {
        text_box_widget_set_color(element, colour);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EB840 */

/* localdecomp:start func_003EB898 */
/* If the element is a text box, sets (b nonzero) or clears the mask a in its flags and returns
   1; otherwise returns 0. */
s32 gui_text_box_set_flags(struct GuiTextBoxElement *element, s32 mask, s32 set) {
    if (element->methods->is_kind(element, gui_text_box_class_id_g)) {
        gui_element_set_flags_front(element, mask, set != 0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EB898 */

/* localdecomp:start func_003EB900 */
/* If the element is a text box, writes whether any of the given flag bits is set to the output
   byte and returns 1; otherwise returns 0. */
s32 gui_text_box_get_flag(struct GuiElement *element, s32 mask, u8 *out_set) {
    if (element->methods->is_kind(element, gui_text_box_class_id_g)) {
        *out_set = gui_element_test_flags(element, mask);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EB900 */

/* localdecomp:start func_003EB968 */
/* If the element is a text box, sets its horizontal and vertical alignment and returns 1;
   otherwise returns 0. */
s32 gui_text_box_set_element_alignment(struct GuiElement *element, s32 horizontal, s32 vertical) {
    if (element->methods->is_kind(element, gui_text_box_class_id_g)) {
        gui_element_set_alignment_front(element, horizontal, vertical);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EB968 */

/* localdecomp:start func_003EB9D0 */
/* If the element is a text box, returns its horizontal and vertical alignment and returns 1;
   otherwise returns 0. */
s32 gui_text_box_get_element_alignment(struct GuiElement *element, s32 out_horizontal, s32 out_vertical) {
    if (element->methods->is_kind(element, gui_text_box_class_id_g)) {
        gui_element_get_alignment_front(element, out_horizontal, out_vertical);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EB9D0 */

/* localdecomp:start func_003EBA38 */
/* If the element is a text box, sets its drop shadow offset and returns 1; otherwise returns 0. */
s32 gui_text_box_set_shadow_offset(struct GuiTextBoxElement *element, f32 x_offset, f32 y_offset) {
    if (element->methods->is_kind(element, gui_text_box_class_id[0])) {
        element->shadow_x = x_offset;
        element->shadow_y = y_offset;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EBA38 */
