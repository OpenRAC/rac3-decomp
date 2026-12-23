#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_31.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L31_0046B158 */
typedef struct { s32 key; s32 p4; s32 p8; union { u32 bit; u32 *list; } bits; s32 mode; u8 unlocked; u8 pad[3]; } E_46B158;
extern E_46B158 menu_1c4_rows[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 D_001D9358_sda;
__asm__(".extern D_001D9358_sda, 4");

/* Refreshes the unlocked flag of each entry of a table ended by a zero first word. By mode: one
   progress bit (0 and 2), every bit of a list (1), the byte D_00142693 (3), or always set;
   D_001D9358 nonzero sets it regardless. */
void menu_1c4_refresh_rows_vidcomic1(void) {
    s32 i = 0;
    s32 next;
    while (menu_1c4_rows[i].key != 0) {
        switch (menu_1c4_rows[i].mode) {
        case 1: {
            s32 j;
            menu_1c4_rows[i].unlocked = 1;
            next = i + 1;
            for (j = 0; menu_1c4_rows[i].bits.list[j] != 0; j++) {
                u8 unlocked = 0;
                if ((menu_1c4_rows[i].unlocked && (popup_seen_bits[menu_1c4_rows[i].bits.list[j] >> 2] & (1 << (menu_1c4_rows[i].bits.list[j] & 31)))) || D_001D9358_sda) unlocked = 1;
                menu_1c4_rows[i].unlocked = unlocked;
            }
            break;
        }
        case 0:
        case 2: {
            E_46B158 *entry = &menu_1c4_rows[i];
            u8 unlocked = 0;
            if ((popup_seen_bits[menu_1c4_rows[i].bits.bit >> 2] & (1 << (menu_1c4_rows[i].bits.bit & 31))) || D_001D9358_sda) unlocked = 1;
            entry->unlocked = unlocked;
            next = i + 1;
            break;
        }
        case 3: {
            E_46B158 *entry = &menu_1c4_rows[i];
            u8 unlocked = 0;
            if (D_00142693[0] || D_001D9358_sda) unlocked = 1;
            entry->unlocked = unlocked;
            next = i + 1;
            break;
        }
        case 4:
        default:
            menu_1c4_rows[i].unlocked = 1;
            next = i + 1;
            break;
        }
        i = next;
    }
}
/* localdecomp:end func_L31_0046B158 */
