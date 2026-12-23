#include "common.h"
#include "names/us/levels/level_11.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L11_004719A8 (src/levels/11_obani_moons/L11_004719A8.c) */
/* localdecomp:start func_L11_0046E008 */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u32 *fC;
    s32 f10;
    u8 f14;
} ObaniMenuUnlockRow;
extern ObaniMenuUnlockRow obani_menu_unlock_rows_us[];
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
    while (obani_menu_unlock_rows_us[i].f0 != 0) {
        switch (obani_menu_unlock_rows_us[i].f10) {
        case 0:
            obani_menu_unlock_rows_us[i].f14 = challenge_mode_active() || bit_4719A8((u32)obani_menu_unlock_rows_us[i].fC);
            n = i + 1;
            break;
        case 1:
            n = i + 1;
            obani_menu_unlock_rows_us[i].f14 = 1;
            for (j = 0; obani_menu_unlock_rows_us[i].fC[j] != 0; j++) {
                obani_menu_unlock_rows_us[i].f14 = challenge_mode_active() || (obani_menu_unlock_rows_us[i].f14 != 0 && bit_4719A8(obani_menu_unlock_rows_us[i].fC[j]));
            }
            break;
        case 2:
            n = i + 1;
            obani_menu_unlock_rows_us[i].f14 = bit_4719A8((u32)obani_menu_unlock_rows_us[i].fC) != 0;
            break;
        case 3:
            n = i + 1;
            obani_menu_unlock_rows_us[i].f14 = D_00142693[0] != 0;
            obani_menu_unlock_rows_us[i].f14 = challenge_mode_active();
            break;
        case 4:
        default:
            if (obani_menu_unlock_rows_us[i].f0 == 0x1C3) {
                n = i + 1;
                obani_menu_unlock_rows_us[i].f14 = 1;
            } else {
                n = i + 1;
                obani_menu_unlock_rows_us[i].f14 = D_00142693[0] != 0;
                obani_menu_unlock_rows_us[i].f14 = challenge_mode_active();
            }
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L11_0046E008 */
