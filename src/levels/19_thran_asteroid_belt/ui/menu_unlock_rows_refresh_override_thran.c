#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L19_00492770 */
typedef struct { s32 key; s32 p4; s32 p8; union { u32 bit; u32 *list; } bits; s32 mode; u8 unlocked; u8 pad[3]; } E_492770;
extern E_492770 menu_unlock_rows_override_thran[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 menu_unlock_all_override_thran;
__asm__(".extern D_L19_001D9418, 4");

/* Refreshes the unlocked flag of each entry in a table ended by a zero first word. By mode: one
   progress bit (0 and 2), all bits of a list (1), the byte D_00142693 (3), or always set;
   `menu_unlock_all_override_thran` nonzero sets it regardless, except over an empty list, which is always set. */
void menu_unlock_rows_refresh_override_thran(void) {
    s32 i = 0;
    s32 next;
    while (menu_unlock_rows_override_thran[i].key != 0) {
        switch (menu_unlock_rows_override_thran[i].mode) {
        case 1: {
            s32 j;
            menu_unlock_rows_override_thran[i].unlocked = 1;
            next = i + 1;
            for (j = 0; menu_unlock_rows_override_thran[i].bits.list[j] != 0; j++) {
                u8 unlocked = 0;
                if ((menu_unlock_rows_override_thran[i].unlocked && (popup_seen_bits[menu_unlock_rows_override_thran[i].bits.list[j] >> 2] & (1 << (menu_unlock_rows_override_thran[i].bits.list[j] & 31)))) || menu_unlock_all_override_thran) unlocked = 1;
                menu_unlock_rows_override_thran[i].unlocked = unlocked;
            }
            break;
        }
        case 0:
        case 2: {
            E_492770 *entry = &menu_unlock_rows_override_thran[i];
            u8 unlocked = 0;
            if ((popup_seen_bits[menu_unlock_rows_override_thran[i].bits.bit >> 2] & (1 << (menu_unlock_rows_override_thran[i].bits.bit & 31))) || menu_unlock_all_override_thran) unlocked = 1;
            entry->unlocked = unlocked;
            next = i + 1;
            break;
        }
        case 3: {
            E_492770 *entry = &menu_unlock_rows_override_thran[i];
            u8 unlocked = 0;
            if (D_00142693[0] || menu_unlock_all_override_thran) unlocked = 1;
            entry->unlocked = unlocked;
            next = i + 1;
            break;
        }
        case 4:
        default:
            menu_unlock_rows_override_thran[i].unlocked = 1;
            next = i + 1;
            break;
        }
        i = next;
    }
}
/* localdecomp:end func_L19_00492770 */
