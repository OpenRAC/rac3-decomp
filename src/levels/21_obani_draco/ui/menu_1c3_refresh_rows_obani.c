#include "common.h"
#include "names/levels/data_21.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"
#include "names/variants/levels/21_obani_draco/ui/menu_1c3_refresh_rows_obani.h"

typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_47C860;

/* localdecomp:start func_L21_00473BF8 */
/* PAL port of the NTSC-U match src/us/levels/func_L21_00470418.c */

extern E_47C860 menu_1c3_rows[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 challenge_mode_active();

/* Sets the flag of every entry of the table `menu_1c3_rows` from its bit or list of bits in
   `popup_seen_bits`, from D_00142693, or from challenge mode (probably which list items are unlocked). */
void menu_1c3_refresh_rows_obani(void) {
    s32 i = 0;
    s32 next;
    while (menu_1c3_rows[i].f0 != 0) {
        switch (menu_1c3_rows[i].mode) {
        case 0: {
            E_47C860 *entry = &menu_1c3_rows[i];
            u8 unlocked = 0;
            if ((popup_seen_bits[menu_1c3_rows[i].c.bit >> 2] & (1 << (menu_1c3_rows[i].c.bit & 31))) || challenge_mode_active()) unlocked = 1;
            entry->flag = unlocked;
            next = i + 1;
            break;
        }
        case 1: {
            s32 k;
            menu_1c3_rows[i].flag = 0;
            next = i + 1;
            for (k = 0; menu_1c3_rows[i].c.list[k] != 0; k++) {
                u8 unlocked = 0;
                if (menu_1c3_rows[i].flag || (popup_seen_bits[menu_1c3_rows[i].c.list[k] >> 2] & (1 << (menu_1c3_rows[i].c.list[k] & 31))) || challenge_mode_active()) unlocked = 1;
                menu_1c3_rows[i].flag = unlocked;
            }
            break;
        }
        case 2: {
            E_47C860 *entry = &menu_1c3_rows[i];
            u8 unlocked = 0;
            if ((popup_seen_bits[menu_1c3_rows[i].c.bit >> 2] & (1 << (menu_1c3_rows[i].c.bit & 31))) || challenge_mode_active()) unlocked = 1;
            entry->flag = unlocked;
            do { next = i + 1; } while (0);
            break;
        }
        case 3:
        case 4:
        default: {
            E_47C860 *entry = &menu_1c3_rows[i];
            u8 unlocked = 0;
            if (D_00142693[0] || challenge_mode_active()) unlocked = 1;
            entry->flag = unlocked;
            do { next = i + 1; } while (0);
            break;
        }
        }
        i = next;
    }
}
/* localdecomp:end func_L21_00473BF8 */
