#include "common.h"
#include "names/levels/level_07.h"
#include "names/variants/levels/07_annihilation_nation/gameplay/arena_group_attack_order_release.h"
#include "structs/moby.h"
#include "structs/annihilation_nation_records.h"

/* localdecomp:start func_L07_00334588 */
extern u16 *annihilation_group_members[];
extern u8 *annihilation_moby_base;
__asm__(".extern D_L07_001DF41C, 16");
extern s32 annihilation_last_group_id;
__asm__(".extern D_001DF458_sda, 4");

extern u8 *enemy_group_block(struct Moby *);

/* Removes an enemy from the attack order, moving every later token holder of its class and group
   up one place. */
void arena_group_attack_order_release(struct Moby *moby) {
    struct ArenaGroupAttackOrderReleaseBlock *block = enemy_group_block(moby);
    s16 order = block->unk_0C;
    u16 *member;
    struct Moby *other;
    struct ArenaGroupAttackOrderReleaseBlock *other_block;
    s16 other_order;

    if (order == -1) return;
    member = annihilation_group_members[moby->group];
    while (moby->group != 0xFF && moby->group <= annihilation_last_group_id && member != 0 &&
           ((s16)member[-1] >= 0 || member == annihilation_group_members[moby->group])) {
        other = annihilation_moby_base + ((*member & 0x7FFF) << 8);
        if (other == 0) break;
        if (other != moby && other->oclass == moby->oclass && other->state != 1) {
            other_block = enemy_group_block(other);
            if (other_block->unk_1C == 1) {
                other_order = other_block->unk_0C;
                if (other_order != -1 && other_order >= order) {
                    other_block->unk_0C = other_block->unk_0C - 1;
                }
            }
        }
        member++;
    }
    block->unk_0C = -1;
}
/* localdecomp:end func_L07_00334588 */
