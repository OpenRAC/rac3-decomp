#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_08.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"

typedef struct { s32 id; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_00480278;

/* localdecomp:start func_L08_00480278 */
extern E_00480278 menu_1c4_rows[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 D_001D9358;
__asm__(".extern D_001D9358, 4");

/* Refreshes the flag of every entry of the table `menu_1c4_rows` from its mode: a progress bit, a
   list of bits or the byte D_00142693. D_001D9358 forces the tested flags on. */
void menu_1c4_refresh_rows_aquatos(void) {
    s32 i = 0;
    s32 n;
    while (menu_1c4_rows[i].id != 0) {
        switch (menu_1c4_rows[i].mode) {
        case 1: {
            s32 k;
            menu_1c4_rows[i].flag = 1;
            n = i + 1;
            for (k = 0; menu_1c4_rows[i].c.list[k] != 0; k++) {
                u8 v = 0;
                if ((menu_1c4_rows[i].flag && (popup_seen_bits[menu_1c4_rows[i].c.list[k] >> 2] & (1 << (menu_1c4_rows[i].c.list[k] & 31)))) || D_001D9358) v = 1;
                menu_1c4_rows[i].flag = v;
            }
            break;
        }
        case 0:
        case 2: {
            E_00480278 *entry = &menu_1c4_rows[i];
            u8 v = 0;
            if ((popup_seen_bits[menu_1c4_rows[i].c.bit >> 2] & (1 << (menu_1c4_rows[i].c.bit & 31))) || D_001D9358) v = 1;
            entry->flag = v;
            n = i + 1;
            break;
        }
        case 3: {
            E_00480278 *entry = &menu_1c4_rows[i];
            u8 v = 0;
            if (D_00142693[0] || D_001D9358) v = 1;
            entry->flag = v;
            n = i + 1;
            break;
        }
        case 4:
        default:
            menu_1c4_rows[i].flag = 1;
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L08_00480278 */
