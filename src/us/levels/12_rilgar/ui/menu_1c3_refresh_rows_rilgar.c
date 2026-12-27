#include "common.h"
#include "names/us/levels/level_12.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"

/*
 * NTSC-U version of `menu_1c3_refresh_rows_rilgar`: the same code, the table at its NTSC-U
 * address.
 */
/* localdecomp:start func_L12_0049A810 */
extern struct Menu1c3Rows menu_1c3_rows_rilgar_us[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
int challenge_mode_active(void);

/* Recomputes the enabled flag of every row of a menu table: set when the row's game bit (or any
   bit in its list) is set, or D_00142693 for the other kinds, and always in challenge mode. */
void menu_1c3_refresh_rows_rilgar_us(void) {
    s32 i;

    i = 0;
    while (menu_1c3_rows_rilgar_us[i].label_id != 0) {
        switch (menu_1c3_rows_rilgar_us[i].kind) {
        case 0:
            menu_1c3_rows_rilgar_us[i].flag = (popup_seen_bits_us[menu_1c3_rows_rilgar_us[i].bit >> 2] & (1 << (menu_1c3_rows_rilgar_us[i].bit & 31))) || challenge_mode_active();
            break;
        case 1: {
            s32 k;
            menu_1c3_rows_rilgar_us[i].flag = 0;
            for (k = 0; (*(u32 **)&menu_1c3_rows_rilgar_us[i].bit)[k] != 0; k++)
                menu_1c3_rows_rilgar_us[i].flag = menu_1c3_rows_rilgar_us[i].flag || (popup_seen_bits_us[(*(u32 **)&menu_1c3_rows_rilgar_us[i].bit)[k] >> 2] & (1 << ((*(u32 **)&menu_1c3_rows_rilgar_us[i].bit)[k] & 31))) || challenge_mode_active();
            break;
        }
        case 2:
            menu_1c3_rows_rilgar_us[i].flag = (popup_seen_bits_us[menu_1c3_rows_rilgar_us[i].bit >> 2] & (1 << (menu_1c3_rows_rilgar_us[i].bit & 31))) || challenge_mode_active();
            break;
        case 3:
            /* Written out apart from the default (cross-jumping merges the two bodies): one more path
               into the shared `i++`, which gives gcse's `i + 1` temporary the weight that keeps it
               in i's register, as in retail. */
            menu_1c3_rows_rilgar_us[i].flag = D_00142693[0] || challenge_mode_active();
            break;
        case 4:
        default:
            menu_1c3_rows_rilgar_us[i].flag = D_00142693[0] || challenge_mode_active();
            break;
        }
        i++;
    }
}
/* localdecomp:end func_L12_0049A810 */
