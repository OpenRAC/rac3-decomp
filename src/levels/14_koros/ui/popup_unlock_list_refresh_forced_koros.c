#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_14.h"
#include "names/levels/level_14.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L14_00488728 */
extern struct PopupUnlockListForced popup_unlock_list_forced[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 popup_unlock_force_all_koros;
__asm__(".extern D_L14_001D9458, 4");

/* Refreshes the unlocked flag of each row in a zero-ended table (probably menu rows) from a game
   bit, all bits of a list or D_00142693; a non-zero `popup_unlock_force_all_koros` unlocks them too, and other
   modes are always unlocked. */
void popup_unlock_list_refresh_forced_koros(void) {
    s32 i = 0;
    s32 next;
    while (popup_unlock_list_forced[i].key != 0) {
        switch (popup_unlock_list_forced[i].state) {
        case 1: {
            s32 k;
            popup_unlock_list_forced[i].unlocked = 1;
            next = i + 1;
            for (k = 0; ((u32 *)popup_unlock_list_forced[i].list)[k] != 0; k++) {
                u8 unlocked = 0;
                if ((popup_unlock_list_forced[i].unlocked && (popup_seen_bits[((u32 *)popup_unlock_list_forced[i].list)[k] >> 2] & (1 << (((u32 *)popup_unlock_list_forced[i].list)[k] & 31)))) || popup_unlock_force_all_koros) unlocked = 1;
                popup_unlock_list_forced[i].unlocked = unlocked;
            }
            break;
        }
        case 0:
        case 2: {
            struct PopupUnlockListForced *entry = &popup_unlock_list_forced[i];
            u8 unlocked = 0;
            if ((popup_seen_bits[(u32)popup_unlock_list_forced[i].list >> 2] & (1 << ((u32)popup_unlock_list_forced[i].list & 31))) || popup_unlock_force_all_koros) unlocked = 1;
            entry->unlocked = unlocked;
            next = i + 1;
            break;
        }
        case 3: {
            struct PopupUnlockListForced *entry = &popup_unlock_list_forced[i];
            u8 unlocked = 0;
            if (D_00142693[0] || popup_unlock_force_all_koros) unlocked = 1;
            entry->unlocked = unlocked;
            next = i + 1;
            break;
        }
        case 4:
        default:
            popup_unlock_list_forced[i].unlocked = 1;
            next = i + 1;
            break;
        }
        i = next;
    }
}
/* localdecomp:end func_L14_00488728 */
