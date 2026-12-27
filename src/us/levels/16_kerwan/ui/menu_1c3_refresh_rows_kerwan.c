#include "common.h"
#include "names/us/levels/level_16.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L16_004AA350 */
extern struct Menu1c3Rows menu_1c3_rows_kerwan_us[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
extern s32 challenge_mode_active();

/* Walks the level's condition table and sets each entry's flag from global bit flags (single bit,
 * list of bits, or fixed byte, by entry mode), also true when challenge_mode_active returns
 * nonzero. */
void menu_1c3_refresh_rows_kerwan_us(void) {
    s32 i = 0;
    s32 n;
    while (menu_1c3_rows_kerwan_us[i].label_id != 0) {
        switch (menu_1c3_rows_kerwan_us[i].kind) {
        case 0: {
            struct Menu1c3Rows *e = &menu_1c3_rows_kerwan_us[i];
            u8 v = 0;
            if ((popup_seen_bits_us[menu_1c3_rows_kerwan_us[i].bit >> 2] & (1 << (menu_1c3_rows_kerwan_us[i].bit & 31))) || challenge_mode_active()) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 1: {
            s32 k;
            menu_1c3_rows_kerwan_us[i].flag = 0;
            n = i + 1;
            for (k = 0; (*(u32 **)&menu_1c3_rows_kerwan_us[i].bit)[k] != 0; k++) {
                u8 v = 0;
                if (menu_1c3_rows_kerwan_us[i].flag || (popup_seen_bits_us[(*(u32 **)&menu_1c3_rows_kerwan_us[i].bit)[k] >> 2] & (1 << ((*(u32 **)&menu_1c3_rows_kerwan_us[i].bit)[k] & 31))) || challenge_mode_active()) v = 1;
                menu_1c3_rows_kerwan_us[i].flag = v;
            }
            break;
        }
        case 2: {
            struct Menu1c3Rows *e = &menu_1c3_rows_kerwan_us[i];
            u8 v = 0;
            if ((popup_seen_bits_us[menu_1c3_rows_kerwan_us[i].bit >> 2] & (1 << (menu_1c3_rows_kerwan_us[i].bit & 31))) || challenge_mode_active()) v = 1;
            e->flag = v;
            do { n = i + 1; } while (0);
            break;
        }
        case 3:
        case 4:
        default: {
            struct Menu1c3Rows *e = &menu_1c3_rows_kerwan_us[i];
            u8 v = 0;
            if (D_00142693[0] || challenge_mode_active()) v = 1;
            e->flag = v;
            do { n = i + 1; } while (0);
            break;
        }
        }
        i = n;
    }
}
/* localdecomp:end func_L16_004AA350 */
