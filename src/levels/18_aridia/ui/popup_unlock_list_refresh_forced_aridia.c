#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_18.h"
#include "names/levels/level_18.h"
#include "names/variants/levels/18_aridia/ui/popup_unlock_list_refresh_forced_aridia.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L18_004B0948 */
extern struct PopupUnlockListForced popup_unlock_list_forced[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 unlock_override_mylon;
__asm__(".extern D_001D9398_sda, 4");

/* Refreshes the available flag of each row of a table that ends at a zero id (probably the rows
   of a menu). By mode: 0 and 2 are set by their progress bit; 1 needs every bit of its
   zero-ended list; 3 follows the saved byte D_00142693; any other mode is always available.
   `unlock_override_mylon` (probably the challenge-mode flag) also sets modes 0 to 3. */
void popup_unlock_list_refresh_forced_aridia(void) {
    s32 index = 0;
    s32 next_index;
    while (popup_unlock_list_forced[index].key != 0) {
        switch (popup_unlock_list_forced[index].state) {
        case 1: {
            s32 k;
            popup_unlock_list_forced[index].unlocked = 1;
            next_index = index + 1;
            for (k = 0; ((u32 *)popup_unlock_list_forced[index].list)[k] != 0; k++) {
                u8 available = 0;
                if ((popup_unlock_list_forced[index].unlocked && (popup_seen_bits[((u32 *)popup_unlock_list_forced[index].list)[k] >> 2] & (1 << (((u32 *)popup_unlock_list_forced[index].list)[k] & 31)))) || unlock_override_mylon) available = 1;
                popup_unlock_list_forced[index].unlocked = available;
            }
            break;
        }
        case 0:
        case 2: {
            struct PopupUnlockListForced *entry = &popup_unlock_list_forced[index];
            u8 available = 0;
            if ((popup_seen_bits[(u32)popup_unlock_list_forced[index].list >> 2] & (1 << ((u32)popup_unlock_list_forced[index].list & 31))) || unlock_override_mylon) available = 1;
            entry->unlocked = available;
            next_index = index + 1;
            break;
        }
        case 3: {
            struct PopupUnlockListForced *entry = &popup_unlock_list_forced[index];
            u8 available = 0;
            if (D_00142693[0] || unlock_override_mylon) available = 1;
            entry->unlocked = available;
            next_index = index + 1;
            break;
        }
        case 4:
        default:
            popup_unlock_list_forced[index].unlocked = 1;
            next_index = index + 1;
            break;
        }
        index = next_index;
    }
}
/* localdecomp:end func_L18_004B0948 */
