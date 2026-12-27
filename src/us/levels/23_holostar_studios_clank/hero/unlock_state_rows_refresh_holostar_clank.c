#include "common.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"


/* localdecomp:start func_L23_0047BEF8 */
extern struct UnlockEntriesForced unlock_entries_forced_holostar_us[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
extern s32 unlock_entries_force_flag_holostar_us;
__asm__(".extern D_L23_001D94C8, 4");

/* Walks the table `unlock_entries_forced_holostar_us` and sets each entry's flag from the bits of a global bitset (ANDed
 * over a list for mode 1), or from a byte, ORed with a global flag. */
void unlock_entries_refresh_forced_holostar_us(void) {
    s32 i = 0;
    s32 n;
    while (unlock_entries_forced_holostar_us[i].key != 0) {
        switch (unlock_entries_forced_holostar_us[i].kind) {
        case 1: {
            s32 k;
            unlock_entries_forced_holostar_us[i].flag = 1;
            n = i + 1;
            for (k = 0; ((u32 *)unlock_entries_forced_holostar_us[i].list)[k] != 0; k++) {
                u8 v = 0;
                if ((unlock_entries_forced_holostar_us[i].flag && (popup_seen_bits_us[((u32 *)unlock_entries_forced_holostar_us[i].list)[k] >> 2] & (1 << (((u32 *)unlock_entries_forced_holostar_us[i].list)[k] & 31)))) || unlock_entries_force_flag_holostar_us) v = 1;
                unlock_entries_forced_holostar_us[i].flag = v;
            }
            break;
        }
        case 0:
        case 2: {
            struct UnlockEntriesForced *e = &unlock_entries_forced_holostar_us[i];
            u8 v = 0;
            if ((popup_seen_bits_us[(u32)unlock_entries_forced_holostar_us[i].list >> 2] & (1 << ((u32)unlock_entries_forced_holostar_us[i].list & 31))) || unlock_entries_force_flag_holostar_us) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 3: {
            struct UnlockEntriesForced *e = &unlock_entries_forced_holostar_us[i];
            u8 v = 0;
            if (D_00142693[0] || unlock_entries_force_flag_holostar_us) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 4:
        default:
            unlock_entries_forced_holostar_us[i].flag = 1;
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L23_0047BEF8 */
