#include "common.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L30_00467440 */
extern MenuRowsRefreshUnlockedVidcomic4ForceableView popup_unlock_list_any_vidcomic_unnamed_us[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
extern s32 challenge_mode_active();

/* Walks a table of entries ending in a zero entry and sets each entry's flag byte from its mode:
 * from bits in the global bit array, from a list where any bit counts, or from one global byte,
 * true also when challenge_mode_active. */
void popup_unlock_list_refresh_any_vidcomic_unnamed_us(void) {
    s32 i = 0;
    s32 n;
    while (popup_unlock_list_any_vidcomic_unnamed_us[i].unk_00 != 0) {
        switch (popup_unlock_list_any_vidcomic_unnamed_us[i].mode) {
        case 0: {
            MenuRowsRefreshUnlockedVidcomic4ForceableView *e = &popup_unlock_list_any_vidcomic_unnamed_us[i];
            u8 v = 0;
            if ((popup_seen_bits_us[popup_unlock_list_any_vidcomic_unnamed_us[i].c.bit >> 2] & (1 << (popup_unlock_list_any_vidcomic_unnamed_us[i].c.bit & 31))) || challenge_mode_active()) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 1: {
            s32 k;
            popup_unlock_list_any_vidcomic_unnamed_us[i].flag = 0;
            n = i + 1;
            for (k = 0; popup_unlock_list_any_vidcomic_unnamed_us[i].c.list[k] != 0; k++) {
                u8 v = 0;
                if (popup_unlock_list_any_vidcomic_unnamed_us[i].flag || (popup_seen_bits_us[popup_unlock_list_any_vidcomic_unnamed_us[i].c.list[k] >> 2] & (1 << (popup_unlock_list_any_vidcomic_unnamed_us[i].c.list[k] & 31))) || challenge_mode_active()) v = 1;
                popup_unlock_list_any_vidcomic_unnamed_us[i].flag = v;
            }
            break;
        }
        case 2: {
            MenuRowsRefreshUnlockedVidcomic4ForceableView *e = &popup_unlock_list_any_vidcomic_unnamed_us[i];
            u8 v = 0;
            if ((popup_seen_bits_us[popup_unlock_list_any_vidcomic_unnamed_us[i].c.bit >> 2] & (1 << (popup_unlock_list_any_vidcomic_unnamed_us[i].c.bit & 31))) || challenge_mode_active()) v = 1;
            e->flag = v;
            do { n = i + 1; } while (0);
            break;
        }
        case 3:
        case 4:
        default: {
            MenuRowsRefreshUnlockedVidcomic4ForceableView *e = &popup_unlock_list_any_vidcomic_unnamed_us[i];
            u8 v = 0;
            if (D_00142693[0] || challenge_mode_active()) v = 1;
            e->flag = v;
            do { n = i + 1; } while (0);
            break;
        }
        }
        i = n;
    }
}
/* localdecomp:end func_L30_00467440 */
