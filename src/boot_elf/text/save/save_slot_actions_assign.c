#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/save/save_slot_actions_assign.h"
#include "structs/save_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3B6CD8.c's earlier functions (tools/port_from_us.py) */

/* localdecomp:start func_003B6E78 */
extern s32 save_screen_mode;
__asm__(".extern D_001D8A18_003B6E78, 4");
extern SaveSlotActionsAssignView D_001D8A48_003B6E78[1];
__asm__(".extern D_001D8A48_003B6E78, 8");
extern NewGameKeepProgressView save_slot_action_handlers[1];
__asm__(".extern D_001D8A4C, 16");
extern SaveScreenBuildRowsView memory_card_state[];
extern void save_slot_new_game();
extern void save_slot_load();
extern void save_slot_save();
extern void save_slot_save_level_1();
extern void save_slot_action_empty();
/* Marks all four save slots selectable and gives each the action for the screen's mode; in load
   mode an empty slot gets the sound-only action. */
void save_slot_actions_assign(s32 unused) {
    s32 slot;
    s32 mode = save_screen_mode;
    for (slot = 0; slot < 4; slot++) {
        D_001D8A48_003B6E78[slot].on = 1;
        switch (mode) {
        case 0: save_slot_action_handlers[slot].fn = save_slot_save; break;
        case 1:
            save_slot_action_handlers[slot].fn = save_slot_load;
            if (memory_card_state[slot].a[12] == -1) save_slot_action_handlers[slot].fn = save_slot_action_empty;
            break;
        case 2: save_slot_action_handlers[slot].fn = save_slot_new_game; break;
        case 3: save_slot_action_handlers[slot].fn = save_slot_save_level_1; break;
        }
    }
}
/* localdecomp:end func_003B6E78 */
