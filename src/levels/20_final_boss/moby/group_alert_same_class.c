#include "common.h"
#include "names/levels/data_20.h"
#include "names/levels/level_20.h"

/* localdecomp:start func_L20_003FB1F0 */
__asm__(".extern D_L20_001E029C, 16");
extern u8 *moby_array;
__asm__(".extern D_L20_001E02D8, 4");
extern s32 moby_group_total;
extern u16 *moby_groups[];

/* Alerts the moby's group: sets the flag at pvar 0x2E8 on every group member of the same class.
   Does nothing when the moby has no group. */
void group_alert_same_class(u8 *moby) {
    u16 *member;
    u8 *other;

    if (moby[0x21] == 0xFF) {
        return;
    }
    member = moby_groups[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= moby_group_total && member != 0 &&
           ((s16)member[-1] >= 0 || member == moby_groups[moby[0x21]])) {
        other = moby_array + ((*member & 0x7FFF) << 8);
        if (other == 0) {
            break;
        }
        if (*(s16 *)(other + 0xAA) == *(s16 *)(moby + 0xAA)) {
            *(s32 *)(*(u8 **)(other + 0x68) + 0x2E8) = 1;
        }
        member++;
    }
}
/* localdecomp:end func_L20_003FB1F0 */
