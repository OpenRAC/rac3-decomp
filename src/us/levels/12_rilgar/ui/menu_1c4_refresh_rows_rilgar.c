#include "common.h"
#include "names/us/levels/level_12.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L12_0049F2F8 (src/levels/12_rilgar/L12_0049F2F8.c) */
/* localdecomp:start func_L12_0049B918 */
typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_49F2F8;
extern E_49F2F8 menu_1c4_rows_rilgar_us[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
extern s32 menu_1c4_rows_force_unlocked_rilgar_us;
__asm__(".extern D_L12_001D9408, 4");

/* Walks a table of entries and sets each entry's flag from its mode: a single flag bit, a list of
 * bits that must all be set, a global condition, or always 1 (a debug override sets all). */
void menu_1c4_refresh_rows_rilgar_us(void) {
    s32 i = 0;
    s32 n;
    while (menu_1c4_rows_rilgar_us[i].f0 != 0) {
        switch (menu_1c4_rows_rilgar_us[i].mode) {
        case 1: {
            s32 k;
            menu_1c4_rows_rilgar_us[i].flag = 1;
            n = i + 1;
            for (k = 0; menu_1c4_rows_rilgar_us[i].c.list[k] != 0; k++) {
                u8 v = 0;
                if ((menu_1c4_rows_rilgar_us[i].flag && (popup_seen_bits_us[menu_1c4_rows_rilgar_us[i].c.list[k] >> 2] & (1 << (menu_1c4_rows_rilgar_us[i].c.list[k] & 31)))) || menu_1c4_rows_force_unlocked_rilgar_us) v = 1;
                menu_1c4_rows_rilgar_us[i].flag = v;
            }
            break;
        }
        case 0:
        case 2: {
            E_49F2F8 *e = &menu_1c4_rows_rilgar_us[i];
            u8 v = 0;
            if ((popup_seen_bits_us[menu_1c4_rows_rilgar_us[i].c.bit >> 2] & (1 << (menu_1c4_rows_rilgar_us[i].c.bit & 31))) || menu_1c4_rows_force_unlocked_rilgar_us) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 3: {
            E_49F2F8 *e = &menu_1c4_rows_rilgar_us[i];
            u8 v = 0;
            if (D_00142693[0] || menu_1c4_rows_force_unlocked_rilgar_us) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 4:
        default:
            menu_1c4_rows_rilgar_us[i].flag = 1;
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L12_0049B918 */
