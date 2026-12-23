#include "common.h"
#include "names/levels/data_08.h"
#include "names/levels/level_08.h"

/* localdecomp:start func_L08_003A0E90 */
extern s16 *moby_group_member_lists[];
extern u8 *moby_array;
__asm__(".extern D_L08_001DF21C, 16");
extern s32 moby_group_last_index;

/* Alerts the moby's group: sets the flag at pvars +0x198 on every member of the same class. */
void moby_group_alert_small(u8 *moby) {
    s16 *member;
    u8 *other;

    if (moby[0x21] == 0xFF) {
        return;
    }
    member = moby_group_member_lists[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= moby_group_last_index && member != 0 && (member[-1] >= 0 || member == moby_group_member_lists[moby[0x21]])) {
        other = moby_array + ((*(u16 *)member & 0x7FFF) << 8);
        if (other == 0) {
            break;
        }
        member++;
        if (*(s16 *)(other + 0xAA) == *(s16 *)(moby + 0xAA)) {
            *(s32 *)(*(u8 **)(other + 0x68) + 0x198) = 1;
        }
    }
}
/* localdecomp:end func_L08_003A0E90 */
