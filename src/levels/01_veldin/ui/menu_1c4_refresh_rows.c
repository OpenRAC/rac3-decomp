#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/01_veldin/ui/menu_1c4_refresh_rows.h"

/* localdecomp:start func_L01_0049DE10 */
typedef struct { s32 label_id; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 unlocked; u8 pad[3]; } E_9DE10;
extern E_9DE10 menu_1c4_rows[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 menu_rows_force_unlocked;
__asm__(".extern D_001D94D8_sda, 4");

/* Recomputes the unlocked flag of every row of the menu titled with text 0x1C4 from game bits
   (all of them for a list) or D_00142693; a non-zero `menu_rows_force_unlocked` unlocks bit rows too. */
void menu_1c4_refresh_rows(void) {
    s32 i = 0;
    s32 next;
    while (menu_1c4_rows[i].label_id != 0) {
        switch (menu_1c4_rows[i].mode) {
        case 1: {
            s32 k;
            menu_1c4_rows[i].unlocked = 1;
            next = i + 1;
            for (k = 0; menu_1c4_rows[i].c.list[k] != 0; k++) {
                u8 unlocked = 0;
                if ((menu_1c4_rows[i].unlocked && (popup_seen_bits[menu_1c4_rows[i].c.list[k] >> 2] & (1 << (menu_1c4_rows[i].c.list[k] & 31)))) || menu_rows_force_unlocked) unlocked = 1;
                menu_1c4_rows[i].unlocked = unlocked;
            }
            break;
        }
        case 0:
        case 2: {
            E_9DE10 *entry = &menu_1c4_rows[i];
            u8 unlocked = 0;
            if ((popup_seen_bits[menu_1c4_rows[i].c.bit >> 2] & (1 << (menu_1c4_rows[i].c.bit & 31))) || menu_rows_force_unlocked) unlocked = 1;
            entry->unlocked = unlocked;
            next = i + 1;
            break;
        }
        case 3: {
            E_9DE10 *entry = &menu_1c4_rows[i];
            u8 unlocked = 0;
            if (D_00142693[0] || menu_rows_force_unlocked) unlocked = 1;
            entry->unlocked = unlocked;
            next = i + 1;
            break;
        }
        case 4:
        default:
            menu_1c4_rows[i].unlocked = 1;
            next = i + 1;
            break;
        }
        i = next;
    }
}
/* localdecomp:end func_L01_0049DE10 */
