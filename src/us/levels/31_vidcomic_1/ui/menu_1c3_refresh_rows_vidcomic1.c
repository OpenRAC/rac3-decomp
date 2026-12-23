#include "common.h"
#include "names/us/levels/level_31.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L31_00466BF8 */
typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_47C860;
extern E_47C860 menu_1c3_rows_vidcomic1_us[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
extern s32 challenge_mode_active();

/* Walks a table of entries and sets each entry's flag byte from a global bit array: one bit, any
 * bit of a list, or a fixed global, ORed with challenge_mode_active. */
void menu_1c3_refresh_rows_vidcomic1_us(void) {
    s32 i = 0;
    s32 n;
    while (menu_1c3_rows_vidcomic1_us[i].f0 != 0) {
        switch (menu_1c3_rows_vidcomic1_us[i].mode) {
        case 0: {
            E_47C860 *e = &menu_1c3_rows_vidcomic1_us[i];
            u8 v = 0;
            if ((popup_seen_bits_us[menu_1c3_rows_vidcomic1_us[i].c.bit >> 2] & (1 << (menu_1c3_rows_vidcomic1_us[i].c.bit & 31))) || challenge_mode_active()) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 1: {
            s32 k;
            menu_1c3_rows_vidcomic1_us[i].flag = 0;
            n = i + 1;
            for (k = 0; menu_1c3_rows_vidcomic1_us[i].c.list[k] != 0; k++) {
                u8 v = 0;
                if (menu_1c3_rows_vidcomic1_us[i].flag || (popup_seen_bits_us[menu_1c3_rows_vidcomic1_us[i].c.list[k] >> 2] & (1 << (menu_1c3_rows_vidcomic1_us[i].c.list[k] & 31))) || challenge_mode_active()) v = 1;
                menu_1c3_rows_vidcomic1_us[i].flag = v;
            }
            break;
        }
        case 2: {
            E_47C860 *e = &menu_1c3_rows_vidcomic1_us[i];
            u8 v = 0;
            if ((popup_seen_bits_us[menu_1c3_rows_vidcomic1_us[i].c.bit >> 2] & (1 << (menu_1c3_rows_vidcomic1_us[i].c.bit & 31))) || challenge_mode_active()) v = 1;
            e->flag = v;
            do { n = i + 1; } while (0);
            break;
        }
        case 3:
        case 4:
        default: {
            E_47C860 *e = &menu_1c3_rows_vidcomic1_us[i];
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
/* localdecomp:end func_L31_00466BF8 */
