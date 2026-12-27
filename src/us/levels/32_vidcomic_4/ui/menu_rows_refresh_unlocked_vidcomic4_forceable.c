#include "common.h"
#include "names/us/levels/level_32.h"
#include "names/us/levels/shared.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L32_00470F58 */
extern MenuRowsRefreshUnlockedVidcomic4ForceableView unlock_entries_forced_vidcomic4_us[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
extern s32 D_001D9388_sda;
__asm__(".extern D_001D9388_sda, 4");

/* Recomputes the flag byte of each entry of a table (until a zero id) by its mode, from one or a
 * list of bits in a global bit array or a global byte, with a global override setting it on. */
void unlock_entries_refresh_forced_vidcomic4_us(void) {
    s32 i = 0;
    s32 n;
    while (unlock_entries_forced_vidcomic4_us[i].unk_00 != 0) {
        switch (unlock_entries_forced_vidcomic4_us[i].mode) {
        case 1: {
            s32 k;
            unlock_entries_forced_vidcomic4_us[i].flag = 1;
            n = i + 1;
            for (k = 0; unlock_entries_forced_vidcomic4_us[i].c.list[k] != 0; k++) {
                u8 v = 0;
                if ((unlock_entries_forced_vidcomic4_us[i].flag && (popup_seen_bits_us[unlock_entries_forced_vidcomic4_us[i].c.list[k] >> 2] & (1 << (unlock_entries_forced_vidcomic4_us[i].c.list[k] & 31)))) || D_001D9388_sda) v = 1;
                unlock_entries_forced_vidcomic4_us[i].flag = v;
            }
            break;
        }
        case 0:
        case 2: {
            MenuRowsRefreshUnlockedVidcomic4ForceableView *e = &unlock_entries_forced_vidcomic4_us[i];
            u8 v = 0;
            if ((popup_seen_bits_us[unlock_entries_forced_vidcomic4_us[i].c.bit >> 2] & (1 << (unlock_entries_forced_vidcomic4_us[i].c.bit & 31))) || D_001D9388_sda) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 3: {
            MenuRowsRefreshUnlockedVidcomic4ForceableView *e = &unlock_entries_forced_vidcomic4_us[i];
            u8 v = 0;
            if (D_00142693[0] || D_001D9388_sda) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 4:
        default:
            unlock_entries_forced_vidcomic4_us[i].flag = 1;
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L32_00470F58 */
