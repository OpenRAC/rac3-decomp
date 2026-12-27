#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_11.h"
#include "names/levels/shared.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L11_004719A8 */
extern struct ObaniMenuUnlockRows obani_menu_unlock_rows[];
extern s32 popup_seen_bits[];
extern u8 D_00142693[];
extern s32 challenge_mode_active(void);

/* An inline helper, as retail keeps the mask and the and: written in one expression,
 * gcc folds the test into a shift (srav/andi). */
static __inline__ s32 bit_4719A8(u32 b)
{
    return popup_seen_bits[b >> 2] & (1 << (b & 0x1F));
}

/* Recomputes the unlocked flag of every row of a menu table from the row's kind: a game bit, a
   list of game bits that must all be set, or D_00142693; challenge mode unlocks most rows. The
   row with text 0x1C3 is always unlocked. */
void obani_menu_rows_refresh_unlocks(void)
{
    s32 i;
    s32 j;
    s32 next;

    i = 0;
    while (obani_menu_unlock_rows[i].unk_00 != 0) {
        switch (obani_menu_unlock_rows[i].state) {
        case 0:
            obani_menu_unlock_rows[i].unk_14 = challenge_mode_active() || bit_4719A8((u32)obani_menu_unlock_rows[i].unk_0C);
            next = i + 1;
            break;
        case 1:
            next = i + 1;
            obani_menu_unlock_rows[i].unk_14 = 1;
            for (j = 0; ((u32 *)obani_menu_unlock_rows[i].unk_0C)[j] != 0; j++) {
                obani_menu_unlock_rows[i].unk_14 = challenge_mode_active() || (obani_menu_unlock_rows[i].unk_14 != 0 && bit_4719A8(((u32 *)obani_menu_unlock_rows[i].unk_0C)[j]));
            }
            break;
        case 2:
            next = i + 1;
            obani_menu_unlock_rows[i].unk_14 = bit_4719A8((u32)obani_menu_unlock_rows[i].unk_0C) != 0;
            break;
        case 3:
            next = i + 1;
            obani_menu_unlock_rows[i].unk_14 = D_00142693[0] != 0;
            obani_menu_unlock_rows[i].unk_14 = challenge_mode_active();
            break;
        case 4:
        default:
            if (obani_menu_unlock_rows[i].unk_00 == 0x1C3) {
                next = i + 1;
                obani_menu_unlock_rows[i].unk_14 = 1;
            } else {
                next = i + 1;
                obani_menu_unlock_rows[i].unk_14 = D_00142693[0] != 0;
                obani_menu_unlock_rows[i].unk_14 = challenge_mode_active();
            }
            break;
        }
        i = next;
    }
}
/* localdecomp:end func_L11_004719A8 */
