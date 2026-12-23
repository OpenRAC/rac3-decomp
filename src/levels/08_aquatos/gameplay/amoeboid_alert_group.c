#include "common.h"
#include "names/levels/data_08.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L08_003A7A50 */
extern u16 *moby_group_member_lists[];
extern u8 *moby_array;
__asm__(".extern D_L08_001DF258, 4");
extern s32 moby_group_last_index;
extern void alert_group_e81e0(s32, s32);

/* Writes 0 to byte +0xBC of the moby's group, then sets the alert word (pvars +0x2D8) on every
   member of the same class. Does nothing for a moby without a group. */
void amoeboid_alert_group(u8 *moby)
{
    u16 *member_list;
    u8 *member;
    if (moby[0x21] == 0xFF)
        return;
    alert_group_e81e0(moby[0x21], 0);
    member_list = moby_group_member_lists[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= moby_group_last_index && member_list != 0 &&
           ((member_list != 0 && (s16)member_list[-1] >= 0) || member_list == moby_group_member_lists[moby[0x21]])) {
        member = moby_array + ((*member_list & 0x7FFF) << 8);
        if (member == 0)
            break;
        if (*(s16 *)(member + 0xAA) == *(s16 *)(moby + 0xAA))
            *(s32 *)(*(u8 **)(member + 0x68) + 0x2D8) = 1;
        member_list++;
    }
}
/* localdecomp:end func_L08_003A7A50 */
