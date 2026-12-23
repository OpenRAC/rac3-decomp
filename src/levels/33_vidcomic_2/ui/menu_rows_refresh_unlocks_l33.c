#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_33.h"
#include "names/levels/level_02.h"
#include "names/levels/level_33.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L33_0046CAB8 */
/* same code as func_L31 (level 31) / `florana_unlock_list_refresh_override` */
typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_46CAB8;
extern E_46CAB8 menu_unlock_rows[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 D_001D9358_sda;
__asm__(".extern D_001D9358_sda, 4");

/* Refreshes the unlocked flag of each entry in a table ended by a zero first word. By mode: one
   progress bit, all bits of a list, the byte D_00142693, or always set; D_001D9358 nonzero sets
   it regardless. */
void menu_rows_refresh_unlocks_l33(void) {
    s32 i = 0;
    s32 next;
    while (menu_unlock_rows[i].f0 != 0) {
        switch (menu_unlock_rows[i].mode) {
        case 1: {
            s32 j;
            menu_unlock_rows[i].flag = 1;
            next = i + 1;
            for (j = 0; menu_unlock_rows[i].c.list[j] != 0; j++) {
                u8 unlocked = 0;
                if ((menu_unlock_rows[i].flag && (popup_seen_bits[menu_unlock_rows[i].c.list[j] >> 2] & (1 << (menu_unlock_rows[i].c.list[j] & 31)))) || D_001D9358_sda) unlocked = 1;
                menu_unlock_rows[i].flag = unlocked;
            }
            break;
        }
        case 0:
        case 2: {
            E_46CAB8 *entry = &menu_unlock_rows[i];
            u8 unlocked = 0;
            if ((popup_seen_bits[menu_unlock_rows[i].c.bit >> 2] & (1 << (menu_unlock_rows[i].c.bit & 31))) || D_001D9358_sda) unlocked = 1;
            entry->flag = unlocked;
            next = i + 1;
            break;
        }
        case 3: {
            E_46CAB8 *entry = &menu_unlock_rows[i];
            u8 unlocked = 0;
            if (D_00142693[0] || D_001D9358_sda) unlocked = 1;
            entry->flag = unlocked;
            next = i + 1;
            break;
        }
        case 4:
        default:
            menu_unlock_rows[i].flag = 1;
            next = i + 1;
            break;
        }
        i = next;
    }
}
/* localdecomp:end func_L33_0046CAB8 */
