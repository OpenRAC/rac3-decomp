#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/ui_types.h"
#include "structs/gui_handlers.h"

/* localdecomp:start func_L01_0051BF20 */

extern u8 gui_l01_removed_handler_corner_colors;
extern void *gui_l01_handlers_find_corner_colors(GuiHandlerTable *, u32);
/* Adds a handler under a key to the 8-entry table that `gui_l01_handlers_find_corner_colors` searches, in the first
   empty or removed slot of the probe sequence. Returns 0 if the table is full or already has the
   key. */
s32 gui_l01_handlers_add_corner_colors(GuiHandlerTable *table, u32 key, void *handler) {
    s32 probe;
    if (table->count >= 8 || gui_l01_handlers_find_corner_colors(table, key) != 0) return 0;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *occupant = table->slots[slot].handler;
        if (occupant == 0 || occupant == &gui_l01_removed_handler_corner_colors) {
            table->slots[slot].handler = handler;
            table->slots[slot].key = key;
            table->count++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_0051BF20 */
