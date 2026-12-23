#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L19_00491668 */
typedef struct { s32 key; s32 p4; s32 p8; union { u32 bit; u32 *list; } bits; s32 mode; u8 unlocked; u8 pad[3]; } E_00491668;
extern E_00491668 menu_unlock_rows_any_bit_thran[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
int challenge_mode_active(void);

/* Refreshes the unlocked flag of each entry in a table ended by a zero first word. By mode: one
   progress bit (0 and 2), any bit of a list (1), or the byte D_00142693; challenge mode also
   sets it, though not for an empty list. */
void menu_unlock_rows_refresh_any_bit_thran(void) {
    s32 i;

    i = 0;
    while (menu_unlock_rows_any_bit_thran[i].key != 0) {
        switch (menu_unlock_rows_any_bit_thran[i].mode) {
        case 0:
            menu_unlock_rows_any_bit_thran[i].unlocked = (popup_seen_bits[menu_unlock_rows_any_bit_thran[i].bits.bit >> 2] & (1 << (menu_unlock_rows_any_bit_thran[i].bits.bit & 31))) || challenge_mode_active();
            break;
        case 1: {
            s32 j;
            menu_unlock_rows_any_bit_thran[i].unlocked = 0;
            for (j = 0; menu_unlock_rows_any_bit_thran[i].bits.list[j] != 0; j++)
                menu_unlock_rows_any_bit_thran[i].unlocked = menu_unlock_rows_any_bit_thran[i].unlocked || (popup_seen_bits[menu_unlock_rows_any_bit_thran[i].bits.list[j] >> 2] & (1 << (menu_unlock_rows_any_bit_thran[i].bits.list[j] & 31))) || challenge_mode_active();
            break;
        }
        case 2:
            menu_unlock_rows_any_bit_thran[i].unlocked = (popup_seen_bits[menu_unlock_rows_any_bit_thran[i].bits.bit >> 2] & (1 << (menu_unlock_rows_any_bit_thran[i].bits.bit & 31))) || challenge_mode_active();
            break;
        case 3:
            /* Written out apart from the default (cross-jumping merges the two bodies): one more path
               into the shared `i++`, which gives gcse's `i + 1` temporary the weight that keeps it
               in i's register, as in retail. */
            menu_unlock_rows_any_bit_thran[i].unlocked = D_00142693[0] || challenge_mode_active();
            break;
        case 4:
        default:
            menu_unlock_rows_any_bit_thran[i].unlocked = D_00142693[0] || challenge_mode_active();
            break;
        }
        i++;
    }
}
/* localdecomp:end func_L19_00491668 */
