#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/gui_text_set_size.h"
#include "structs/shared_ui_records.h"
#include "structs/gui.h"
#include "structs/ui_types.h"
#include "structs/gui_handlers.h"


/* localdecomp:start func_L01_0051A4A8 */

extern u8 gui_l01_removed_handler_set_text;
extern void *gui_l01_handlers_find_set_text(GuiHandlerTable *, u32);
/* Adds a handler under a key to the 8-entry table that `gui_l01_handlers_find_set_text` searches, in the first
   empty or removed slot of the probe sequence. Returns 0 if the table is full or already has the
   key. */
s32 gui_l01_handlers_add_set_text(GuiHandlerTable *table, u32 key, void *handler) {
    s32 probe;
    if (table->count >= 8 || gui_l01_handlers_find_set_text(table, key) != 0) return 0;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *occupant = table->slots[slot].handler;
        if (occupant == 0 || occupant == &gui_l01_removed_handler_set_text) {
            table->slots[slot].handler = handler;
            table->slots[slot].key = key;
            table->count++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_0051A4A8 */

/* localdecomp:start func_L01_0051A578 */
extern s32 gui_text_set_size(struct GuiElement *p, f32 a, f32 b);
extern s32 gui_text_type_id_l01[];

/* Sets the element's width and height if it is a text element. Returns 1 then, else 0. */
s32 gui_text_set_size(struct GuiElement *element, f32 width, f32 height) {
    if (element->methods->is_kind(element, gui_text_type_id_l01[0])) {
        element->width = width;
        element->height = height;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051A578 */
