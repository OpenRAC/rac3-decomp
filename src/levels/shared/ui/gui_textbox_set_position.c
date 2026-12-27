#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/gui_textbox_set_position.h"
#include "structs/shared_ui_records.h"
#include "structs/gui.h"
#include "structs/ui_types.h"
#include "structs/gui_handlers.h"


/* localdecomp:start func_L01_0051AD70 */
extern s32 gui_l01_handlers_add_small_value(void *, s32, void *);

extern s32 gui_l01_removed_handler_small_value;
extern s32 gui_l01_handlers_find_small_value();
/* Adds a handler under a key to the 3-entry table that `gui_l01_handlers_find_small_value` searches, in the first
   empty or removed slot of the probe sequence. Returns 0 if the table is full or already has the
   key. */
s32 gui_l01_handlers_add_small_value(void *table_ptr, s32 key, void *handler) {
    GuiSmallHandlerAddresses *table = table_ptr;
    if (table->count < 3) {
        if (gui_l01_handlers_find_small_value() == 0) {
            s32 i;
            for (i = 0; i < 3; i++) {
                s32 home = (u32)key % 3; s32 step = key & 1;
                s32 slot = (u32)(home + i * (step + 1)) % 3;
                if (table->slots[slot].handler == 0 || table->slots[slot].handler == (s32)&gui_l01_removed_handler_small_value) {
                    table->slots[slot].handler = (s32)handler;
                    table->slots[slot].key = key;
                    table->count++;
                    return 1;
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L01_0051AD70 */

/* localdecomp:start func_L01_0051AE48 */
extern s32 gui_textbox_set_position(struct GuiElement *, f32 a, f32 b);

extern s32 gui_textbox_type_id_0051AE48[];
extern void gui_element_set_position_front(void *, f32, f32);
/* Sets the element's position if it is a text block element. Returns 1 then, else 0. */
s32 gui_textbox_set_position(struct GuiElement *element, f32 x, f32 y) {
    if (element->methods->is_kind(element, gui_textbox_type_id_0051AE48[0])) {
        gui_element_set_position_front(element, x, y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051AE48 */

/* localdecomp:start func_L01_0051AEB8 */
extern s32 gui_textbox_get_position(struct GuiElement *, s32 a, s32 b);
extern void gui_element_get_position_front();
extern s32 gui_textbox_type_id;

/* Reads the element's position into the two outputs if it is a text block element. Returns 1
   then, else 0. */
s32 gui_textbox_get_position(struct GuiElement *element, s32 x_out, s32 y_out) {
    if (element->methods->is_kind(element, gui_textbox_type_id)) {
        gui_element_get_position_front(element, x_out, y_out);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051AEB8 */

/* localdecomp:start func_L01_0051AF20 */
extern s32 gui_textbox_set_text(struct GuiElement *, s32 a);

extern void text_box_widget_set_text(void *, s32);
/* Sets the element's string (kept by pointer), restarting the block if it needs to if it is a
   text block element. Returns 1 then, else 0. */
s32 gui_textbox_set_text(struct GuiElement *element, s32 text) {
    if (element->methods->is_kind(element, gui_textbox_type_id)) {
        text_box_widget_set_text(element, text);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051AF20 */
