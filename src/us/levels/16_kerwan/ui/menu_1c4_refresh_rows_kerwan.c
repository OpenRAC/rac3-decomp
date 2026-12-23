#include "common.h"
#include "names/us/levels/level_16.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L16_004AB458 */
typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_471F18;
extern E_471F18 menu_1c4_rows_kerwan_us[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
extern s32 D_001D9388_sda;
__asm__(".extern D_001D9388_sda, 4");

/* Walks a table of entries until a null one and sets each entry's flag from a bit (or all bits of a
 * list) in the global flag array, or from a global override; mode 4 entries are always set. */
void menu_1c4_refresh_rows_kerwan_us(void) {
    s32 i = 0;
    s32 n;
    while (menu_1c4_rows_kerwan_us[i].f0 != 0) {
        switch (menu_1c4_rows_kerwan_us[i].mode) {
        case 1: {
            s32 k;
            menu_1c4_rows_kerwan_us[i].flag = 1;
            n = i + 1;
            for (k = 0; menu_1c4_rows_kerwan_us[i].c.list[k] != 0; k++) {
                u8 v = 0;
                if ((menu_1c4_rows_kerwan_us[i].flag && (popup_seen_bits_us[menu_1c4_rows_kerwan_us[i].c.list[k] >> 2] & (1 << (menu_1c4_rows_kerwan_us[i].c.list[k] & 31)))) || D_001D9388_sda) v = 1;
                menu_1c4_rows_kerwan_us[i].flag = v;
            }
            break;
        }
        case 0:
        case 2: {
            E_471F18 *e = &menu_1c4_rows_kerwan_us[i];
            u8 v = 0;
            if ((popup_seen_bits_us[menu_1c4_rows_kerwan_us[i].c.bit >> 2] & (1 << (menu_1c4_rows_kerwan_us[i].c.bit & 31))) || D_001D9388_sda) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 3: {
            E_471F18 *e = &menu_1c4_rows_kerwan_us[i];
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
