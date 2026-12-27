#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_29.h"
#include "names/variants/levels/29_tyhrranosis_ranger_missions/ui/menu_1c4_refresh_rows_ranger_missions.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L29_004A9350 */
extern struct Menu1c4RowsRangerMissions menu_1c4_rows_ranger_missions[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 unlock_override_mylon;
__asm__(".extern D_001D9398_sda, 4");

/* Recomputes the flag byte of every entry in the table at `menu_1c4_rows_ranger_missions` (probably whether each
   menu entry is unlocked), up to the entry with id 0. It tests one bit of `popup_seen_bits` (kinds 0
   and 2), all bits of a zero-ended list (kind 1) or the byte D_00142693 (kind 3); `unlock_override_mylon`
   forces a pass, and other kinds are always set. */
void menu_1c4_refresh_rows_ranger_missions(void) {
    s32 index = 0;
    s32 next_index;
    while (menu_1c4_rows_ranger_missions[index].unk_00 != 0) {
        switch (menu_1c4_rows_ranger_missions[index].state) {
        case 1: {
            s32 j;
            menu_1c4_rows_ranger_missions[index].flag = 1;
            next_index = index + 1;
            for (j = 0; ((u32 *)menu_1c4_rows_ranger_missions[index].list)[j] != 0; j++) {
                u8 unlocked = 0;
                if ((menu_1c4_rows_ranger_missions[index].flag && (popup_seen_bits[((u32 *)menu_1c4_rows_ranger_missions[index].list)[j] >> 2] & (1 << (((u32 *)menu_1c4_rows_ranger_missions[index].list)[j] & 31)))) || unlock_override_mylon) unlocked = 1;
                menu_1c4_rows_ranger_missions[index].flag = unlocked;
            }
            break;
        }
        case 0:
        case 2: {
            struct Menu1c4RowsRangerMissions *entry = &menu_1c4_rows_ranger_missions[index];
            u8 unlocked = 0;
            if ((popup_seen_bits[(u32)menu_1c4_rows_ranger_missions[index].list >> 2] & (1 << ((u32)menu_1c4_rows_ranger_missions[index].list & 31))) || unlock_override_mylon) unlocked = 1;
            entry->flag = unlocked;
            next_index = index + 1;
            break;
        }
        case 3: {
            struct Menu1c4RowsRangerMissions *entry = &menu_1c4_rows_ranger_missions[index];
            u8 unlocked = 0;
            if (D_00142693[0] || unlock_override_mylon) unlocked = 1;
            entry->flag = unlocked;
            next_index = index + 1;
            break;
        }
        case 4:
        default:
            menu_1c4_rows_ranger_missions[index].flag = 1;
            next_index = index + 1;
            break;
        }
        index = next_index;
    }
}
/* localdecomp:end func_L29_004A9350 */
