#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L01_0049CD08 */
extern struct Menu1c3Rows menu_1c3_rows[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
int challenge_mode_active(void);

/* Recomputes the enabled flag of every row of the menu titled with text 0x1C3: set when its game
   bit (or any bit in its list) is set, or D_00142693 for the other modes, and always in
   challenge mode. */
void menu_1c3_refresh_rows(void) {
    s32 i;

    i = 0;
    while (menu_1c3_rows[i].label_id != 0) {
        switch (menu_1c3_rows[i].kind) {
        case 0:
            menu_1c3_rows[i].flag = (popup_seen_bits[menu_1c3_rows[i].bit >> 2] & (1 << (menu_1c3_rows[i].bit & 31))) || challenge_mode_active();
            break;
        case 1: {
            s32 k;
            menu_1c3_rows[i].flag = 0;
            for (k = 0; (*(u32 **)&menu_1c3_rows[i].bit)[k] != 0; k++)
                menu_1c3_rows[i].flag = menu_1c3_rows[i].flag || (popup_seen_bits[(*(u32 **)&menu_1c3_rows[i].bit)[k] >> 2] & (1 << ((*(u32 **)&menu_1c3_rows[i].bit)[k] & 31))) || challenge_mode_active();
            break;
        }
        case 2:
            menu_1c3_rows[i].flag = (popup_seen_bits[menu_1c3_rows[i].bit >> 2] & (1 << (menu_1c3_rows[i].bit & 31))) || challenge_mode_active();
            break;
        case 3:
            /* Written out apart from the default (cross-jumping merges the two bodies): one more path
               into the shared `i++`, which gives gcse's `i + 1` temporary the weight that keeps it
               in i's register, as in retail. */
            menu_1c3_rows[i].flag = D_00142693[0] || challenge_mode_active();
            break;
        case 4:
        default:
            menu_1c3_rows[i].flag = D_00142693[0] || challenge_mode_active();
            break;
        }
        i++;
    }
}
/* localdecomp:end func_L01_0049CD08 */
