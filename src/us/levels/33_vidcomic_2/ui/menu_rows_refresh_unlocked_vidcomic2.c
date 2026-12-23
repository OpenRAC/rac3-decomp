#include "common.h"
#include "names/us/levels/level_33.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L33_00468598 */
typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_47C860;
extern E_47C860 menu_1c3_rows_vidcomic_us[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
extern s32 challenge_mode_active();

/* Refreshes a table of flags: for each entry, sets its flag from a bit (or any of a list) in the
 * global flag array, or from challenge_mode_active, depending on the entry mode. */
void menu_1c3_refresh_rows_vidcomic_us(void) {
    s32 i = 0;
    s32 n;
    while (menu_1c3_rows_vidcomic_us[i].f0 != 0) {
        switch (menu_1c3_rows_vidcomic_us[i].mode) {
        case 0: {
            E_47C860 *e = &menu_1c3_rows_vidcomic_us[i];
            u8 v = 0;
            if ((popup_seen_bits_us[menu_1c3_rows_vidcomic_us[i].c.bit >> 2] & (1 << (menu_1c3_rows_vidcomic_us[i].c.bit & 31))) || challenge_mode_active()) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 1: {
            s32 k;
            menu_1c3_rows_vidcomic_us[i].flag = 0;
            n = i + 1;
            for (k = 0; menu_1c3_rows_vidcomic_us[i].c.list[k] != 0; k++) {
                u8 v = 0;
                if (menu_1c3_rows_vidcomic_us[i].flag || (popup_seen_bits_us[menu_1c3_rows_vidcomic_us[i].c.list[k] >> 2] & (1 << (menu_1c3_rows_vidcomic_us[i].c.list[k] & 31))) || challenge_mode_active()) v = 1;
                menu_1c3_rows_vidcomic_us[i].flag = v;
            }
            break;
        }
        case 2: {
            E_47C860 *e = &menu_1c3_rows_vidcomic_us[i];
            u8 v = 0;
            if ((popup_seen_bits_us[menu_1c3_rows_vidcomic_us[i].c.bit >> 2] & (1 << (menu_1c3_rows_vidcomic_us[i].c.bit & 31))) || challenge_mode_active()) v = 1;
            e->flag = v;
            do { n = i + 1; } while (0);
            break;
        }
        case 3:
        case 4:
        default: {
            E_47C860 *e = &menu_1c3_rows_vidcomic_us[i];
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
/* localdecomp:end func_L33_00468598 */
