#include "common.h"
#include "names/us/levels/level_17.h"
#include "names/us/levels/shared.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L17_00473AC8 */
extern MenuRowsRefreshUnlockedVidcomic4ForceableView unlock_list_forced_l17_us[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
extern s32 unlock_list_force_available_l17_us;
__asm__(".extern D_L17_001D9408, 4");

/* Walks a table until a zero entry and sets each entry's flag byte from its mode: tests one or all
 * bits in a global bitset, a fixed byte, or always 1, and also sets it when a global override is
 * on. */
void unlock_list_refresh_forced_us(void) {
    s32 i = 0;
    s32 n;
    while (unlock_list_forced_l17_us[i].unk_00 != 0) {
        switch (unlock_list_forced_l17_us[i].mode) {
        case 1: {
            s32 k;
            unlock_list_forced_l17_us[i].flag = 1;
            n = i + 1;
            for (k = 0; unlock_list_forced_l17_us[i].c.list[k] != 0; k++) {
                u8 v = 0;
                if ((unlock_list_forced_l17_us[i].flag && (popup_seen_bits_us[unlock_list_forced_l17_us[i].c.list[k] >> 2] & (1 << (unlock_list_forced_l17_us[i].c.list[k] & 31)))) || unlock_list_force_available_l17_us) v = 1;
                unlock_list_forced_l17_us[i].flag = v;
            }
            break;
        }
        case 0:
        case 2: {
            MenuRowsRefreshUnlockedVidcomic4ForceableView *e = &unlock_list_forced_l17_us[i];
            u8 v = 0;
            if ((popup_seen_bits_us[unlock_list_forced_l17_us[i].c.bit >> 2] & (1 << (unlock_list_forced_l17_us[i].c.bit & 31))) || unlock_list_force_available_l17_us) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 3: {
            MenuRowsRefreshUnlockedVidcomic4ForceableView *e = &unlock_list_forced_l17_us[i];
            u8 v = 0;
            if (D_00142693[0] || unlock_list_force_available_l17_us) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 4:
        default:
            unlock_list_forced_l17_us[i].flag = 1;
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L17_00473AC8 */
