#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/gui_textbox_set_size.h"
#include "structs/boot_elf_records.h"
#include "structs/shared_ui_records.h"
#include "structs/gui.h"
#include "structs/ui_types.h"
#include "structs/gui_handlers.h"



/* localdecomp:start func_L01_0051B008 */

extern u8 gui_l01_removed_handler_s32_s16_s16_s32;
extern void *gui_l01_handlers_find_s32_s16_s16_s32(GuiHandlerTable *, u32);
/* Adds a handler under a key to the 8-entry table that `gui_l01_handlers_find_s32_s16_s16_s32` searches, in the first
   empty or removed slot of the probe sequence. Returns 0 if the table is full or already has the
   key. */
s32 gui_l01_handlers_add_s32_s16_s16_s32(GuiHandlerTable *table, u32 key, void *handler) {
    s32 probe;
    if (table->count >= 8 || gui_l01_handlers_find_s32_s16_s16_s32(table, key) != 0) return 0;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *occupant = table->slots[slot].handler;
        if (occupant == 0 || occupant == &gui_l01_removed_handler_s32_s16_s16_s32) {
            table->slots[slot].handler = handler;
            table->slots[slot].key = key;
            table->count++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_0051B008 */

/* localdecomp:start func_L01_0051B0D8 */
extern s32 gui_textbox_set_size(struct GuiElement *, f32 a, f32 b);

extern s32 gui_textbox_type_id_0051B0D8[];
extern void gui_element_set_size_front(void *, f32, f32);
/* Sets the element's width and height if it is a text block element. Returns 1 then, else 0. */
s32 gui_textbox_set_size(struct GuiElement *element, f32 width, f32 height) {
    if (element->methods->is_kind(element, gui_textbox_type_id_0051B0D8[0])) {
        gui_element_set_size_front(element, width, height);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051B0D8 */

/* localdecomp:start func_L01_0051B148 */
extern void text_box_widget_set_color(void *, s32);
extern s32 gui_textbox_type_id_0051B148;

/* Sets the element's color (+0x34 of its block) if it is a text block element. Returns 1 then,
   else 0. */
s32 gui_textbox_set_colour(struct GuiElement *element, s32 colour) {
    if (element->methods->is_kind(element, gui_textbox_type_id_0051B148)) {
        text_box_widget_set_color(element, colour);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051B148 */

/* localdecomp:start func_L01_0051B1A0 */
extern s32 gui_textbox_type_id_0051B1A0;
extern void gui_element_set_flags_front(void *, s32, s32);
/*
 * Sets or clears mask bits in the element's flags word if it is a text block element. Returns 1
 * then, else 0.
 */
s32 gui_l01_textbox_set_flags(struct GuiElement *element, s32 mask, s32 set) {
    if (element->methods->is_kind(element, gui_textbox_type_id_0051B1A0)) {
        gui_element_set_flags_front(element, mask, set != 0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051B1A0 */

/* localdecomp:start func_L01_0051B208 */
extern s32 gui_textbox_get_flag(struct GuiElement *, s32 a, u8 *out);
extern s32 gui_element_test_flags();
extern s32 gui_textbox_type_id_0051B208;

/*
 * Writes to is_set whether any of the mask bits are set in the element's flags word if it is a
 * text block element. Returns 1 then, else 0.
 */
s32 gui_textbox_get_flag(struct GuiElement *element, s32 mask, u8 *is_set) {
    if (element->methods->is_kind(element, gui_textbox_type_id_0051B208)) {
        *is_set = gui_element_test_flags(element, mask);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051B208 */

/* localdecomp:start func_L01_0051B270 */
extern void gui_element_set_alignment_front(void *, s32, s32);
extern s32 gui_textbox_type_id;

/* Sets the element's horizontal and vertical alignment (two 2-bit fields of its flags) if it is
   a text block element. Returns 1 then, else 0. */
s32 gui_textbox_set_alignment(struct GuiElement *element, s32 align_x, s32 align_y) {
    if (element->methods->is_kind(element, gui_textbox_type_id)) {
        gui_element_set_alignment_front(element, align_x, align_y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051B270 */

/* localdecomp:start func_L01_0051B2D8 */
extern s32 gui_textbox_get_alignment(struct GuiElement *, s32 a, s32 b);
extern void gui_element_get_alignment_front();
extern s32 gui_textbox_type_id_0051B2D8;

/* Reads the element's horizontal and vertical alignment into the two outputs if it is a text
   block element. Returns 1 then, else 0. */
s32 gui_textbox_get_alignment(struct GuiElement *element, s32 align_x_out, s32 align_y_out) {
    if (element->methods->is_kind(element, gui_textbox_type_id_0051B2D8)) {
        gui_element_get_alignment_front(element, align_x_out, align_y_out);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051B2D8 */

/* localdecomp:start func_L01_0051B340 */
extern s32 gui_textbox_set_shadow_offset(struct GuiElement *p, f32 a, f32 b);
extern s32 gui_textbox_type_id_0051B340[];

/* Sets the element's drop shadow offset if it is a text block element. Returns 1 then, else 0. */
s32 gui_textbox_set_shadow_offset(struct GuiElement *element, f32 x, f32 y) {
    if (element->methods->is_kind(element, gui_textbox_type_id_0051B340[0])) {
        element->shadow_x = x;
        element->shadow_y = y;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051B340 */
