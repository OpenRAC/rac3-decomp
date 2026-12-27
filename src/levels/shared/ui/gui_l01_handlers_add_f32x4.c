#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/ui_types.h"
#include "structs/gui_handlers.h"

/* localdecomp:start func_L01_0051CC68 */

extern u8 gui_l01_removed_handler_f32x4;
extern void *gui_handler_table_find_b(GuiHandlerTable *, u32);
/* Adds a handler under a key to the 8-entry table that `gui_handler_table_find_b` searches, in the first
   empty or removed slot of the probe sequence. Returns 0 if the table is full or already has the
   key. */
s32 gui_l01_handlers_add_f32x4(GuiHandlerTable *table, u32 key, void *handler) {
    s32 probe;
    if (table->count >= 8 || gui_handler_table_find_b(table, key) != 0) return 0;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *occupant = table->slots[slot].handler;
        if (occupant == 0 || occupant == &gui_l01_removed_handler_f32x4) {
            table->slots[slot].handler = handler;
            table->slots[slot].key = key;
            table->count++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_0051CC68 */
