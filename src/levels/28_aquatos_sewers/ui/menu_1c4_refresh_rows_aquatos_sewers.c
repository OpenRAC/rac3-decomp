#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_28.h"
#include "names/levels/level_28.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L28_00465CF8 */
extern struct Menu1c4Rows menu_1c4_rows[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 D_001D9358_sda;
__asm__(".extern D_001D9358_sda, 4");

/* Recomputes the flag byte of every entry in the table at `menu_1c4_rows` (probably whether each
   menu entry is unlocked), up to the entry with id 0. It tests one bit of `popup_seen_bits` (kinds 0
   and 2), all bits of a zero-ended list (kind 1) or the byte D_00142693 (kind 3); D_001D9358
   forces a pass, and other kinds are always set. */
void menu_1c4_refresh_rows_aquatos_sewers(void) {
    s32 index = 0;
    s32 next_index;
    while (menu_1c4_rows[index].label_id != 0) {
        switch (menu_1c4_rows[index].state) {
        case 1: {
            s32 j;
            menu_1c4_rows[index].flag = 1;
            next_index = index + 1;
            for (j = 0; ((u32 *)menu_1c4_rows[index].list)[j] != 0; j++) {
                u8 unlocked = 0;
                if ((menu_1c4_rows[index].flag && (popup_seen_bits[((u32 *)menu_1c4_rows[index].list)[j] >> 2] & (1 << (((u32 *)menu_1c4_rows[index].list)[j] & 31)))) || D_001D9358_sda) unlocked = 1;
                menu_1c4_rows[index].flag = unlocked;
            }
            break;
        }
        case 0:
        case 2: {
            struct Menu1c4Rows *entry = &menu_1c4_rows[index];
            u8 unlocked = 0;
            if ((popup_seen_bits[(u32)menu_1c4_rows[index].list >> 2] & (1 << ((u32)menu_1c4_rows[index].list & 31))) || D_001D9358_sda) unlocked = 1;
            entry->flag = unlocked;
            next_index = index + 1;
            break;
        }
        case 3: {
            struct Menu1c4Rows *entry = &menu_1c4_rows[index];
            u8 unlocked = 0;
            if (D_00142693[0] || D_001D9358_sda) unlocked = 1;
            entry->flag = unlocked;
            next_index = index + 1;
            break;
        }
        case 4:
        default:
            menu_1c4_rows[index].flag = 1;
            next_index = index + 1;
            break;
        }
        index = next_index;
    }
}
/* localdecomp:end func_L28_00465CF8 */
