#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L01_0049BBD8 */
extern struct UnlockMenuEntries unlock_menu_entries[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 challenge_mode_active(void);

/* Recomputes the unlocked flag of every row in the unlockable-entries menu from its mode: a game
   bit, a list of game bits that must all be set, or challenge mode. */
void unlock_menu_refresh_entries(void) {
    s32 i = 0;
    s32 next;
    while (unlock_menu_entries[i].title_text != 0) {
        switch (unlock_menu_entries[i].kind) {
        case 0: {
            struct UnlockMenuEntries *entry = &unlock_menu_entries[i];
            u8 unlocked = 0;
            if (challenge_mode_active() || (popup_seen_bits[unlock_menu_entries[i].data >> 2] & (1 << (unlock_menu_entries[i].data & 31)))) unlocked = 1;
            entry->unlocked = unlocked;
            next = i + 1;
            break;
        }
        case 1: {
            s32 k;
            unlock_menu_entries[i].unlocked = 1;
            next = i + 1;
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
            next = i + 1;
            entry->unlocked = (popup_seen_bits[unlock_menu_entries[i].data >> 2] & (1 << (unlock_menu_entries[i].data & 31))) != 0;
            break;
        }
        case 3: {
            struct UnlockMenuEntries *entry = &unlock_menu_entries[i];
            next = i + 1;
            entry->unlocked = D_00142693[0] != 0;
            entry->unlocked = challenge_mode_active();
            break;
        }
        case 4:
        default: {
            struct UnlockMenuEntries *entry = &unlock_menu_entries[i];
            if (entry->title_text == 0x1C3) {
                next = i + 1;
                entry->unlocked = 1;
            } else {
                next = i + 1;
                entry->unlocked = D_00142693[0] != 0;
                entry->unlocked = challenge_mode_active();
            }
            break;
        }
        }
        i = next;
    }
}
/* localdecomp:end func_L01_0049BBD8 */
