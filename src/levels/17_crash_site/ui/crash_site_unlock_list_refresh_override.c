#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_17.h"
#include "names/levels/level_17.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L17_004771A8 */
extern struct UnlockListEntriesOverride unlock_list_entries_override[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 unlock_override;
__asm__(".extern D_L17_001D93D8, 4");

/* Refreshes the available flag of each row of a table that ends at a zero id (probably the rows
   of a menu). By mode: 0 and 2 are set by their progress bit; 1 needs every bit of its
   zero-ended list; 3 follows the saved byte D_00142693; any other mode is always available.
   `unlock_override` (probably the challenge-mode flag) also sets modes 0 to 3. */
void crash_site_unlock_list_refresh_override(void) {
    s32 index = 0;
    s32 next_index;
    while (unlock_list_entries_override[index].id != 0) {
        switch (unlock_list_entries_override[index].type) {
        case 1: {
            s32 k;
            unlock_list_entries_override[index].flag = 1;
            next_index = index + 1;
            for (k = 0; ((u32 *)unlock_list_entries_override[index].list)[k] != 0; k++) {
                u8 available = 0;
                if ((unlock_list_entries_override[index].flag && (popup_seen_bits[((u32 *)unlock_list_entries_override[index].list)[k] >> 2] & (1 << (((u32 *)unlock_list_entries_override[index].list)[k] & 31)))) || unlock_override) available = 1;
                unlock_list_entries_override[index].flag = available;
            }
            break;
        }
        case 0:
        case 2: {
            struct UnlockListEntriesOverride *entry = &unlock_list_entries_override[index];
            u8 available = 0;
            if ((popup_seen_bits[(u32)unlock_list_entries_override[index].list >> 2] & (1 << ((u32)unlock_list_entries_override[index].list & 31))) || unlock_override) available = 1;
            entry->flag = available;
            next_index = index + 1;
            break;
        }
        case 3: {
            struct UnlockListEntriesOverride *entry = &unlock_list_entries_override[index];
            u8 available = 0;
            if (D_00142693[0] || unlock_override) available = 1;
            entry->flag = available;
            next_index = index + 1;
            break;
        }
        case 4:
        default:
            unlock_list_entries_override[index].flag = 1;
            next_index = index + 1;
            break;
        }
        index = next_index;
    }
}
/* localdecomp:end func_L17_004771A8 */
