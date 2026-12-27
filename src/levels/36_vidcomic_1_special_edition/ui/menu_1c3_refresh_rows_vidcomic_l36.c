#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_36.h"
#include "names/levels/level_36.h"
#include "names/levels/shared.h"
#include "structs/globals_ui.h"


/* localdecomp:start func_L36_00470E10 */
extern struct Menu1c3Rows menu_1c3_rows[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 challenge_mode_active(void);

/* Recomputes the flag byte of every entry in the level table `menu_1c3_rows` by its mode: a bit
   of `popup_seen_bits`, any bit of a list, or the byte D_00142693; challenge mode (`challenge_mode_active`)
   also sets it. Probably unlock flags. */
void menu_1c3_refresh_rows_vidcomic_l36(void) {
    s32 i = 0;
    while (menu_1c3_rows[i].label_id != 0) {
        switch (menu_1c3_rows[i].kind) {
        case 0: {
            struct Menu1c3Rows *row = &menu_1c3_rows[i];
            u8 enabled = 0;
            if ((popup_seen_bits[menu_1c3_rows[i].bit >> 2] & (1 << (menu_1c3_rows[i].bit & 31))) || challenge_mode_active()) enabled = 1;
            row->flag = enabled;
            break;
        }
        case 1: {
            s32 k = 0;
            menu_1c3_rows[i].flag = 0;
            for (; (*(u32 **)&menu_1c3_rows[i].bit)[k] != 0; k++) {
                menu_1c3_rows[i].flag = menu_1c3_rows[i].flag || (popup_seen_bits[(*(u32 **)&menu_1c3_rows[i].bit)[k] >> 2] & (1 << ((*(u32 **)&menu_1c3_rows[i].bit)[k] & 31))) || challenge_mode_active();
            }
            break;
        }
        case 2: {
            struct Menu1c3Rows *row = &menu_1c3_rows[i];
            u8 enabled = 0;
            if ((popup_seen_bits[menu_1c3_rows[i].bit >> 2] & (1 << (menu_1c3_rows[i].bit & 31))) || challenge_mode_active()) enabled = 1;
            do { do { row->flag = enabled; } while (0); } while (0);
            break;
        }
        case 3:
        case 4:
        default: {
            struct Menu1c3Rows *row = &menu_1c3_rows[i];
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
