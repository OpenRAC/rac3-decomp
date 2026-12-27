#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_23.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L23_0047F728 */
extern struct UnlockStateRows unlock_state_rows[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 unlock_state_rows_force_all_holostar_clank;
__asm__(".extern D_001D9498, 4");

/* Refreshes the flag of every entry in the table at `unlock_state_rows` by its mode: all bits of a
   list, one bit, a global byte, or always on. `unlock_state_rows_force_all_holostar_clank` forces the tested entries on. */
void unlock_state_rows_refresh_holostar_clank(void) {
    s32 i = 0;
    s32 next;
    while (unlock_state_rows[i].unk_00 != 0) {
        switch (unlock_state_rows[i].type) {
        case 1: {
            s32 k;
            unlock_state_rows[i].flag = 1;
            next = i + 1;
            for (k = 0; ((u32 *)unlock_state_rows[i].list)[k] != 0; k++) {
                u8 enabled = 0;
                if ((unlock_state_rows[i].flag && (popup_seen_bits[((u32 *)unlock_state_rows[i].list)[k] >> 2] & (1 << (((u32 *)unlock_state_rows[i].list)[k] & 31)))) || unlock_state_rows_force_all_holostar_clank) enabled = 1;
                unlock_state_rows[i].flag = enabled;
            }
            break;
        }
        case 0:
        case 2: {
            struct UnlockStateRows *entry = &unlock_state_rows[i];
            u8 enabled = 0;
            if ((popup_seen_bits[(u32)unlock_state_rows[i].list >> 2] & (1 << ((u32)unlock_state_rows[i].list & 31))) || unlock_state_rows_force_all_holostar_clank) enabled = 1;
            entry->flag = enabled;
            next = i + 1;
            break;
        }
        case 3: {
            struct UnlockStateRows *entry = &unlock_state_rows[i];
            u8 enabled = 0;
            if (D_00142693[0] || unlock_state_rows_force_all_holostar_clank) enabled = 1;
            entry->flag = enabled;
            next = i + 1;
            break;
        }
        case 4:
        default:
            unlock_state_rows[i].flag = 1;
            next = i + 1;
            break;
        }
        i = next;
    }
}
/* localdecomp:end func_L23_0047F728 */
