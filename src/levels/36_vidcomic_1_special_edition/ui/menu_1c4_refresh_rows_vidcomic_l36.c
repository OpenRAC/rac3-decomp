#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_36.h"
#include "names/levels/level_36.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L36_00471F18 */
extern struct Menu1c4Rows menu_1c4_rows[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 D_001D9358_sda;
__asm__(".extern D_001D9358_sda, 4");

/* Recomputes the flag byte of every entry in the level table `menu_1c4_rows` by its mode: a bit
   of `popup_seen_bits`, all the bits of a list, or the byte D_00142693, each overridden by D_001D9358;
   other modes are always set. Probably unlock flags. */
void menu_1c4_refresh_rows_vidcomic_l36(void) {
    s32 i = 0;
    s32 next;
    while (menu_1c4_rows[i].label_id != 0) {
        switch (menu_1c4_rows[i].state) {
        case 1: {
            s32 k;
            menu_1c4_rows[i].flag = 1;
            next = i + 1;
            for (k = 0; ((u32 *)menu_1c4_rows[i].list)[k] != 0; k++) {
                u8 enabled = 0;
                if ((menu_1c4_rows[i].flag && (popup_seen_bits[((u32 *)menu_1c4_rows[i].list)[k] >> 2] & (1 << (((u32 *)menu_1c4_rows[i].list)[k] & 31)))) || D_001D9358_sda) enabled = 1;
                menu_1c4_rows[i].flag = enabled;
            }
            break;
        }
        case 0:
        case 2: {
            struct Menu1c4Rows *row = &menu_1c4_rows[i];
            u8 enabled = 0;
            if ((popup_seen_bits[(u32)menu_1c4_rows[i].list >> 2] & (1 << ((u32)menu_1c4_rows[i].list & 31))) || D_001D9358_sda) enabled = 1;
            row->flag = enabled;
            next = i + 1;
            break;
        }
        case 3: {
            struct Menu1c4Rows *row = &menu_1c4_rows[i];
            u8 enabled = 0;
            if (D_00142693[0] || D_001D9358_sda) enabled = 1;
            row->flag = enabled;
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
/* localdecomp:end func_L36_00471F18 */
