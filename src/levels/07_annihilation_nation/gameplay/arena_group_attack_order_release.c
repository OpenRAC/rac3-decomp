#include "common.h"
#include "names/levels/level_07.h"
#include "names/variants/levels/07_annihilation_nation/gameplay/arena_group_attack_order_release.h"

/* localdecomp:start func_L07_00334588 */
extern u16 *annihilation_group_members[];
extern u8 *annihilation_moby_base;
__asm__(".extern D_L07_001DF41C, 16");
extern s32 annihilation_last_group_id;
__asm__(".extern D_001DF458_sda, 4");

extern u8 *enemy_group_block(u8 *);

/* Removes an enemy from the attack order, moving every later token holder of its class and group
   up one place. */
void arena_group_attack_order_release(u8 *moby) {
    u8 *block = enemy_group_block(moby);
    s16 order = *(s16 *)(block + 0xC);
    u16 *member;
    u8 *other;
    u8 *other_block;
    s16 other_order;

    if (order == -1) return;
    member = annihilation_group_members[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= annihilation_last_group_id && member != 0 &&
           ((s16)member[-1] >= 0 || member == annihilation_group_members[moby[0x21]])) {
        other = annihilation_moby_base + ((*member & 0x7FFF) << 8);
        if (other == 0) break;
        if (other != moby && *(s16 *)(other + 0xAA) == *(s16 *)(moby + 0xAA) && other[0x20] != 1) {
            other_block = enemy_group_block(other);
            if (other_block[0x1C] == 1) {
                other_order = *(s16 *)(other_block + 0xC);
                if (other_order != -1 && other_order >= order) {
                    *(u16 *)(other_block + 0xC) = *(u16 *)(other_block + 0xC) - 1;
                }
            }
        }
        member++;
    }
    *(s16 *)(block + 0xC) = -1;
}
/* localdecomp:end func_L07_00334588 */
