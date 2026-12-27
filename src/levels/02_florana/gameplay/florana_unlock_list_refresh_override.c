#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/level_02.h"
#include "names/variants/levels/02_florana/gameplay/florana_unlock_list_refresh_override.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L02_00474518 */
extern struct UnlockListEntriesOverride unlock_list_entries_override[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 unlock_override_mylon;
__asm__(".extern D_001D9398_sda, 4");

/* Refreshes the unlocked flag of each entry in a table ended by a zero first word. By mode: one
   progress bit, all bits of a list, the byte D_00142693, or always set; `unlock_override_mylon` nonzero sets
   it regardless. */
void florana_unlock_list_refresh_override(void) {
    s32 i = 0;
    s32 next;
    while (unlock_list_entries_override[i].id != 0) {
        switch (unlock_list_entries_override[i].type) {
        case 1: {
            s32 j;
            unlock_list_entries_override[i].flag = 1;
            next = i + 1;
            for (j = 0; ((u32 *)unlock_list_entries_override[i].list)[j] != 0; j++) {
                u8 unlocked = 0;
                if ((unlock_list_entries_override[i].flag && (popup_seen_bits[((u32 *)unlock_list_entries_override[i].list)[j] >> 2] & (1 << (((u32 *)unlock_list_entries_override[i].list)[j] & 31)))) || unlock_override_mylon) unlocked = 1;
                unlock_list_entries_override[i].flag = unlocked;
            }
            break;
        }
        case 0:
        case 2: {
            struct UnlockListEntriesOverride *entry = &unlock_list_entries_override[i];
            u8 unlocked = 0;
            if ((popup_seen_bits[(u32)unlock_list_entries_override[i].list >> 2] & (1 << ((u32)unlock_list_entries_override[i].list & 31))) || unlock_override_mylon) unlocked = 1;
            entry->flag = unlocked;
            next = i + 1;
            break;
        }
        case 3: {
            struct UnlockListEntriesOverride *entry = &unlock_list_entries_override[i];
            u8 unlocked = 0;
            if (D_00142693[0] || unlock_override_mylon) unlocked = 1;
            entry->flag = unlocked;
            next = i + 1;
            break;
        }
        case 4:
        default:
            unlock_list_entries_override[i].flag = 1;
            next = i + 1;
            break;
        }
        i = next;
    }
}
/* localdecomp:end func_L02_00474518 */
