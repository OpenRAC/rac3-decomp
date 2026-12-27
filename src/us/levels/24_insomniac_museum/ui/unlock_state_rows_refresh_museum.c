#include "common.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L24_0047F708 */
extern MenuRowsRefreshUnlockedVidcomic4ForceableView D_L24_002EA628[];
extern u32 popup_seen_bits_us[];
extern u8 D_00142693[];
extern s32 D_001D9388_sda;
__asm__(".extern D_001D9388_sda, 4");

/* Walks the table D_L24_002EA628 until a zero entry and sets each entry's flag from bits in the
 * global bit array `popup_seen_bits_us` (single bit or a list that must all be set), D_00142693, or a global
 * override, depending on the entry mode. */
void unlock_state_rows_refresh_museum_us(void) {
    s32 i = 0;
    s32 n;
    while (D_L24_002EA628[i].unk_00 != 0) {
        switch (D_L24_002EA628[i].mode) {
        case 1: {
            s32 k;
            D_L24_002EA628[i].flag = 1;
            n = i + 1;
            for (k = 0; D_L24_002EA628[i].c.list[k] != 0; k++) {
                u8 v = 0;
                if ((D_L24_002EA628[i].flag && (popup_seen_bits_us[D_L24_002EA628[i].c.list[k] >> 2] & (1 << (D_L24_002EA628[i].c.list[k] & 31)))) || D_001D9388_sda) v = 1;
                D_L24_002EA628[i].flag = v;
            }
            break;
        }
        case 0:
        case 2: {
            MenuRowsRefreshUnlockedVidcomic4ForceableView *e = &D_L24_002EA628[i];
            u8 v = 0;
            if ((popup_seen_bits_us[D_L24_002EA628[i].c.bit >> 2] & (1 << (D_L24_002EA628[i].c.bit & 31))) || D_001D9388_sda) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 3: {
            MenuRowsRefreshUnlockedVidcomic4ForceableView *e = &D_L24_002EA628[i];
            u8 v = 0;
            if (D_00142693[0] || D_001D9388_sda) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 4:
        default:
            D_L24_002EA628[i].flag = 1;
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L24_0047F708 */
