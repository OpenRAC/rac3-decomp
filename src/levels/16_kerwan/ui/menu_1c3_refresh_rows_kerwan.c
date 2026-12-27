#include "common.h"
#include "names/levels/data_16.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"
#include "names/variants/levels/16_kerwan/ui/menu_1c3_refresh_rows_kerwan.h"
#include "structs/globals_ui.h"


/* localdecomp:start func_L16_004ADE30 */
extern struct Menu1c3Rows menu_1c3_rows[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 challenge_mode_active();

/* Refreshes the available flag of each row of a table that ends at a zero id (probably the rows
   of a menu). By mode: 0 and 2 are set by their progress bit or challenge mode; 1 by any bit of
   its zero-ended list or challenge mode; 3 and any other mode by the saved byte D_00142693 or
   challenge mode. */
void menu_1c3_refresh_rows_kerwan(void) {
    s32 index = 0;
    s32 next_index;
    while (menu_1c3_rows[index].label_id != 0) {
        switch (menu_1c3_rows[index].kind) {
        case 0: {
            struct Menu1c3Rows *entry = &menu_1c3_rows[index];
            u8 available = 0;
            if ((popup_seen_bits[menu_1c3_rows[index].bit >> 2] & (1 << (menu_1c3_rows[index].bit & 31))) || challenge_mode_active()) available = 1;
            entry->flag = available;
            next_index = index + 1;
            break;
        }
        case 1: {
            s32 k;
            menu_1c3_rows[index].flag = 0;
            next_index = index + 1;
            for (k = 0; (*(u32 **)&menu_1c3_rows[index].bit)[k] != 0; k++) {
                u8 available = 0;
                if (menu_1c3_rows[index].flag || (popup_seen_bits[(*(u32 **)&menu_1c3_rows[index].bit)[k] >> 2] & (1 << ((*(u32 **)&menu_1c3_rows[index].bit)[k] & 31))) || challenge_mode_active()) available = 1;
                menu_1c3_rows[index].flag = available;
            }
            break;
        }
        case 2: {
            struct Menu1c3Rows *entry = &menu_1c3_rows[index];
            u8 available = 0;
            if ((popup_seen_bits[menu_1c3_rows[index].bit >> 2] & (1 << (menu_1c3_rows[index].bit & 31))) || challenge_mode_active()) available = 1;
            entry->flag = available;
            do { next_index = index + 1; } while (0);
            break;
        }
        case 3:
        case 4:
        default: {
            struct Menu1c3Rows *entry = &menu_1c3_rows[index];
            u8 available = 0;
            if (D_00142693[0] || challenge_mode_active()) available = 1;
            entry->flag = available;
            do { next_index = index + 1; } while (0);
            break;
        }
        }
        index = next_index;
    }
}
/* localdecomp:end func_L16_004ADE30 */
