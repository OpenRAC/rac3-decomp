#include "common.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L09_004B4180 */
extern MenuRowsRefreshUnlockedVidcomic4ForceableView D_L09_002ED048[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
extern s32 unlock_override_tyhrranosis_us;
__asm__(".extern D_L09_001D94C8, 4");

/* Walks the level's condition table and sets each entry's flag byte from global bit flags (single
 * bit, list of bits, or fixed byte, by entry mode), forcing it on when a global override is set. */
void menu_1c4_refresh_rows_tyhrranosis_us(void) {
    s32 i = 0;
    s32 n;
    while (D_L09_002ED048[i].unk_00 != 0) {
        switch (D_L09_002ED048[i].mode) {
        case 1: {
            s32 k;
            D_L09_002ED048[i].flag = 1;
            n = i + 1;
            for (k = 0; D_L09_002ED048[i].c.list[k] != 0; k++) {
                u8 v = 0;
                if ((D_L09_002ED048[i].flag && (popup_seen_bits_us[D_L09_002ED048[i].c.list[k] >> 2] & (1 << (D_L09_002ED048[i].c.list[k] & 31)))) || unlock_override_tyhrranosis_us) v = 1;
                D_L09_002ED048[i].flag = v;
            }
            break;
        }
        case 0:
        case 2: {
            MenuRowsRefreshUnlockedVidcomic4ForceableView *e = &D_L09_002ED048[i];
            u8 v = 0;
            if ((popup_seen_bits_us[D_L09_002ED048[i].c.bit >> 2] & (1 << (D_L09_002ED048[i].c.bit & 31))) || unlock_override_tyhrranosis_us) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 3: {
            MenuRowsRefreshUnlockedVidcomic4ForceableView *e = &D_L09_002ED048[i];
            u8 v = 0;
            if (D_00142693[0] || unlock_override_tyhrranosis_us) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 4:
        default:
            D_L09_002ED048[i].flag = 1;
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L09_004B4180 */
