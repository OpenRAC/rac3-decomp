#include "common.h"
#include "names/us/levels/level_21.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L21_00470418 */
extern struct Menu1c3Rows menu_1c3_rows_obani_us[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
extern s32 challenge_mode_active();

/* Walks a table of entries (until a zero first field) and sets each entry's flag byte from game
 * flag bits (one bit, or any of a list of bits), from a global byte, or when challenge_mode_active
 * is set. */
void menu_1c3_refresh_rows_obani_us(void) {
    s32 i = 0;
    s32 n;
    while (menu_1c3_rows_obani_us[i].label_id != 0) {
        switch (menu_1c3_rows_obani_us[i].kind) {
        case 0: {
            struct Menu1c3Rows *e = &menu_1c3_rows_obani_us[i];
            u8 v = 0;
            if ((popup_seen_bits_us[menu_1c3_rows_obani_us[i].bit >> 2] & (1 << (menu_1c3_rows_obani_us[i].bit & 31))) || challenge_mode_active()) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 1: {
            s32 k;
            menu_1c3_rows_obani_us[i].flag = 0;
            n = i + 1;
            for (k = 0; (*(u32 **)&menu_1c3_rows_obani_us[i].bit)[k] != 0; k++) {
                u8 v = 0;
                if (menu_1c3_rows_obani_us[i].flag || (popup_seen_bits_us[(*(u32 **)&menu_1c3_rows_obani_us[i].bit)[k] >> 2] & (1 << ((*(u32 **)&menu_1c3_rows_obani_us[i].bit)[k] & 31))) || challenge_mode_active()) v = 1;
                menu_1c3_rows_obani_us[i].flag = v;
            }
            break;
        }
        case 2: {
            struct Menu1c3Rows *e = &menu_1c3_rows_obani_us[i];
            u8 v = 0;
            if ((popup_seen_bits_us[menu_1c3_rows_obani_us[i].bit >> 2] & (1 << (menu_1c3_rows_obani_us[i].bit & 31))) || challenge_mode_active()) v = 1;
            e->flag = v;
            do { n = i + 1; } while (0);
            break;
        }
        case 3:
        case 4:
        default: {
            struct Menu1c3Rows *e = &menu_1c3_rows_obani_us[i];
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
/* localdecomp:end func_L21_00470418 */
