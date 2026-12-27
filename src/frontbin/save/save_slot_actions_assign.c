#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/save/save_slot_actions_assign.h"
#include "structs/save_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3B69F8.c's earlier functions */
extern void save_slot_action_empty(void);

extern s32 save_screen_mode;
extern SaveSlotActionsAssignView D_001D8A48_003B6AC0[1];
extern NewGameKeepProgressView save_slot_action_handlers[1];
extern SaveScreenBuildRowsView memory_card_state[];
extern void save_slot_new_game();
extern void save_slot_load();
extern void save_slot_save();
extern void save_slot_save_level_1();
/* localdecomp:start func_003B6AC0 */
/* from boot_elf's `save_slot_actions_assign` (its twin); the types and externs are the file's */
__asm__(".extern D_001D8A18_003B6AC0, 4");
__asm__(".extern D_001D8A48_003B6AC0, 8");
__asm__(".extern D_001D8A4C, 16");
/* Marks all four save slots selectable and gives each the action for the screen's mode
   (`save_screen_mode`). In load mode (1) an empty slot gets the sound-only action. */
void save_slot_actions_assign(s32 unused) {
    s32 slot;
    s32 mode = save_screen_mode;
    for (slot = 0; slot < 4; slot++) {
        D_001D8A48_003B6AC0[slot].on = 1;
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
/* localdecomp:end func_003B6AC0 */
