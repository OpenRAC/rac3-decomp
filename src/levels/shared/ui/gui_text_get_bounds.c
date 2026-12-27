#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/gui_text_get_bounds.h"
#include "structs/gui.h"
#include "structs/ui_types.h"
#include "structs/gui_handlers.h"



/* localdecomp:start func_L01_0051AB78 */
extern s32 gui_text_get_bounds(struct GuiElement *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4);

extern s32 gui_text_type_id_l01;
extern GuiSpriteBoundsCopy gui_root_rect_l01;
/* Computes the element's bounds with `gui_root_rect_l01` as the parent rectangle and writes left,
   top, right and bottom to the four outputs if it is a text element. Returns 1 then, else 0. */
s32 gui_text_get_bounds(struct GuiElement *element, f32 *left_out, f32 *top_out, f32 *right_out, f32 *bottom_out) {
    GuiSpriteBoundsCopy parent_rect;
    f32 rect[4];
    if (element->methods->is_kind(element, gui_text_type_id_l01) != 0) {
        parent_rect = gui_root_rect_l01;
        element->methods->get_bounds(element, &parent_rect, rect, 1);
        *left_out = rect[0];
        *top_out = rect[1];
        *right_out = rect[2];
        *bottom_out = rect[3];
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051AB78 */

/* localdecomp:start func_L01_0051AC50 */

extern u8 gui_l01_removed_handler_get_bounds;
extern void *gui_l01_handlers_find_get_bounds(GuiHandlerTable *, u32);
/* Adds a handler under a key to the 8-entry table that `gui_l01_handlers_find_get_bounds` searches, in the first
   empty or removed slot of the probe sequence. Returns 0 if the table is full or already has the
   key. */
s32 gui_l01_handlers_add_get_bounds(GuiHandlerTable *table, u32 key, void *handler) {
    s32 probe;
    if (table->count >= 8 || gui_l01_handlers_find_get_bounds(table, key) != 0) return 0;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *occupant = table->slots[slot].handler;
        if (occupant == 0 || occupant == &gui_l01_removed_handler_get_bounds) {
            table->slots[slot].handler = handler;
            table->slots[slot].key = key;
            table->count++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_0051AC50 */
