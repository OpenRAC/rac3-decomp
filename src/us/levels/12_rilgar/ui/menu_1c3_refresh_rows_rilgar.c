#include "common.h"
#include "names/us/levels/level_12.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L12_0049E1F0 (src/levels/12_rilgar/L12_0049E1F0.c): the same code, the table at its NTSC-U address */
/* localdecomp:start func_L12_0049A810 */
typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_0049A810;
extern E_0049A810 menu_1c3_rows_rilgar_us[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
int challenge_mode_active(void);

void menu_1c3_refresh_rows_rilgar_us(void) {
    s32 i;

    i = 0;
    while (menu_1c3_rows_rilgar_us[i].f0 != 0) {
        switch (menu_1c3_rows_rilgar_us[i].mode) {
        case 0:
            menu_1c3_rows_rilgar_us[i].flag = (popup_seen_bits_us[menu_1c3_rows_rilgar_us[i].c.bit >> 2] & (1 << (menu_1c3_rows_rilgar_us[i].c.bit & 31))) || challenge_mode_active();
            break;
        case 1: {
            s32 k;
            menu_1c3_rows_rilgar_us[i].flag = 0;
            for (k = 0; menu_1c3_rows_rilgar_us[i].c.list[k] != 0; k++)
                menu_1c3_rows_rilgar_us[i].flag = menu_1c3_rows_rilgar_us[i].flag || (popup_seen_bits_us[menu_1c3_rows_rilgar_us[i].c.list[k] >> 2] & (1 << (menu_1c3_rows_rilgar_us[i].c.list[k] & 31))) || challenge_mode_active();
            break;
        }
        case 2:
            menu_1c3_rows_rilgar_us[i].flag = (popup_seen_bits_us[menu_1c3_rows_rilgar_us[i].c.bit >> 2] & (1 << (menu_1c3_rows_rilgar_us[i].c.bit & 31))) || challenge_mode_active();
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
