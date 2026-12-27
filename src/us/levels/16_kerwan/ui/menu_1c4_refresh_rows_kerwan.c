#include "common.h"
#include "names/us/levels/level_16.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L16_004AB458 */
extern struct Menu1c4Rows menu_1c4_rows_kerwan_us[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
extern s32 D_001D9388_sda;
__asm__(".extern D_001D9388_sda, 4");

/* Walks a table of entries until a null one and sets each entry's flag from a bit (or all bits of a
 * list) in the global flag array, or from a global override; mode 4 entries are always set. */
void menu_1c4_refresh_rows_kerwan_us(void) {
    s32 i = 0;
    s32 n;
    while (menu_1c4_rows_kerwan_us[i].label_id != 0) {
        switch (menu_1c4_rows_kerwan_us[i].state) {
        case 1: {
            s32 k;
            menu_1c4_rows_kerwan_us[i].flag = 1;
            n = i + 1;
            for (k = 0; ((u32 *)menu_1c4_rows_kerwan_us[i].list)[k] != 0; k++) {
                u8 v = 0;
                if ((menu_1c4_rows_kerwan_us[i].flag && (popup_seen_bits_us[((u32 *)menu_1c4_rows_kerwan_us[i].list)[k] >> 2] & (1 << (((u32 *)menu_1c4_rows_kerwan_us[i].list)[k] & 31)))) || D_001D9388_sda) v = 1;
                menu_1c4_rows_kerwan_us[i].flag = v;
            }
            break;
        }
        case 0:
        case 2: {
            struct Menu1c4Rows *e = &menu_1c4_rows_kerwan_us[i];
            u8 v = 0;
            if ((popup_seen_bits_us[(u32)menu_1c4_rows_kerwan_us[i].list >> 2] & (1 << ((u32)menu_1c4_rows_kerwan_us[i].list & 31))) || D_001D9388_sda) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 3: {
            struct Menu1c4Rows *e = &menu_1c4_rows_kerwan_us[i];
            u8 v = 0;
            if (D_00142693[0] || D_001D9388_sda) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 4:
        default:
            menu_1c4_rows_kerwan_us[i].flag = 1;
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L16_004AB458 */
