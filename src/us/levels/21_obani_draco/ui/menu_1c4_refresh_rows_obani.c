#include "common.h"
#include "names/us/levels/level_21.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L21_00471520 */
extern struct Menu1c4Rows menu_1c4_rows_obani_us[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
extern s32 D_001D9388_sda;
__asm__(".extern D_001D9388_sda, 4");

/* Fills the flag byte of each entry of the table at `menu_1c4_rows_obani_us` from the bits it names in the
 * `popup_seen_bits_us` bit array (all listed bits for mode 1), set to 1 when the D_001D9388 override is on. */
void menu_1c4_refresh_rows_obani_us(void) {
    s32 i = 0;
    s32 n;
    while (menu_1c4_rows_obani_us[i].label_id != 0) {
        switch (menu_1c4_rows_obani_us[i].state) {
        case 1: {
            s32 k;
            menu_1c4_rows_obani_us[i].flag = 1;
            n = i + 1;
            for (k = 0; ((u32 *)menu_1c4_rows_obani_us[i].list)[k] != 0; k++) {
                u8 v = 0;
                if ((menu_1c4_rows_obani_us[i].flag && (popup_seen_bits_us[((u32 *)menu_1c4_rows_obani_us[i].list)[k] >> 2] & (1 << (((u32 *)menu_1c4_rows_obani_us[i].list)[k] & 31)))) || D_001D9388_sda) v = 1;
                menu_1c4_rows_obani_us[i].flag = v;
            }
            break;
        }
        case 0:
        case 2: {
            struct Menu1c4Rows *e = &menu_1c4_rows_obani_us[i];
            u8 v = 0;
            if ((popup_seen_bits_us[(u32)menu_1c4_rows_obani_us[i].list >> 2] & (1 << ((u32)menu_1c4_rows_obani_us[i].list & 31))) || D_001D9388_sda) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 3: {
            struct Menu1c4Rows *e = &menu_1c4_rows_obani_us[i];
            u8 v = 0;
            if (D_00142693[0] || D_001D9388_sda) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 4:
        default:
            menu_1c4_rows_obani_us[i].flag = 1;
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L21_00471520 */
