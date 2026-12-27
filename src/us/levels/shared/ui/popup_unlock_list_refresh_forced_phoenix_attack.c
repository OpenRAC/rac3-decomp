#include "common.h"
#include "names/us/levels/level_06.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L06_0047D968 */
extern struct PopupUnlockEntriesForcedPhoenixAttack popup_unlock_entries_forced_phoenix_attack_us[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
extern s32 D_001D9388_sda;
__asm__(".extern D_001D9388_sda, 4");

/* Walks the level's condition table and sets each entry's flag byte from global bit flags (single
 * bit, list of bits, or fixed byte, by entry mode), forcing it on when a global override is set. */
void popup_unlock_list_refresh_forced_phoenix_attack_us(void) {
    s32 i = 0;
    s32 n;
    while (popup_unlock_entries_forced_phoenix_attack_us[i].unk_00 != 0) {
        switch (popup_unlock_entries_forced_phoenix_attack_us[i].state) {
        case 1: {
            s32 k;
            popup_unlock_entries_forced_phoenix_attack_us[i].flag = 1;
            n = i + 1;
            for (k = 0; ((u32 *)popup_unlock_entries_forced_phoenix_attack_us[i].list)[k] != 0; k++) {
                u8 v = 0;
                if ((popup_unlock_entries_forced_phoenix_attack_us[i].flag && (popup_seen_bits_us[((u32 *)popup_unlock_entries_forced_phoenix_attack_us[i].list)[k] >> 2] & (1 << (((u32 *)popup_unlock_entries_forced_phoenix_attack_us[i].list)[k] & 31)))) || D_001D9388_sda) v = 1;
                popup_unlock_entries_forced_phoenix_attack_us[i].flag = v;
            }
            break;
        }
        case 0:
        case 2: {
            struct PopupUnlockEntriesForcedPhoenixAttack *e = &popup_unlock_entries_forced_phoenix_attack_us[i];
            u8 v = 0;
            if ((popup_seen_bits_us[(u32)popup_unlock_entries_forced_phoenix_attack_us[i].list >> 2] & (1 << ((u32)popup_unlock_entries_forced_phoenix_attack_us[i].list & 31))) || D_001D9388_sda) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 3: {
            struct PopupUnlockEntriesForcedPhoenixAttack *e = &popup_unlock_entries_forced_phoenix_attack_us[i];
            u8 v = 0;
            if (D_00142693[0] || D_001D9388_sda) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 4:
        default:
            popup_unlock_entries_forced_phoenix_attack_us[i].flag = 1;
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L06_0047D968 */
