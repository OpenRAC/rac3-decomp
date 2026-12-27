#include "common.h"
#include "names/levels/level_06.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/popup_unlock_list_refresh_forced_phoenix_attack.h"
#include "structs/globals_ui.h"


/* localdecomp:start func_L06_00480FA8 */
extern struct PopupUnlockEntriesForcedPhoenixAttack popup_unlock_entries_forced_phoenix_attack[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 popup_unlock_force_all_phoenix_attack;
__asm__(".extern D_L06_001D9358, 4");

/* Recomputes the flag of every entry in the table `popup_unlock_entries_forced_phoenix_attack`: a bit of `popup_seen_bits` (kinds 0 and
   2), all bits of a zero-ended list (kind 1), D_00142693 (kind 3) or always (others).
   `popup_unlock_force_all_phoenix_attack`, when nonzero, also sets it. */
void popup_unlock_list_refresh_forced_phoenix_attack(void) {
    s32 i = 0;
    s32 n;
    while (popup_unlock_entries_forced_phoenix_attack[i].unk_00 != 0) {
        switch (popup_unlock_entries_forced_phoenix_attack[i].state) {
        case 1: {
            s32 k;
            popup_unlock_entries_forced_phoenix_attack[i].flag = 1;
            n = i + 1;
            for (k = 0; ((u32 *)popup_unlock_entries_forced_phoenix_attack[i].list)[k] != 0; k++) {
                u8 v = 0;
                if ((popup_unlock_entries_forced_phoenix_attack[i].flag && (popup_seen_bits[((u32 *)popup_unlock_entries_forced_phoenix_attack[i].list)[k] >> 2] & (1 << (((u32 *)popup_unlock_entries_forced_phoenix_attack[i].list)[k] & 31)))) || popup_unlock_force_all_phoenix_attack) v = 1;
                popup_unlock_entries_forced_phoenix_attack[i].flag = v;
            }
            break;
        }
        case 0:
        case 2: {
            struct PopupUnlockEntriesForcedPhoenixAttack *e = &popup_unlock_entries_forced_phoenix_attack[i];
            u8 v = 0;
            if ((popup_seen_bits[(u32)popup_unlock_entries_forced_phoenix_attack[i].list >> 2] & (1 << ((u32)popup_unlock_entries_forced_phoenix_attack[i].list & 31))) || popup_unlock_force_all_phoenix_attack) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 3: {
            struct PopupUnlockEntriesForcedPhoenixAttack *e = &popup_unlock_entries_forced_phoenix_attack[i];
            u8 v = 0;
            if (D_00142693[0] || popup_unlock_force_all_phoenix_attack) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 4:
        default:
            popup_unlock_entries_forced_phoenix_attack[i].flag = 1;
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L06_00480FA8 */
