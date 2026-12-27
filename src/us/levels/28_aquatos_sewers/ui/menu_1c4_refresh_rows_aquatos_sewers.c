#include "common.h"
#include "names/us/levels/level_28.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L28_00461F98 */
extern struct UnlockListEntriesOverride unlock_list_entries_override_aquatos_sewers_us[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
extern s32 D_001D9388_sda;
__asm__(".extern D_001D9388_sda, 4");

/* Walks a table of entries until a zero key and sets each entry's flag from the flag bits it
 * references: a bit, a list of bits, a fixed global, or always 1, depending on its mode. */
void aquatos_sewers_unlock_list_refresh_override_us(void) {
    s32 i = 0;
    s32 n;
    while (unlock_list_entries_override_aquatos_sewers_us[i].id != 0) {
        switch (unlock_list_entries_override_aquatos_sewers_us[i].type) {
        case 1: {
            s32 k;
            unlock_list_entries_override_aquatos_sewers_us[i].flag = 1;
            n = i + 1;
            for (k = 0; ((u32 *)unlock_list_entries_override_aquatos_sewers_us[i].list)[k] != 0; k++) {
                u8 v = 0;
                if ((unlock_list_entries_override_aquatos_sewers_us[i].flag && (popup_seen_bits_us[((u32 *)unlock_list_entries_override_aquatos_sewers_us[i].list)[k] >> 2] & (1 << (((u32 *)unlock_list_entries_override_aquatos_sewers_us[i].list)[k] & 31)))) || D_001D9388_sda) v = 1;
                unlock_list_entries_override_aquatos_sewers_us[i].flag = v;
            }
            break;
        }
        case 0:
        case 2: {
            struct UnlockListEntriesOverride *e = &unlock_list_entries_override_aquatos_sewers_us[i];
            u8 v = 0;
            if ((popup_seen_bits_us[(u32)unlock_list_entries_override_aquatos_sewers_us[i].list >> 2] & (1 << ((u32)unlock_list_entries_override_aquatos_sewers_us[i].list & 31))) || D_001D9388_sda) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 3: {
            struct UnlockListEntriesOverride *e = &unlock_list_entries_override_aquatos_sewers_us[i];
            u8 v = 0;
            if (D_00142693[0] || D_001D9388_sda) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 4:
        default:
            unlock_list_entries_override_aquatos_sewers_us[i].flag = 1;
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L28_00461F98 */
