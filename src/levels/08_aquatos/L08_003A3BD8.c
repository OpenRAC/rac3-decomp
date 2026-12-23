#include "common.h"
#include "names/levels/data_08.h"
#include "names/levels/level_08.h"

/* localdecomp:start func_L08_003A3BD8 */
extern s16 *moby_group_member_lists[];
extern u8 *moby_array;
__asm__(".extern D_L08_001DF21C, 16");
extern s32 moby_group_last_index;

/* Sets the word at pvars +0x314 on every moby of this moby's group that has the same class. Does
   nothing for a moby without a group (+0x21 is 0xFF). */
void func_L08_003A3BD8(u8 *moby) {
    s16 *member_list;
    u8 *member;

    if (moby[0x21] == 0xFF) {
        return;
    }
    member_list = moby_group_member_lists[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= moby_group_last_index && member_list != 0 && (member_list[-1] >= 0 || member_list == moby_group_member_lists[moby[0x21]])) {
        member = moby_array + ((*(u16 *)member_list & 0x7FFF) << 8);
        if (member == 0) {
            break;
        }
        member_list++;
        if (*(s16 *)(member + 0xAA) == *(s16 *)(moby + 0xAA)) {
            *(s32 *)(*(u8 **)(member + 0x68) + 0x314) = 1;
        }
    }
}
/* localdecomp:end func_L08_003A3BD8 */
