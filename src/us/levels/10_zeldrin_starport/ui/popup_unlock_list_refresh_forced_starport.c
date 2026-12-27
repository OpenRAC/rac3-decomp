#include "common.h"
#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L10_0047D080 */
extern MenuRowsRefreshUnlockedVidcomic4ForceableView popup_unlock_list_forced_starport_us[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
extern s32 D_001D9588_sda;
__asm__(".extern D_001D9588_sda, 4");

/* Refreshes a table of flags: for each entry, sets its flag from a bit (or all bits of a list) in
 * the global flag array, forced on by a global override, with modes 3 and 4 using a fixed flag or
 * always 1. */
void popup_unlock_list_refresh_forced_starport_us(void) {
    s32 i = 0;
    s32 n;
    while (popup_unlock_list_forced_starport_us[i].unk_00 != 0) {
        switch (popup_unlock_list_forced_starport_us[i].mode) {
        case 1: {
            s32 k;
            popup_unlock_list_forced_starport_us[i].flag = 1;
            n = i + 1;
            for (k = 0; popup_unlock_list_forced_starport_us[i].c.list[k] != 0; k++) {
                u8 v = 0;
                if ((popup_unlock_list_forced_starport_us[i].flag && (popup_seen_bits_us[popup_unlock_list_forced_starport_us[i].c.list[k] >> 2] & (1 << (popup_unlock_list_forced_starport_us[i].c.list[k] & 31)))) || D_001D9588_sda) v = 1;
                popup_unlock_list_forced_starport_us[i].flag = v;
            }
            break;
        }
        case 0:
        case 2: {
            MenuRowsRefreshUnlockedVidcomic4ForceableView *e = &popup_unlock_list_forced_starport_us[i];
            u8 v = 0;
            if ((popup_seen_bits_us[popup_unlock_list_forced_starport_us[i].c.bit >> 2] & (1 << (popup_unlock_list_forced_starport_us[i].c.bit & 31))) || D_001D9588_sda) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 3: {
            MenuRowsRefreshUnlockedVidcomic4ForceableView *e = &popup_unlock_list_forced_starport_us[i];
            u8 v = 0;
            if (D_00142693[0] || D_001D9588_sda) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 4:
        default:
            popup_unlock_list_forced_starport_us[i].flag = 1;
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L10_0047D080 */
