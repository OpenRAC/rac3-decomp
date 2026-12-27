#include "common.h"
#include "names/us/levels/level_35.h"
#include "names/us/levels/shared.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L35_00468EA0 */
extern MenuRowsRefreshUnlockedVidcomic4ForceableView D_L35_002ECCA8[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
extern s32 D_001D9388_sda;
__asm__(".extern D_001D9388_sda, 4");

/* Walks the table at D_L35_002ECCA8 until an entry with id 0 and sets each entry's flag by its mode
 * from the bit set at `popup_seen_bits_us` (single bit or all of a list), or from D_00142693, forced on by
 * D_001D9388. */
void unlock_refresh_rows_forced_vidcomic5_us(void) {
    s32 i = 0;
    s32 n;
    while (D_L35_002ECCA8[i].unk_00 != 0) {
        switch (D_L35_002ECCA8[i].mode) {
        case 1: {
            s32 k;
            D_L35_002ECCA8[i].flag = 1;
            n = i + 1;
            for (k = 0; D_L35_002ECCA8[i].c.list[k] != 0; k++) {
                u8 v = 0;
                if ((D_L35_002ECCA8[i].flag && (popup_seen_bits_us[D_L35_002ECCA8[i].c.list[k] >> 2] & (1 << (D_L35_002ECCA8[i].c.list[k] & 31)))) || D_001D9388_sda) v = 1;
                D_L35_002ECCA8[i].flag = v;
            }
            break;
        }
        case 0:
        case 2: {
            MenuRowsRefreshUnlockedVidcomic4ForceableView *e = &D_L35_002ECCA8[i];
            u8 v = 0;
            if ((popup_seen_bits_us[D_L35_002ECCA8[i].c.bit >> 2] & (1 << (D_L35_002ECCA8[i].c.bit & 31))) || D_001D9388_sda) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 3: {
            MenuRowsRefreshUnlockedVidcomic4ForceableView *e = &D_L35_002ECCA8[i];
            u8 v = 0;
            if (D_00142693[0] || D_001D9388_sda) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 4:
        default:
            D_L35_002ECCA8[i].flag = 1;
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L35_00468EA0 */
