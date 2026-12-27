#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_09.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "structs/globals_ui.h"


/* localdecomp:start func_L09_004B59E8 */
extern struct UnlockMenuEntries unlock_menu_entries[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 challenge_mode_active(void);

/* Refreshes the flag of every record in a table (ended by a zero first word) from the progress
   bits: by mode, one bit, all of a list of bits, or a fixed condition. Probably marks which
   entries are unlocked; challenge mode unlocks most. */
void unlock_menu_refresh_entries_tyhrranosis(void) {
    s32 i = 0;
    s32 n;
    while (unlock_menu_entries[i].title_text != 0) {
        switch (unlock_menu_entries[i].kind) {
        case 0: {
            struct UnlockMenuEntries *entry = &unlock_menu_entries[i];
            u8 unlocked = 0;
            if (challenge_mode_active() || (popup_seen_bits[unlock_menu_entries[i].data >> 2] & (1 << (unlock_menu_entries[i].data & 31)))) unlocked = 1;
            entry->unlocked = unlocked;
            n = i + 1;
            break;
        }
        case 1: {
            s32 k;
            unlock_menu_entries[i].unlocked = 1;
            n = i + 1;
            for (k = 0; (*(u32 **)&unlock_menu_entries[i].data)[k] != 0; k++) {
                struct UnlockMenuEntries *entry = &unlock_menu_entries[i];
                u8 unlocked = 0;
                if (challenge_mode_active() || (entry->unlocked && (popup_seen_bits[(*(u32 **)&unlock_menu_entries[i].data)[k] >> 2] & (1 << ((*(u32 **)&unlock_menu_entries[i].data)[k] & 31))))) unlocked = 1;
                entry->unlocked = unlocked;
            }
            break;
        }
        case 2: {
            struct UnlockMenuEntries *entry = &unlock_menu_entries[i];
            n = i + 1;
            entry->unlocked = (popup_seen_bits[unlock_menu_entries[i].data >> 2] & (1 << (unlock_menu_entries[i].data & 31))) != 0;
            break;
        }
        case 3: {
            struct UnlockMenuEntries *entry = &unlock_menu_entries[i];
            n = i + 1;
            entry->unlocked = D_00142693[0] != 0;
            entry->unlocked = challenge_mode_active();
            break;
        }
        case 4:
        default: {
            struct UnlockMenuEntries *entry = &unlock_menu_entries[i];
            if (entry->title_text == 0x1C3) {
                n = i + 1;
                entry->unlocked = 1;
            } else {
                n = i + 1;
                entry->unlocked = D_00142693[0] != 0;
                entry->unlocked = challenge_mode_active();
            }
            break;
        }
        }
        i = n;
    }
}
/* localdecomp:end func_L09_004B59E8 */
