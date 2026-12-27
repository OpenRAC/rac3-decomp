#include "common.h"
#include "names/us/levels/level_13.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L13_0047A308 */
extern struct Menu1c4Rows menu_1c4_rows_holostar_us[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
extern s32 D_001D93C8_sda;
__asm__(".extern D_001D93C8_sda, 4");

/* Refreshes a table of flags: for each entry, sets its flag from a bit (or all bits of a list) in
 * the global flag array, forced on by a global override, with modes 3 and 4 using a fixed flag or
 * always 1. */
void menu_1c4_refresh_rows_us(void) {
    s32 i = 0;
    s32 n;
    while (menu_1c4_rows_holostar_us[i].label_id != 0) {
        switch (menu_1c4_rows_holostar_us[i].state) {
        case 1: {
            s32 k;
            menu_1c4_rows_holostar_us[i].flag = 1;
            n = i + 1;
            for (k = 0; ((u32 *)menu_1c4_rows_holostar_us[i].list)[k] != 0; k++) {
                u8 v = 0;
                if ((menu_1c4_rows_holostar_us[i].flag && (popup_seen_bits_us[((u32 *)menu_1c4_rows_holostar_us[i].list)[k] >> 2] & (1 << (((u32 *)menu_1c4_rows_holostar_us[i].list)[k] & 31)))) || D_001D93C8_sda) v = 1;
                menu_1c4_rows_holostar_us[i].flag = v;
            }
            break;
        }
        case 0:
        case 2: {
            struct Menu1c4Rows *e = &menu_1c4_rows_holostar_us[i];
            u8 v = 0;
            if ((popup_seen_bits_us[(u32)menu_1c4_rows_holostar_us[i].list >> 2] & (1 << ((u32)menu_1c4_rows_holostar_us[i].list & 31))) || D_001D93C8_sda) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 3: {
            struct Menu1c4Rows *e = &menu_1c4_rows_holostar_us[i];
            u8 v = 0;
            if (D_00142693[0] || D_001D93C8_sda) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 4:
        default:
            menu_1c4_rows_holostar_us[i].flag = 1;
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L13_0047A308 */
