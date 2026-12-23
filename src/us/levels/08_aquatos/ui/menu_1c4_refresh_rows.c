#include "common.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L08_0047C550 */
typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_47C550;
extern E_47C550 menu_1c4_rows_aquatos_us[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
extern s32 D_001D9388_sda;
__asm__(".extern D_001D9388_sda, 4");

/* Walks a table of entries and sets each entry's flag byte from a global bit array: one bit, all
 * bits of a list, a fixed flag or a global flag, ORed with a global override. */
void menu_1c4_refresh_rows_aquatos_us(void) {
    s32 i = 0;
    s32 n;
    while (menu_1c4_rows_aquatos_us[i].f0 != 0) {
        switch (menu_1c4_rows_aquatos_us[i].mode) {
        case 1: {
            s32 k;
            menu_1c4_rows_aquatos_us[i].flag = 1;
            n = i + 1;
            for (k = 0; menu_1c4_rows_aquatos_us[i].c.list[k] != 0; k++) {
                u8 v = 0;
                if ((menu_1c4_rows_aquatos_us[i].flag && (popup_seen_bits_us[menu_1c4_rows_aquatos_us[i].c.list[k] >> 2] & (1 << (menu_1c4_rows_aquatos_us[i].c.list[k] & 31)))) || D_001D9388_sda) v = 1;
                menu_1c4_rows_aquatos_us[i].flag = v;
            }
            break;
        }
        case 0:
        case 2: {
            E_47C550 *e = &menu_1c4_rows_aquatos_us[i];
            u8 v = 0;
            if ((popup_seen_bits_us[menu_1c4_rows_aquatos_us[i].c.bit >> 2] & (1 << (menu_1c4_rows_aquatos_us[i].c.bit & 31))) || D_001D9388_sda) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 3: {
            E_47C550 *e = &menu_1c4_rows_aquatos_us[i];
            u8 v = 0;
            if (D_00142693[0] || D_001D9388_sda) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 4:
        default:
            menu_1c4_rows_aquatos_us[i].flag = 1;
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L08_0047C550 */
