#include "common.h"
#include "names/us/levels/level_11.h"
#include "names/us/levels/shared.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L11_0046E008 */
extern struct ObaniMenuUnlockRows obani_menu_unlock_rows_us[];
extern s32 popup_seen_bits_us[];
extern u8 D_00142693[];
extern s32 challenge_mode_active(void);

/* An inline helper, as retail keeps the mask and the and: written in one expression,
 * gcc folds the test into a shift (srav/andi). */
static __inline__ s32 bit_4719A8(u32 b)
{
    return popup_seen_bits_us[b >> 2] & (1 << (b & 0x1F));
}

/* Recomputes the flag byte of each entry of a table (until a zero id) by its kind, from one or a
 * list of bits in a global bit array or a global byte, with challenge_mode_active forcing it on in
 * most kinds. */
void obani_menu_rows_refresh_unlocks_us(void)
{
    s32 i;
    s32 j;
    s32 n;

    i = 0;
    while (obani_menu_unlock_rows_us[i].unk_00 != 0) {
        switch (obani_menu_unlock_rows_us[i].state) {
        case 0:
            obani_menu_unlock_rows_us[i].unk_14 = challenge_mode_active() || bit_4719A8((u32)obani_menu_unlock_rows_us[i].unk_0C);
            n = i + 1;
            break;
        case 1:
            n = i + 1;
            obani_menu_unlock_rows_us[i].unk_14 = 1;
            for (j = 0; ((u32 *)obani_menu_unlock_rows_us[i].unk_0C)[j] != 0; j++) {
                obani_menu_unlock_rows_us[i].unk_14 = challenge_mode_active() || (obani_menu_unlock_rows_us[i].unk_14 != 0 && bit_4719A8(((u32 *)obani_menu_unlock_rows_us[i].unk_0C)[j]));
            }
            break;
        case 2:
            n = i + 1;
            obani_menu_unlock_rows_us[i].unk_14 = bit_4719A8((u32)obani_menu_unlock_rows_us[i].unk_0C) != 0;
            break;
        case 3:
            n = i + 1;
            obani_menu_unlock_rows_us[i].unk_14 = D_00142693[0] != 0;
            obani_menu_unlock_rows_us[i].unk_14 = challenge_mode_active();
            break;
        case 4:
        default:
            if (obani_menu_unlock_rows_us[i].unk_00 == 0x1C3) {
                n = i + 1;
                obani_menu_unlock_rows_us[i].unk_14 = 1;
            } else {
                n = i + 1;
                obani_menu_unlock_rows_us[i].unk_14 = D_00142693[0] != 0;
                obani_menu_unlock_rows_us[i].unk_14 = challenge_mode_active();
            }
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L11_0046E008 */
