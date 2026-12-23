#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_21.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"
#include "names/variants/levels/21_obani_draco/ui/menu_1c4_refresh_rows_obani.h"

typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_00474D00;

/* localdecomp:start func_L21_00474D00 */
/* rac3 src/levels/01_veldin/L01_0049DE10.c: `menu_1c4_refresh_rows_obani`, matched on master */

extern E_00474D00 menu_1c4_rows[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 menu_rows_force_unlocked;
__asm__(".extern D_001D94D8_sda, 4");

/* Sets the flag of every entry of the table `menu_1c4_rows` from its bit or list of bits in
   `popup_seen_bits`, from D_00142693, or from a global override (probably which list items are
   unlocked). */
void menu_1c4_refresh_rows_obani(void) {
    s32 i = 0;
    s32 next;
    while (menu_1c4_rows[i].f0 != 0) {
        switch (menu_1c4_rows[i].mode) {
        case 1: {
            s32 k;
            menu_1c4_rows[i].flag = 1;
            next = i + 1;
            for (k = 0; menu_1c4_rows[i].c.list[k] != 0; k++) {
                u8 unlocked = 0;
                if ((menu_1c4_rows[i].flag && (popup_seen_bits[menu_1c4_rows[i].c.list[k] >> 2] & (1 << (menu_1c4_rows[i].c.list[k] & 31)))) || menu_rows_force_unlocked) unlocked = 1;
                menu_1c4_rows[i].flag = unlocked;
            }
            break;
        }
        case 0:
        case 2: {
            E_00474D00 *entry = &menu_1c4_rows[i];
            u8 unlocked = 0;
            if ((popup_seen_bits[menu_1c4_rows[i].c.bit >> 2] & (1 << (menu_1c4_rows[i].c.bit & 31))) || menu_rows_force_unlocked) unlocked = 1;
            entry->flag = unlocked;
            next = i + 1;
            break;
        }
        case 3: {
            E_00474D00 *entry = &menu_1c4_rows[i];
            u8 unlocked = 0;
            if (D_00142693[0] || menu_rows_force_unlocked) unlocked = 1;
            entry->flag = unlocked;
            next = i + 1;
            break;
        }
        case 4:
        default:
            menu_1c4_rows[i].flag = 1;
            next = i + 1;
            break;
        }
        i = next;
    }
}
/* localdecomp:end func_L21_00474D00 */
