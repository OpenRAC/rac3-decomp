#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L01_00498378 */
extern struct UnlockMenuEntries unlock_menu_entries_us[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
extern s32 challenge_mode_active(void);

/* Walks a table of entries until one with a zero first field, and sets each entry's flag from its
 * mode: a bit test in the global flag words, an AND over a list of bits, or the result of
 * `challenge_mode_active`, challenge_mode_active. */
void unlock_menu_refresh_entries(void) {
    s32 i = 0;
    s32 n;
    while (unlock_menu_entries_us[i].title_text != 0) {
        switch (unlock_menu_entries_us[i].kind) {
        case 0: {
            struct UnlockMenuEntries *e = &unlock_menu_entries_us[i];
            u8 v = 0;
            if (challenge_mode_active() || (popup_seen_bits_us[unlock_menu_entries_us[i].data >> 2] & (1 << (unlock_menu_entries_us[i].data & 31)))) v = 1;
            e->unlocked = v;
            n = i + 1;
            break;
        }
        case 1: {
            s32 k;
            unlock_menu_entries_us[i].unlocked = 1;
            n = i + 1;
            for (k = 0; (*(u32 **)&unlock_menu_entries_us[i].data)[k] != 0; k++) {
                struct UnlockMenuEntries *e = &unlock_menu_entries_us[i];
                u8 v = 0;
                if (challenge_mode_active() || (e->unlocked && (popup_seen_bits_us[(*(u32 **)&unlock_menu_entries_us[i].data)[k] >> 2] & (1 << ((*(u32 **)&unlock_menu_entries_us[i].data)[k] & 31))))) v = 1;
                e->unlocked = v;
            }
            break;
        }
        case 2: {
            struct UnlockMenuEntries *e = &unlock_menu_entries_us[i];
            n = i + 1;
            e->unlocked = (popup_seen_bits_us[unlock_menu_entries_us[i].data >> 2] & (1 << (unlock_menu_entries_us[i].data & 31))) != 0;
            break;
        }
        case 3: {
            struct UnlockMenuEntries *e = &unlock_menu_entries_us[i];
            n = i + 1;
            e->unlocked = D_00142693[0] != 0;
            e->unlocked = challenge_mode_active();
            break;
        }
        case 4:
        default: {
            struct UnlockMenuEntries *e = &unlock_menu_entries_us[i];
            if (e->title_text == 0x1C3) {
                n = i + 1;
                e->unlocked = 1;
            } else {
                n = i + 1;
                e->unlocked = D_00142693[0] != 0;
                e->unlocked = challenge_mode_active();
            }
            break;
        }
        }
        i = n;
    }
}
/* localdecomp:end func_L01_00498378 */
