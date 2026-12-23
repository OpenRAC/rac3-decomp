#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_0049CD08 */
typedef struct { s32 label_id; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 enabled; u8 pad[3]; } E_0049CD08;
extern E_0049CD08 menu_1c3_rows[];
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
        switch (menu_1c3_rows[i].mode) {
        case 0:
            menu_1c3_rows[i].enabled = (popup_seen_bits[menu_1c3_rows[i].c.bit >> 2] & (1 << (menu_1c3_rows[i].c.bit & 31))) || challenge_mode_active();
            break;
        case 1: {
            s32 k;
            menu_1c3_rows[i].enabled = 0;
            for (k = 0; menu_1c3_rows[i].c.list[k] != 0; k++)
                menu_1c3_rows[i].enabled = menu_1c3_rows[i].enabled || (popup_seen_bits[menu_1c3_rows[i].c.list[k] >> 2] & (1 << (menu_1c3_rows[i].c.list[k] & 31))) || challenge_mode_active();
            break;
        }
        case 2:
            menu_1c3_rows[i].enabled = (popup_seen_bits[menu_1c3_rows[i].c.bit >> 2] & (1 << (menu_1c3_rows[i].c.bit & 31))) || challenge_mode_active();
            break;
        case 3:
            /* Written out apart from the default (cross-jumping merges the two bodies): one more path
               into the shared `i++`, which gives gcse's `i + 1` temporary the weight that keeps it
               in i's register, as in retail. */
            menu_1c3_rows[i].enabled = D_00142693[0] || challenge_mode_active();
            break;
        case 4:
        default:
            menu_1c3_rows[i].enabled = D_00142693[0] || challenge_mode_active();
            break;
        }
        i++;
    }
}
/* localdecomp:end func_L01_0049CD08 */
