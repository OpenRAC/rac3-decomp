#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_26.h"
#include "names/levels/level_26.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L26_004A5BC0 */
typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_004A5BC0;
extern E_004A5BC0 menu_1c3_rows[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
int challenge_mode_active(void);

/* Recomputes the unlocked flag of every row of a menu table from its mode: a game bit, any of a
   list of game bits, or the byte at D_00142693; challenge mode always passes. */
void menu_1c3_refresh_rows_l26(void) {
    s32 i;

    i = 0;
    while (menu_1c3_rows[i].f0 != 0) {
        switch (menu_1c3_rows[i].mode) {
        case 0:
            menu_1c3_rows[i].flag = (popup_seen_bits[menu_1c3_rows[i].c.bit >> 2] & (1 << (menu_1c3_rows[i].c.bit & 31))) || challenge_mode_active();
            break;
        case 1: {
            s32 k;
            menu_1c3_rows[i].flag = 0;
            for (k = 0; menu_1c3_rows[i].c.list[k] != 0; k++)
                menu_1c3_rows[i].flag = menu_1c3_rows[i].flag || (popup_seen_bits[menu_1c3_rows[i].c.list[k] >> 2] & (1 << (menu_1c3_rows[i].c.list[k] & 31))) || challenge_mode_active();
            break;
        }
        case 2:
            menu_1c3_rows[i].flag = (popup_seen_bits[menu_1c3_rows[i].c.bit >> 2] & (1 << (menu_1c3_rows[i].c.bit & 31))) || challenge_mode_active();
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
/* localdecomp:end func_L26_004A5BC0 */
