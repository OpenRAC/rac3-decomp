#include "common.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L30_00468548 */
extern MenuRowsRefreshUnlockedVidcomic4ForceableView popup_unlock_list_forced_vidcomic_unnamed_us[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
extern s32 D_001D9388_sda;
__asm__(".extern D_001D9388_sda, 4");

/* Walks a table of entries and sets each flag from a bit in a global bit array, an AND over a list
 * of bits, or a global byte, depending on the entry mode; a global override forces the flag on. */
void popup_unlock_list_refresh_forced_vidcomic_unnamed_us(void) {
    s32 i = 0;
    s32 n;
    while (popup_unlock_list_forced_vidcomic_unnamed_us[i].unk_00 != 0) {
        switch (popup_unlock_list_forced_vidcomic_unnamed_us[i].mode) {
        case 1: {
            s32 k;
            popup_unlock_list_forced_vidcomic_unnamed_us[i].flag = 1;
            n = i + 1;
            for (k = 0; popup_unlock_list_forced_vidcomic_unnamed_us[i].c.list[k] != 0; k++) {
                u8 v = 0;
                if ((popup_unlock_list_forced_vidcomic_unnamed_us[i].flag && (popup_seen_bits_us[popup_unlock_list_forced_vidcomic_unnamed_us[i].c.list[k] >> 2] & (1 << (popup_unlock_list_forced_vidcomic_unnamed_us[i].c.list[k] & 31)))) || D_001D9388_sda) v = 1;
                popup_unlock_list_forced_vidcomic_unnamed_us[i].flag = v;
            }
            break;
        }
        case 0:
        case 2: {
            MenuRowsRefreshUnlockedVidcomic4ForceableView *e = &popup_unlock_list_forced_vidcomic_unnamed_us[i];
            u8 v = 0;
            if ((popup_seen_bits_us[popup_unlock_list_forced_vidcomic_unnamed_us[i].c.bit >> 2] & (1 << (popup_unlock_list_forced_vidcomic_unnamed_us[i].c.bit & 31))) || D_001D9388_sda) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 3: {
            MenuRowsRefreshUnlockedVidcomic4ForceableView *e = &popup_unlock_list_forced_vidcomic_unnamed_us[i];
            u8 v = 0;
            if (D_00142693[0] || D_001D9388_sda) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 4:
        default:
            popup_unlock_list_forced_vidcomic_unnamed_us[i].flag = 1;
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L30_00468548 */
