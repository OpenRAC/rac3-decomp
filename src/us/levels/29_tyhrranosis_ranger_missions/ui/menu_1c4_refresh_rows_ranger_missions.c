#include "common.h"
#include "names/us/levels/level_29.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L29_004A57F0 */
extern struct Menu1c4RowsRangerMissions menu_1c4_rows_ranger_missions_us[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
extern s32 D_001D93C8_sda;
__asm__(".extern D_001D93C8_sda, 4");

/* Fills the flag byte of each entry of a table: from a bit in a global bit array, from all bits of
 * a list, from a global byte, or fixed to 1 by mode; a global override flag forces the bit-based
 * ones on. */
void menu_1c4_refresh_rows_ranger_missions_us(void) {
    s32 i = 0;
    s32 n;
    while (menu_1c4_rows_ranger_missions_us[i].unk_00 != 0) {
        switch (menu_1c4_rows_ranger_missions_us[i].state) {
        case 1: {
            s32 k;
            menu_1c4_rows_ranger_missions_us[i].flag = 1;
            n = i + 1;
            for (k = 0; ((u32 *)menu_1c4_rows_ranger_missions_us[i].list)[k] != 0; k++) {
                u8 v = 0;
                if ((menu_1c4_rows_ranger_missions_us[i].flag && (popup_seen_bits_us[((u32 *)menu_1c4_rows_ranger_missions_us[i].list)[k] >> 2] & (1 << (((u32 *)menu_1c4_rows_ranger_missions_us[i].list)[k] & 31)))) || D_001D93C8_sda) v = 1;
                menu_1c4_rows_ranger_missions_us[i].flag = v;
            }
            break;
        }
        case 0:
        case 2: {
            struct Menu1c4RowsRangerMissions *e = &menu_1c4_rows_ranger_missions_us[i];
            u8 v = 0;
            if ((popup_seen_bits_us[(u32)menu_1c4_rows_ranger_missions_us[i].list >> 2] & (1 << ((u32)menu_1c4_rows_ranger_missions_us[i].list & 31))) || D_001D93C8_sda) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 3: {
            struct Menu1c4RowsRangerMissions *e = &menu_1c4_rows_ranger_missions_us[i];
            u8 v = 0;
            if (D_00142693[0] || D_001D93C8_sda) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 4:
        default:
            menu_1c4_rows_ranger_missions_us[i].flag = 1;
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L29_004A57F0 */
