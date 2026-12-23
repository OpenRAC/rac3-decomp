#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_36.h"
#include "names/levels/level_36.h"
#include "names/levels/shared.h"

typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_470E10;

/* localdecomp:start func_L36_00470E10 */
extern E_470E10 menu_1c3_rows[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 challenge_mode_active(void);

/* Recomputes the flag byte of every entry in the level table `menu_1c3_rows` by its mode: a bit
   of `popup_seen_bits`, any bit of a list, or the byte D_00142693; challenge mode (`challenge_mode_active`)
   also sets it. Probably unlock flags. */
void menu_1c3_refresh_rows_vidcomic_l36(void) {
    s32 i = 0;
    while (menu_1c3_rows[i].f0 != 0) {
        switch (menu_1c3_rows[i].mode) {
        case 0: {
            E_470E10 *row = &menu_1c3_rows[i];
            u8 enabled = 0;
            if ((popup_seen_bits[menu_1c3_rows[i].c.bit >> 2] & (1 << (menu_1c3_rows[i].c.bit & 31))) || challenge_mode_active()) enabled = 1;
            row->flag = enabled;
            break;
        }
        case 1: {
            s32 k = 0;
            menu_1c3_rows[i].flag = 0;
            for (; menu_1c3_rows[i].c.list[k] != 0; k++) {
                menu_1c3_rows[i].flag = menu_1c3_rows[i].flag || (popup_seen_bits[menu_1c3_rows[i].c.list[k] >> 2] & (1 << (menu_1c3_rows[i].c.list[k] & 31))) || challenge_mode_active();
            }
            break;
        }
        case 2: {
            E_470E10 *row = &menu_1c3_rows[i];
            u8 enabled = 0;
            if ((popup_seen_bits[menu_1c3_rows[i].c.bit >> 2] & (1 << (menu_1c3_rows[i].c.bit & 31))) || challenge_mode_active()) enabled = 1;
            do { do { row->flag = enabled; } while (0); } while (0);
            break;
        }
        case 3:
        case 4:
        default: {
            E_470E10 *row = &menu_1c3_rows[i];
            u8 enabled = 0;
            if (D_00142693[0] || challenge_mode_active()) enabled = 1;
            do { do { row->flag = enabled; } while (0); } while (0);
            break;
        }
        }
        i++;
    }
}
/* localdecomp:end func_L36_00470E10 */
