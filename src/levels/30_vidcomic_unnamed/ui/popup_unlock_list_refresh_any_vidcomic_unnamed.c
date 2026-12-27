#include "common.h"
#include "names/levels/data_30.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "names/variants/levels/30_vidcomic_unnamed/ui/popup_unlock_list_refresh_any_vidcomic_unnamed.h"
#include "structs/globals_ui.h"


/* localdecomp:start func_L30_0046ABB0 */
extern struct PopupUnlockListAny popup_unlock_list_any[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 challenge_mode_active();

/* Refreshes the unlocked flag of each entry of a table ended by a zero first word. By mode: one
   progress bit (0 and 2), any bit of a list (1), or the byte D_00142693 (otherwise); challenge
   mode unlocks every entry. */
void popup_unlock_list_refresh_any_vidcomic_unnamed(void) {
    s32 i = 0;
    s32 next;
    while (popup_unlock_list_any[i].key != 0) {
        switch (popup_unlock_list_any[i].kind) {
        case 0: {
            struct PopupUnlockListAny *entry = &popup_unlock_list_any[i];
            u8 unlocked = 0;
            if ((popup_seen_bits[(u32)popup_unlock_list_any[i].bit >> 2] & (1 << ((u32)popup_unlock_list_any[i].bit & 31))) || challenge_mode_active()) unlocked = 1;
            entry->flag = unlocked;
            next = i + 1;
            break;
        }
        case 1: {
            s32 j;
            popup_unlock_list_any[i].flag = 0;
            next = i + 1;
            for (j = 0; ((u32 *)popup_unlock_list_any[i].bit)[j] != 0; j++) {
                u8 unlocked = 0;
                if (popup_unlock_list_any[i].flag || (popup_seen_bits[((u32 *)popup_unlock_list_any[i].bit)[j] >> 2] & (1 << (((u32 *)popup_unlock_list_any[i].bit)[j] & 31))) || challenge_mode_active()) unlocked = 1;
                popup_unlock_list_any[i].flag = unlocked;
            }
            break;
        }
        case 2: {
            struct PopupUnlockListAny *entry = &popup_unlock_list_any[i];
            u8 unlocked = 0;
            if ((popup_seen_bits[(u32)popup_unlock_list_any[i].bit >> 2] & (1 << ((u32)popup_unlock_list_any[i].bit & 31))) || challenge_mode_active()) unlocked = 1;
            entry->flag = unlocked;
            do { next = i + 1; } while (0);
            break;
        }
        case 3:
        case 4:
        default: {
            struct PopupUnlockListAny *entry = &popup_unlock_list_any[i];
            u8 unlocked = 0;
            if (D_00142693[0] || challenge_mode_active()) unlocked = 1;
            entry->flag = unlocked;
            do { next = i + 1; } while (0);
            break;
        }
        }
        i = next;
    }
}
/* localdecomp:end func_L30_0046ABB0 */
