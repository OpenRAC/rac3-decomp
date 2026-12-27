#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/gui_text_set_position.h"
#include "structs/shared_ui_records.h"
#include "structs/gui.h"
#include "structs/ui_types.h"
#include "structs/gui_handlers.h"



/* localdecomp:start func_L01_0051A1E8 */
extern s32 gui_text_set_position(struct GuiElement *p, f32 a, f32 b);

extern s32 gui_text_type_id_l01_0051A1E8[];
/* Sets the element's position if it is a text element. Returns 1 then, else 0. */
s32 gui_text_set_position(struct GuiElement *element, f32 x, f32 y) {
    if (element->methods->is_kind(element, gui_text_type_id_l01_0051A1E8[0])) {
        element->x = x;
        element->y = y;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051A1E8 */

/* localdecomp:start func_L01_0051A250 */

extern u8 gui_l01_removed_handler_f32x2;
extern void *gui_l01_handlers_find_f32x2(GuiHandlerTable *, u32);
/* Adds a handler under a key to the 8-entry table that `gui_l01_handlers_find_f32x2` searches, in the first
   empty or removed slot of the probe sequence. Returns 0 if the table is full or already has the
   key. */
s32 gui_l01_handlers_add_f32x2(GuiHandlerTable *table, u32 key, void *handler) {
    s32 probe;
    if (table->count >= 8 || gui_l01_handlers_find_f32x2(table, key) != 0) return 0;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *occupant = table->slots[slot].handler;
        if (occupant == 0 || occupant == &gui_l01_removed_handler_f32x2) {
            table->slots[slot].handler = handler;
            table->slots[slot].key = key;
            table->count++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_0051A250 */

/* localdecomp:start func_L01_0051A320 */
extern s32 gui_text_type_id_l01_0051A320;
extern void gui_element_get_position_front();

/* Reads the element's position into the two outputs if it is a text element. Returns 1 then,
   else 0. */
s32 gui_text_get_position(struct GuiElement *element, u32 x_out, void *y_out) {
    if (element->methods->is_kind(element, gui_text_type_id_l01_0051A320)) {
        gui_element_get_position_front(element, x_out, y_out);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051A320 */

/* localdecomp:start func_L01_0051A388 */

extern u8 gui_l01_removed_handler_get_pair;
extern void *gui_l01_handlers_find_get_pair(GuiHandlerTable *, u32);
/* Adds a handler under a key to the 8-entry table that `gui_l01_handlers_find_get_pair` searches, in the first
   empty or removed slot of the probe sequence. Returns 0 if the table is full or already has the
   key. */
s32 gui_l01_handlers_add_get_pair(GuiHandlerTable *table, u32 key, void *handler) {
    s32 probe;
    if (table->count >= 8 || gui_l01_handlers_find_get_pair(table, key) != 0) return 0;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *occupant = table->slots[slot].handler;
        if (occupant == 0 || occupant == &gui_l01_removed_handler_get_pair) {
            table->slots[slot].handler = handler;
            table->slots[slot].key = key;
            table->count++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_0051A388 */
