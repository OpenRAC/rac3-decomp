#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_12.h"
#include "names/levels/level_12.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L12_0049F2F8 */
typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_49F2F8;
extern E_49F2F8 menu_1c4_rows[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 D_L12_001D93D8;
__asm__(".extern D_L12_001D93D8, 4");

/* Recomputes the unlocked flag of every row of a menu table from a game bit, a list of game bits
   that must all be set, or D_00142693; other kinds are always unlocked. A non-zero
   D_L12_001D93D8 unlocks the bit and byte rows too. */
void menu_1c4_refresh_rows_rilgar(void) {
    s32 i = 0;
    s32 next;
    while (menu_1c4_rows[i].f0 != 0) {
        switch (menu_1c4_rows[i].mode) {
        case 1: {
            s32 k;
            menu_1c4_rows[i].flag = 1;
            next = i + 1;
            for (k = 0; menu_1c4_rows[i].c.list[k] != 0; k++) {
                u8 unlocked = 0;
                if ((menu_1c4_rows[i].flag && (popup_seen_bits[menu_1c4_rows[i].c.list[k] >> 2] & (1 << (menu_1c4_rows[i].c.list[k] & 31)))) || D_L12_001D93D8) unlocked = 1;
                menu_1c4_rows[i].flag = unlocked;
            }
            break;
        }
        case 0:
        case 2: {
            E_49F2F8 *entry = &menu_1c4_rows[i];
            u8 unlocked = 0;
            if ((popup_seen_bits[menu_1c4_rows[i].c.bit >> 2] & (1 << (menu_1c4_rows[i].c.bit & 31))) || D_L12_001D93D8) unlocked = 1;
            entry->flag = unlocked;
            next = i + 1;
            break;
        }
        case 3: {
            E_49F2F8 *entry = &menu_1c4_rows[i];
            u8 unlocked = 0;
            if (D_00142693[0] || D_L12_001D93D8) unlocked = 1;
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
/* localdecomp:end func_L12_0049F2F8 */
