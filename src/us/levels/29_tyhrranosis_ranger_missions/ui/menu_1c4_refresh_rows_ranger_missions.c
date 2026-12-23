#include "common.h"
#include "names/us/levels/level_29.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L29_004A9350 (src/levels/29_tyhrranosis_ranger_missions/L29_004A9350.c) */
/* localdecomp:start func_L29_004A57F0 */
typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_4A9350;
extern E_4A9350 menu_1c4_rows_ranger_missions_us[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
extern s32 D_001D93C8_sda;
__asm__(".extern D_001D93C8_sda, 4");

/* Fills the flag byte of each entry of a table: from a bit in a global bit array, from all bits of
 * a list, from a global byte, or fixed to 1 by mode; a global override flag forces the bit-based
 * ones on. */
void menu_1c4_refresh_rows_ranger_missions_us(void) {
    s32 i = 0;
    s32 n;
    while (menu_1c4_rows_ranger_missions_us[i].f0 != 0) {
        switch (menu_1c4_rows_ranger_missions_us[i].mode) {
        case 1: {
            s32 k;
            menu_1c4_rows_ranger_missions_us[i].flag = 1;
            n = i + 1;
            for (k = 0; menu_1c4_rows_ranger_missions_us[i].c.list[k] != 0; k++) {
                u8 v = 0;
                if ((menu_1c4_rows_ranger_missions_us[i].flag && (popup_seen_bits_us[menu_1c4_rows_ranger_missions_us[i].c.list[k] >> 2] & (1 << (menu_1c4_rows_ranger_missions_us[i].c.list[k] & 31)))) || D_001D93C8_sda) v = 1;
                menu_1c4_rows_ranger_missions_us[i].flag = v;
            }
            break;
        }
        case 0:
        case 2: {
            E_4A9350 *e = &menu_1c4_rows_ranger_missions_us[i];
            u8 v = 0;
            if ((popup_seen_bits_us[menu_1c4_rows_ranger_missions_us[i].c.bit >> 2] & (1 << (menu_1c4_rows_ranger_missions_us[i].c.bit & 31))) || D_001D93C8_sda) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 3: {
            E_4A9350 *e = &menu_1c4_rows_ranger_missions_us[i];
            u8 v = 0;
            if (D_00142693[0] || D_001D93C8_sda) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 4:
        default:
            menu_1c4_rows_ranger_missions_us[i].flag = 1;
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L29_004A57F0 */
