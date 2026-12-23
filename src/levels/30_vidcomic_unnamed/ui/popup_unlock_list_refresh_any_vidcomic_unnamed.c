#include "common.h"
#include "names/levels/data_30.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "names/variants/levels/30_vidcomic_unnamed/ui/popup_unlock_list_refresh_any_vidcomic_unnamed.h"

typedef struct { s32 key; s32 p4; s32 p8; union { u32 bit; u32 *list; } bits; s32 mode; u8 unlocked; u8 pad[3]; } E_47C860;

/* localdecomp:start func_L30_0046ABB0 */
/* PAL port of the NTSC-U match src/us/levels/func_L30_00467440.c */

extern E_47C860 popup_unlock_list_any[];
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
        switch (popup_unlock_list_any[i].mode) {
        case 0: {
            E_47C860 *entry = &popup_unlock_list_any[i];
            u8 unlocked = 0;
            if ((popup_seen_bits[popup_unlock_list_any[i].bits.bit >> 2] & (1 << (popup_unlock_list_any[i].bits.bit & 31))) || challenge_mode_active()) unlocked = 1;
            entry->unlocked = unlocked;
            next = i + 1;
            break;
        }
        case 1: {
            s32 j;
            popup_unlock_list_any[i].unlocked = 0;
            next = i + 1;
            for (j = 0; popup_unlock_list_any[i].bits.list[j] != 0; j++) {
                u8 unlocked = 0;
                if (popup_unlock_list_any[i].unlocked || (popup_seen_bits[popup_unlock_list_any[i].bits.list[j] >> 2] & (1 << (popup_unlock_list_any[i].bits.list[j] & 31))) || challenge_mode_active()) unlocked = 1;
                popup_unlock_list_any[i].unlocked = unlocked;
            }
            break;
        }
        case 2: {
            E_47C860 *entry = &popup_unlock_list_any[i];
            u8 unlocked = 0;
            if ((popup_seen_bits[popup_unlock_list_any[i].bits.bit >> 2] & (1 << (popup_unlock_list_any[i].bits.bit & 31))) || challenge_mode_active()) unlocked = 1;
            entry->unlocked = unlocked;
            do { next = i + 1; } while (0);
            break;
        }
        case 3:
        case 4:
        default: {
            E_47C860 *entry = &popup_unlock_list_any[i];
            u8 unlocked = 0;
            if (D_00142693[0] || challenge_mode_active()) unlocked = 1;
            entry->unlocked = unlocked;
            do { next = i + 1; } while (0);
            break;
        }
        }
        i = next;
    }
}
/* localdecomp:end func_L30_0046ABB0 */
