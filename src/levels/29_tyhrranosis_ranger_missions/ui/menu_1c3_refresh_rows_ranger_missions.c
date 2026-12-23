#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_29.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L29_004A8248 */
typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_004A8248;
extern E_004A8248 menu_1c3_rows_ranger_missions[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
int challenge_mode_active(void);

/* Recomputes the flag byte of every entry in the table at `menu_1c3_rows_ranger_missions` (probably whether each
   menu entry is unlocked), up to the entry with id 0. By kind it tests one bit of `popup_seen_bits`
   (kinds 0 and 2), any bit of a zero-ended list (kind 1) or the byte D_00142693 (other kinds);
   challenge mode passes all of them. */
void menu_1c3_refresh_rows_ranger_missions(void) {
    s32 index;

    index = 0;
    while (menu_1c3_rows_ranger_missions[index].f0 != 0) {
        switch (menu_1c3_rows_ranger_missions[index].mode) {
        case 0:
            menu_1c3_rows_ranger_missions[index].flag = (popup_seen_bits[menu_1c3_rows_ranger_missions[index].c.bit >> 2] & (1 << (menu_1c3_rows_ranger_missions[index].c.bit & 31))) || challenge_mode_active();
            break;
        case 1: {
            s32 k;
            menu_1c3_rows_ranger_missions[index].flag = 0;
            for (k = 0; menu_1c3_rows_ranger_missions[index].c.list[k] != 0; k++)
                menu_1c3_rows_ranger_missions[index].flag = menu_1c3_rows_ranger_missions[index].flag || (popup_seen_bits[menu_1c3_rows_ranger_missions[index].c.list[k] >> 2] & (1 << (menu_1c3_rows_ranger_missions[index].c.list[k] & 31))) || challenge_mode_active();
            break;
        }
        case 2:
            menu_1c3_rows_ranger_missions[index].flag = (popup_seen_bits[menu_1c3_rows_ranger_missions[index].c.bit >> 2] & (1 << (menu_1c3_rows_ranger_missions[index].c.bit & 31))) || challenge_mode_active();
            break;
        case 3:
            /* Written out apart from the default (cross-jumping merges the two bodies): one more path
               into the shared `i++`, which gives gcse's `i + 1` temporary the weight that keeps it
               in i's register, as in retail. */
            menu_1c3_rows_ranger_missions[index].flag = D_00142693[0] || challenge_mode_active();
            break;
        case 4:
        default:
            menu_1c3_rows_ranger_missions[index].flag = D_00142693[0] || challenge_mode_active();
            break;
        }
        index++;
    }
}
/* localdecomp:end func_L29_004A8248 */
