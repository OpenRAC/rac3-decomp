#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/gui_l01_handlers_add_model.h"
#include "structs/boot_elf_records.h"
#include "structs/shared_ui_records.h"
#include "structs/gui.h"
#include "structs/ui_types.h"
#include "structs/gui_handlers.h"


/* localdecomp:start func_L01_0051C7D0 */

extern u8 D_L01_001E2457_0051C7D0;
extern void *gui_handler_table_find_a(GuiHandlerTable *, u32);
/* Adds a handler under a key to the 8-entry table that `gui_handler_table_find_a` searches, in the first
   empty or removed slot of the probe sequence. Returns 0 if the table is full or already has the
   key. */
s32 gui_l01_handlers_add_model(GuiHandlerTable *table, u32 key, void *handler) {
    s32 probe;
    if (table->count >= 8 || gui_handler_table_find_a(table, key) != 0) return 0;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *occupant = table->slots[slot].handler;
        if (occupant == 0 || occupant == &D_L01_001E2457_0051C7D0) {
            table->slots[slot].handler = handler;
            table->slots[slot].key = key;
            table->count++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_0051C7D0 */

/* localdecomp:start func_L01_0051C8A0 */
extern s32 gui_l01_model_set_flags(struct GuiElement *, s32 a, s32 b);
extern void gui_element_set_flags_front(void *, s32, s32);
extern s32 gui_l01_model_type_id_0051C8A0;

/*
 * Sets or clears mask bits in the element's flags word if it is an element of type
 * `gui_l01_model_type_id`. Returns 1 then, else 0.
 */
s32 gui_l01_model_set_flags(struct GuiElement *element, s32 mask, s32 set) {
    if (element->methods->is_kind(element, gui_l01_model_type_id_0051C8A0)) {
        gui_element_set_flags_front(element, mask, set != 0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051C8A0 */

/* localdecomp:start func_L01_0051C908 */
extern s32 gui_l01_model_get_flag(struct GuiElement *, s32 a, u8 *out);
extern s32 gui_element_test_flags();
extern s32 gui_l01_model_type_id_0051C908;

/*
 * Writes to is_set whether any of the mask bits are set in the element's flags word if it is an
 * element of type `gui_l01_model_type_id`. Returns 1 then, else 0.
 */
s32 gui_l01_model_get_flag(struct GuiElement *element, s32 mask, u8 *is_set) {
    if (element->methods->is_kind(element, gui_l01_model_type_id_0051C908)) {
        *is_set = gui_element_test_flags(element, mask);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051C908 */

/* localdecomp:start func_L01_0051C970 */
extern s32 gui_l01_model_set_alignment(struct GuiElement *, s32 a, s32 b);
extern void gui_element_set_alignment_front();
extern s32 gui_l01_model_type_id_0051C970;

/* Sets the element's horizontal and vertical alignment (two 2-bit fields of its flags) if it is
   an element of type `gui_l01_model_type_id`. Returns 1 then, else 0. */
s32 gui_l01_model_set_alignment(struct GuiElement *element, s32 align_x, s32 align_y) {
    if (element->methods->is_kind(element, gui_l01_model_type_id_0051C970)) {
        gui_element_set_alignment_front(element, align_x, align_y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051C970 */

/* localdecomp:start func_L01_0051C9D8 */
extern s32 gui_l01_model_get_alignment(struct GuiElement *, s32 a, s32 b);
extern void gui_element_get_alignment_front();
extern s32 gui_l01_model_type_id_0051C9D8;

/* Reads the element's horizontal and vertical alignment into the two outputs if it is an element
   of type `gui_l01_model_type_id`. Returns 1 then, else 0. */
s32 gui_l01_model_get_alignment(struct GuiElement *element, s32 align_x_out, s32 align_y_out) {
    if (element->methods->is_kind(element, gui_l01_model_type_id_0051C9D8)) {
        gui_element_get_alignment_front(element, align_x_out, align_y_out);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051C9D8 */

/* localdecomp:start func_L01_0051CA40 */

extern s32 gui_l01_model_set_shadow_offset(struct GuiElement *p, f32 a, f32 b);
extern s32 gui_l01_model_type_id_0051CA40[];

/*
 * Sets the element's drop shadow offset if it is an element of type `gui_l01_model_type_id`.
 * Returns 1 then, else 0.
 */
s32 gui_l01_model_set_shadow_offset(struct GuiElement *element, f32 x, f32 y) {
    if (element->methods->is_kind(element, gui_l01_model_type_id_0051CA40[0])) {
        element->shadow_x = x;
        element->shadow_y = y;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051CA40 */
