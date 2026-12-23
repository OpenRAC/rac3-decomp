#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_02.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L32_00474470 */
/* same code as func_L31 (level 31) / `florana_unlock_list_refresh_override` */
typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_474470;
extern E_474470 menu_rows_vidcomic4_forceable[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 D_001D9358_sda;
__asm__(".extern D_001D9358_sda, 4");

/* Sets the available flag of every entry in the table at `menu_rows_vidcomic4_forceable`: by one unlock bit, by
   all bits of a list, by a global flag or always, with D_001D9358_sda forcing it on. */
void menu_rows_refresh_unlocked_vidcomic4_forceable(void) {
    s32 i = 0;
    s32 next;
    while (menu_rows_vidcomic4_forceable[i].f0 != 0) {
        switch (menu_rows_vidcomic4_forceable[i].mode) {
        case 1: {
            s32 k;
            menu_rows_vidcomic4_forceable[i].flag = 1;
            next = i + 1;
            for (k = 0; menu_rows_vidcomic4_forceable[i].c.list[k] != 0; k++) {
                u8 available = 0;
                if ((menu_rows_vidcomic4_forceable[i].flag && (popup_seen_bits[menu_rows_vidcomic4_forceable[i].c.list[k] >> 2] & (1 << (menu_rows_vidcomic4_forceable[i].c.list[k] & 31)))) || D_001D9358_sda) available = 1;
                menu_rows_vidcomic4_forceable[i].flag = available;
            }
            break;
        }
        case 0:
        case 2: {
            E_474470 *entry = &menu_rows_vidcomic4_forceable[i];
            u8 available = 0;
            if ((popup_seen_bits[menu_rows_vidcomic4_forceable[i].c.bit >> 2] & (1 << (menu_rows_vidcomic4_forceable[i].c.bit & 31))) || D_001D9358_sda) available = 1;
            entry->flag = available;
            next = i + 1;
            break;
        }
        case 3: {
            E_474470 *entry = &menu_rows_vidcomic4_forceable[i];
            u8 available = 0;
            if (D_00142693[0] || D_001D9358_sda) available = 1;
            entry->flag = available;
            next = i + 1;
            break;
        }
        case 4:
        default:
            menu_rows_vidcomic4_forceable[i].flag = 1;
            next = i + 1;
            break;
        }
        i = next;
    }
}
/* localdecomp:end func_L32_00474470 */
