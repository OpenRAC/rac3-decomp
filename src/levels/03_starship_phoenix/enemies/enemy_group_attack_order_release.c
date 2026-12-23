#include "common.h"
#include "names/levels/data_03.h"
#include "names/levels/level_03.h"
#include "names/levels/single/d_l03_001df99c.h"

/* localdecomp:start func_L03_0032DA08 */
extern u8 *challenge_enemy_record(u8 *a0);
extern u16 *moby_group_member_lists[];
extern u8 *moby_array;
__asm__(".extern D_L03_001DF99C, 16");
extern s32 moby_group_last_index;

/* Removes an enemy from the attack order, moving every later token holder of its class and group
   up one place. */
void enemy_group_attack_order_release(u8 *moby) {
    u8 *block;
    u8 *other;
    u16 *member;
    s32 order;

    block = challenge_enemy_record(moby);
    order = *(s16 *)(block + 0x1A);
    if (order == -1) return;
    member = moby_group_member_lists[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= moby_group_last_index && member != 0 &&
           ((s16)member[-1] >= 0 || member == moby_group_member_lists[moby[0x21]])) {
        other = moby_array + ((*member & 0x7FFF) << 8);
        if (other == 0) break;
        if (other != moby && *(s16 *)(other + 0xAA) == *(s16 *)(moby + 0xAA) && other[0x20] != 1) {
            u8 *other_block = challenge_enemy_record(other);
            if (other_block[0x1C] == 1) {
                s16 other_order = *(s16 *)(other_block + 0x1A);
                if (other_order != -1 && other_order >= order) *(s16 *)(other_block + 0x1A) = *(u16 *)(other_block + 0x1A) - 1;
            }
        }
        member++;
    }
    *(s16 *)(block + 0x1A) = -1;
}
/* localdecomp:end func_L03_0032DA08 */
