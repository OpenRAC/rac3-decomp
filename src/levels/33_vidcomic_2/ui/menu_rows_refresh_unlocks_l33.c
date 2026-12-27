#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_33.h"
#include "names/levels/level_02.h"
#include "names/levels/level_33.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L33_0046CAB8 */
/* same code as func_L31 (level 31) / `florana_unlock_list_refresh_override` */
extern struct MenuUnlockRows menu_unlock_rows[];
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
    while (menu_unlock_rows[i].key != 0) {
        switch (menu_unlock_rows[i].kind) {
        case 1: {
            s32 j;
            menu_unlock_rows[i].flag = 1;
            next = i + 1;
            for (j = 0; ((u32 *)menu_unlock_rows[i].bits)[j] != 0; j++) {
                u8 unlocked = 0;
                if ((menu_unlock_rows[i].flag && (popup_seen_bits[((u32 *)menu_unlock_rows[i].bits)[j] >> 2] & (1 << (((u32 *)menu_unlock_rows[i].bits)[j] & 31)))) || D_001D9358_sda) unlocked = 1;
                menu_unlock_rows[i].flag = unlocked;
            }
            break;
        }
        case 0:
        case 2: {
            struct MenuUnlockRows *entry = &menu_unlock_rows[i];
            u8 unlocked = 0;
            if ((popup_seen_bits[(u32)menu_unlock_rows[i].bits >> 2] & (1 << ((u32)menu_unlock_rows[i].bits & 31))) || D_001D9358_sda) unlocked = 1;
            entry->flag = unlocked;
            next = i + 1;
            break;
        }
        case 3: {
            struct MenuUnlockRows *entry = &menu_unlock_rows[i];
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
