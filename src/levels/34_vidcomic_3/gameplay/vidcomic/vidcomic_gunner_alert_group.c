#include "common.h"
#include "names/levels/level_34.h"

/* localdecomp:start func_L34_003509D8 */
extern u16 *vidcomic_moby_group_lists_l34[];
extern u8 *vidcomic_moby_table_base_l34;
__asm__(".extern D_L34_001DF79C, 16");
extern s32 D_001DF7D8_sda;

/* Sets the triggered word (pvars+0x270) on every member of the moby's group that has the same
   class. */
void vidcomic_gunner_alert_group(u8 *moby) {
    u16 *member_index;
    u8 *member;
    if (moby[0x21] == 0xFF)
        return;
    member_index = vidcomic_moby_group_lists_l34[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= D_001DF7D8_sda && member_index != 0 &&
           ((s16)member_index[-1] >= 0 || member_index == vidcomic_moby_group_lists_l34[moby[0x21]])) {
        member = vidcomic_moby_table_base_l34 + ((*member_index & 0x7FFF) << 8);
        if (member == 0)
            break;
        if (*(s16 *)(member + 0xAA) == *(s16 *)(moby + 0xAA))
            *(s32 *)(*(u8 **)(member + 0x68) + 0x270) = 1;
        member_index++;
    }
}
/* localdecomp:end func_L34_003509D8 */
