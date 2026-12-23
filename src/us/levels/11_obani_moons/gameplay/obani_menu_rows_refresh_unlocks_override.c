#include "common.h"
#include "names/us/levels/level_11.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L11_00473BE0 (src/levels/11_obani_moons/L11_00473BE0.c) */
/* localdecomp:start func_L11_00470240 */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u32 *fC;
    s32 f10;
    u8 f14;
} ObaniOverrideUnlockRow;
extern ObaniOverrideUnlockRow obani_override_unlock_rows_us[];
extern s32 popup_seen_bits_us[];
extern u8 D_00142693[];
extern s32 obani_menu_unlock_override_us;

/* An inline helper, as retail keeps the mask and the and: written in one expression,
 * gcc folds the test into a shift (srav/andi). */
static __inline__ s32 bit_473BE0(u32 b)
{
    return popup_seen_bits_us[b >> 2] & (1 << (b & 0x1F));
}

/* Walks the table `obani_override_unlock_rows_us` and sets each entry's flag from the bits of a global bitset (ANDed
 * over a list for kind 1), or from a byte, ORed with a global flag. */
void obani_menu_rows_refresh_unlocks_override_us(void)
{
    s32 i;
    s32 j;

    for (i = 0; obani_override_unlock_rows_us[i].f0 != 0; i++) {
        switch (obani_override_unlock_rows_us[i].f10) {
        case 1:
            obani_override_unlock_rows_us[i].f14 = 1;
            for (j = 0; obani_override_unlock_rows_us[i].fC[j] != 0; j++) {
                obani_override_unlock_rows_us[i].f14 = (obani_override_unlock_rows_us[i].f14 != 0 && bit_473BE0(obani_override_unlock_rows_us[i].fC[j])) || obani_menu_unlock_override_us != 0;
            }
            break;
        case 0:
        case 2:
            obani_override_unlock_rows_us[i].f14 = bit_473BE0((u32)obani_override_unlock_rows_us[i].fC) || obani_menu_unlock_override_us != 0;
            break;
        case 3:
            obani_override_unlock_rows_us[i].f14 = D_00142693[0] != 0 || obani_menu_unlock_override_us != 0;
            break;
        case 4:
        default:
            obani_override_unlock_rows_us[i].f14 = 1;
            break;
        }
    }
}
/* localdecomp:end func_L11_00470240 */
