#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_09.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"

typedef struct { s32 key; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_004B7C20;

/* localdecomp:start func_L09_004B7C20 */
extern E_004B7C20 menu_1c4_rows[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 unlock_state_rows_force_all_holostar_clank;
__asm__(".extern D_001D9498, 4");

/* Refreshes a third table of the same kind: one progress bit, all of a list of bits, a global
   byte or always set, with `unlock_state_rows_force_all_holostar_clank` overriding the tests. */
void menu_1c4_refresh_rows_tyhrranosis(void) {
    s32 i = 0;
    s32 n;
    while (menu_1c4_rows[i].key != 0) {
        switch (menu_1c4_rows[i].mode) {
        case 1: {
            s32 k;
            menu_1c4_rows[i].flag = 1;
            n = i + 1;
            for (k = 0; menu_1c4_rows[i].c.list[k] != 0; k++) {
                u8 unlocked = 0;
                if ((menu_1c4_rows[i].flag && (popup_seen_bits[menu_1c4_rows[i].c.list[k] >> 2] & (1 << (menu_1c4_rows[i].c.list[k] & 31)))) || unlock_state_rows_force_all_holostar_clank) unlocked = 1;
                menu_1c4_rows[i].flag = unlocked;
            }
            break;
        }
        case 0:
        case 2: {
            E_004B7C20 *entry = &menu_1c4_rows[i];
            u8 unlocked = 0;
            if ((popup_seen_bits[menu_1c4_rows[i].c.bit >> 2] & (1 << (menu_1c4_rows[i].c.bit & 31))) || unlock_state_rows_force_all_holostar_clank) unlocked = 1;
            entry->flag = unlocked;
            n = i + 1;
            break;
        }
        case 3: {
            E_004B7C20 *entry = &menu_1c4_rows[i];
            u8 unlocked = 0;
            if (D_00142693[0] || unlock_state_rows_force_all_holostar_clank) unlocked = 1;
            entry->flag = unlocked;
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
/* localdecomp:end func_L09_004B7C20 */
