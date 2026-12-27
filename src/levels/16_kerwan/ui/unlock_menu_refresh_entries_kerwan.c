#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_16.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"
#include "structs/globals_ui.h"


/* localdecomp:start func_L16_004ACD00 */
/* rac3 src/levels/01_veldin/ui/unlock_menu_refresh_entries.c: `unlock_menu_refresh_entries_kerwan`, matched on master */

extern struct UnlockMenuEntries unlock_menu_entries[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 challenge_mode_active(void);

/* Refreshes the available flag of each row of a table that ends at a zero id (probably the rows
   of a menu). By mode: 0 is set by its progress bit or challenge mode; 1 needs every bit of its
   zero-ended list, or challenge mode; 2 is its progress bit alone; 3 and any other mode follow
   challenge mode, except that id 0x1C3 is always available. */
void unlock_menu_refresh_entries_kerwan(void) {
    s32 index = 0;
    s32 next_index;
    while (unlock_menu_entries[index].title_text != 0) {
        switch (unlock_menu_entries[index].kind) {
        case 0: {
            struct UnlockMenuEntries *entry = &unlock_menu_entries[index];
            u8 available = 0;
            if (challenge_mode_active() || (popup_seen_bits[unlock_menu_entries[index].data >> 2] & (1 << (unlock_menu_entries[index].data & 31)))) available = 1;
            entry->unlocked = available;
            next_index = index + 1;
            break;
        }
        case 1: {
            s32 k;
            unlock_menu_entries[index].unlocked = 1;
            next_index = index + 1;
            for (k = 0; (*(u32 **)&unlock_menu_entries[index].data)[k] != 0; k++) {
                struct UnlockMenuEntries *entry = &unlock_menu_entries[index];
                u8 available = 0;
                if (challenge_mode_active() || (entry->unlocked && (popup_seen_bits[(*(u32 **)&unlock_menu_entries[index].data)[k] >> 2] & (1 << ((*(u32 **)&unlock_menu_entries[index].data)[k] & 31))))) available = 1;
                entry->unlocked = available;
            }
            break;
        }
        case 2: {
            struct UnlockMenuEntries *entry = &unlock_menu_entries[index];
            next_index = index + 1;
            entry->unlocked = (popup_seen_bits[unlock_menu_entries[index].data >> 2] & (1 << (unlock_menu_entries[index].data & 31))) != 0;
            break;
        }
        case 3: {
            struct UnlockMenuEntries *entry = &unlock_menu_entries[index];
            next_index = index + 1;
            /* Overwritten by the next line, so this byte has no effect here. */
            entry->unlocked = D_00142693[0] != 0;
            entry->unlocked = challenge_mode_active();
            break;
        }
        case 4:
        default: {
            struct UnlockMenuEntries *entry = &unlock_menu_entries[index];
            if (entry->title_text == 0x1C3) {
                next_index = index + 1;
                entry->unlocked = 1;
            } else {
                next_index = index + 1;
                entry->unlocked = D_00142693[0] != 0;
                entry->unlocked = challenge_mode_active();
            }
            break;
        }
        }
        index = next_index;
    }
}
/* localdecomp:end func_L16_004ACD00 */
