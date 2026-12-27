#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_27.h"
#include "names/levels/level_27.h"
#include "names/variants/levels/27_aquatos_base/ui/popup_unlock_list_refresh_forced.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L27_00474338 */
extern struct PopupUnlockListForced popup_unlock_list_forced[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 popup_unlock_force_all;
__asm__(".extern D_001D9458_sda, 4");

/* Refreshes the unlocked flag of each entry in a table ended by a zero first word. By mode: one
   progress bit (0 and 2), all bits of a list (1), the byte D_00142693 (3), or always set;
   `popup_unlock_force_all` nonzero sets it regardless, and an empty list is always set. */
void popup_unlock_list_refresh_forced(void) {
    s32 i = 0;
    s32 next;
    while (popup_unlock_list_forced[i].key != 0) {
        switch (popup_unlock_list_forced[i].state) {
        case 1: {
            s32 j;
            popup_unlock_list_forced[i].unlocked = 1;
            next = i + 1;
            for (j = 0; ((u32 *)popup_unlock_list_forced[i].list)[j] != 0; j++) {
                u8 unlocked = 0;
                if ((popup_unlock_list_forced[i].unlocked && (popup_seen_bits[((u32 *)popup_unlock_list_forced[i].list)[j] >> 2] & (1 << (((u32 *)popup_unlock_list_forced[i].list)[j] & 31)))) || popup_unlock_force_all) unlocked = 1;
                popup_unlock_list_forced[i].unlocked = unlocked;
            }
            break;
        }
        case 0:
        case 2: {
            struct PopupUnlockListForced *entry = &popup_unlock_list_forced[i];
            u8 unlocked = 0;
            if ((popup_seen_bits[(u32)popup_unlock_list_forced[i].list >> 2] & (1 << ((u32)popup_unlock_list_forced[i].list & 31))) || popup_unlock_force_all) unlocked = 1;
            entry->unlocked = unlocked;
            next = i + 1;
            break;
        }
        case 3: {
            struct PopupUnlockListForced *entry = &popup_unlock_list_forced[i];
            u8 unlocked = 0;
            if (D_00142693[0] || popup_unlock_force_all) unlocked = 1;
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
/* localdecomp:end func_L27_00474338 */
