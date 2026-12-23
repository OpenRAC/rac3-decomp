#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_11.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L11_00473BE0 */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u32 *fC;
    s32 f10;
    u8 f14;
} ObaniOverrideUnlockRow;
extern ObaniOverrideUnlockRow obani_override_unlock_rows[];
extern s32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 obani_menu_unlock_override;

/* An inline helper, as retail keeps the mask and the and: written in one expression,
 * gcc folds the test into a shift (srav/andi). */
static __inline__ s32 bit_473BE0(u32 b)
{
    return popup_seen_bits[b >> 2] & (1 << (b & 0x1F));
}

/* Recomputes the unlocked flag of every row of a menu table from a game bit, a list of game bits
   that must all be set, or D_00142693; other kinds are always unlocked. A non-zero
   `obani_menu_unlock_override` unlocks the bit and byte rows too. */
void obani_menu_rows_refresh_unlocks_override(void)
{
    s32 i;
    s32 j;

    for (i = 0; obani_override_unlock_rows[i].f0 != 0; i++) {
        switch (obani_override_unlock_rows[i].f10) {
        case 1:
            obani_override_unlock_rows[i].f14 = 1;
            for (j = 0; obani_override_unlock_rows[i].fC[j] != 0; j++) {
                obani_override_unlock_rows[i].f14 = (obani_override_unlock_rows[i].f14 != 0 && bit_473BE0(obani_override_unlock_rows[i].fC[j])) || obani_menu_unlock_override != 0;
            }
            break;
        case 0:
        case 2:
            obani_override_unlock_rows[i].f14 = bit_473BE0((u32)obani_override_unlock_rows[i].fC) || obani_menu_unlock_override != 0;
            break;
        case 3:
            obani_override_unlock_rows[i].f14 = D_00142693[0] != 0 || obani_menu_unlock_override != 0;
            break;
        case 4:
        default:
            obani_override_unlock_rows[i].f14 = 1;
            break;
        }
    }
}
/* localdecomp:end func_L11_00473BE0 */
