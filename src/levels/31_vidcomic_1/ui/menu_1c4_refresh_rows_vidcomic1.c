#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_31.h"
#include "names/levels/level_31.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L31_0046B158 */
extern struct Menu1c4Rows menu_1c4_rows[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 D_001D9358_sda;
__asm__(".extern D_001D9358_sda, 4");

/* Refreshes the unlocked flag of each entry of a table ended by a zero first word. By mode: one
   progress bit (0 and 2), every bit of a list (1), the byte D_00142693 (3), or always set;
   D_001D9358 nonzero sets it regardless. */
void menu_1c4_refresh_rows_vidcomic1(void) {
    s32 i = 0;
    s32 next;
    while (menu_1c4_rows[i].label_id != 0) {
        switch (menu_1c4_rows[i].state) {
        case 1: {
            s32 j;
            menu_1c4_rows[i].flag = 1;
            next = i + 1;
            for (j = 0; ((u32 *)menu_1c4_rows[i].list)[j] != 0; j++) {
                u8 unlocked = 0;
                if ((menu_1c4_rows[i].flag && (popup_seen_bits[((u32 *)menu_1c4_rows[i].list)[j] >> 2] & (1 << (((u32 *)menu_1c4_rows[i].list)[j] & 31)))) || D_001D9358_sda) unlocked = 1;
                menu_1c4_rows[i].flag = unlocked;
            }
            break;
        }
        case 0:
        case 2: {
            struct Menu1c4Rows *entry = &menu_1c4_rows[i];
            u8 unlocked = 0;
            if ((popup_seen_bits[(u32)menu_1c4_rows[i].list >> 2] & (1 << ((u32)menu_1c4_rows[i].list & 31))) || D_001D9358_sda) unlocked = 1;
            entry->flag = unlocked;
            next = i + 1;
            break;
        }
        case 3: {
            struct Menu1c4Rows *entry = &menu_1c4_rows[i];
            u8 unlocked = 0;
            if (D_00142693[0] || D_001D9358_sda) unlocked = 1;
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
/* localdecomp:end func_L31_0046B158 */
