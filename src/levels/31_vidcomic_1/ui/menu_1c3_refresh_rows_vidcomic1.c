#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_31.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L31_0046A050 */
typedef struct { s32 key; s32 p4; s32 p8; union { u32 bit; u32 *list; } bits; s32 mode; u8 unlocked; u8 pad[3]; } E_0046A050;
extern E_0046A050 menu_1c3_rows[];
extern u32 popup_seen_bits[];
extern u8 D_00142693[];
int challenge_mode_active(void);

/* Refreshes the unlocked flag of each entry of a table ended by a zero first word. By mode: one
   progress bit (0 and 2), any bit of a list (1), or the byte D_00142693 (otherwise); challenge
   mode unlocks every entry. */
void menu_1c3_refresh_rows_vidcomic1(void) {
    s32 i;

    i = 0;
    while (menu_1c3_rows[i].key != 0) {
        switch (menu_1c3_rows[i].mode) {
        case 0:
            menu_1c3_rows[i].unlocked = (popup_seen_bits[menu_1c3_rows[i].bits.bit >> 2] & (1 << (menu_1c3_rows[i].bits.bit & 31))) || challenge_mode_active();
            break;
        case 1: {
            s32 j;
            menu_1c3_rows[i].unlocked = 0;
            for (j = 0; menu_1c3_rows[i].bits.list[j] != 0; j++)
                menu_1c3_rows[i].unlocked = menu_1c3_rows[i].unlocked || (popup_seen_bits[menu_1c3_rows[i].bits.list[j] >> 2] & (1 << (menu_1c3_rows[i].bits.list[j] & 31))) || challenge_mode_active();
            break;
        }
        case 2:
            menu_1c3_rows[i].unlocked = (popup_seen_bits[menu_1c3_rows[i].bits.bit >> 2] & (1 << (menu_1c3_rows[i].bits.bit & 31))) || challenge_mode_active();
            break;
        case 3:
            /* Written out apart from the default (cross-jumping merges the two bodies): one more path
               into the shared `i++`, which gives gcse's `i + 1` temporary the weight that keeps it
               in i's register, as in retail. */
            menu_1c3_rows[i].unlocked = D_00142693[0] || challenge_mode_active();
            break;
        case 4:
        default:
            menu_1c3_rows[i].unlocked = D_00142693[0] || challenge_mode_active();
            break;
        }
        i++;
    }
}
/* localdecomp:end func_L31_0046A050 */
