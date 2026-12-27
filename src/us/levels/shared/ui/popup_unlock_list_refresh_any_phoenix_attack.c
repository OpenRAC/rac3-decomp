#include "common.h"
#include "names/us/levels/level_06.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L06_0047C860 */
extern struct PopupUnlockEntriesAnyPhoenixAttack popup_unlock_entries_any_phoenix_attack_us[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
extern s32 challenge_mode_active();

/* Walks the `popup_unlock_entries_any_phoenix_attack_us` table and sets each row's flag from a bit (or any of a list of bits) in
 * `popup_seen_bits_us`, or from D_00142693, or when challenge_mode_active returns true. */
void popup_unlock_list_refresh_any_phoenix_attack_us(void) {
    s32 i = 0;
    s32 n;
    while (popup_unlock_entries_any_phoenix_attack_us[i].unk_00 != 0) {
        switch (popup_unlock_entries_any_phoenix_attack_us[i].state) {
        case 0: {
            struct PopupUnlockEntriesAnyPhoenixAttack *e = &popup_unlock_entries_any_phoenix_attack_us[i];
            u8 v = 0;
            if ((popup_seen_bits_us[(u32)popup_unlock_entries_any_phoenix_attack_us[i].bit >> 2] & (1 << ((u32)popup_unlock_entries_any_phoenix_attack_us[i].bit & 31))) || challenge_mode_active()) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 1: {
            s32 k;
            popup_unlock_entries_any_phoenix_attack_us[i].flag = 0;
            n = i + 1;
            for (k = 0; ((u32 *)popup_unlock_entries_any_phoenix_attack_us[i].bit)[k] != 0; k++) {
                u8 v = 0;
                if (popup_unlock_entries_any_phoenix_attack_us[i].flag || (popup_seen_bits_us[((u32 *)popup_unlock_entries_any_phoenix_attack_us[i].bit)[k] >> 2] & (1 << (((u32 *)popup_unlock_entries_any_phoenix_attack_us[i].bit)[k] & 31))) || challenge_mode_active()) v = 1;
                popup_unlock_entries_any_phoenix_attack_us[i].flag = v;
            }
            break;
        }
        case 2: {
            struct PopupUnlockEntriesAnyPhoenixAttack *e = &popup_unlock_entries_any_phoenix_attack_us[i];
            u8 v = 0;
            if ((popup_seen_bits_us[(u32)popup_unlock_entries_any_phoenix_attack_us[i].bit >> 2] & (1 << ((u32)popup_unlock_entries_any_phoenix_attack_us[i].bit & 31))) || challenge_mode_active()) v = 1;
            e->flag = v;
            do { n = i + 1; } while (0);
            break;
        }
        case 3:
        case 4:
        default: {
            struct PopupUnlockEntriesAnyPhoenixAttack *e = &popup_unlock_entries_any_phoenix_attack_us[i];
            u8 v = 0;
            if (D_00142693[0] || challenge_mode_active()) v = 1;
            e->flag = v;
            do { n = i + 1; } while (0);
            break;
        }
        }
        i = n;
    }
}
/* localdecomp:end func_L06_0047C860 */
