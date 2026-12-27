#include "common.h"
#include "names/levels/data_03.h"
#include "names/levels/level_03.h"
#include "names/levels/single/d_l03_001df99c.h"
#include "structs/gameplay_types.h"
#include "structs/moby.h"
#include "structs/starship_phoenix_records.h"

/* localdecomp:start func_L03_0032DA08 */
extern u8 *challenge_enemy_record(struct Moby *a0);
extern u16 *moby_group_member_lists[];
extern u8 *moby_array;
__asm__(".extern D_L03_001DF99C, 16");
extern s32 moby_group_last_index;

/* Removes an enemy from the attack order, moving every later token holder of its class and group
   up one place. */
void enemy_group_attack_order_release(struct Moby *moby) {
    ChallengeEnemyRecord *block;
    struct Moby *other;
    u16 *member;
    s32 order;

    block = challenge_enemy_record(moby);
    order = block->attack_order;
    if (order == -1) return;
    member = moby_group_member_lists[moby->group];
    while (moby->group != 0xFF && moby->group <= moby_group_last_index && member != 0 &&
           ((s16)member[-1] >= 0 || member == moby_group_member_lists[moby->group])) {
        other = moby_array + ((*member & 0x7FFF) << 8);
        if (other == 0) break;
        if (other != moby && other->oclass == moby->oclass && other->state != 1) {
            ChallengeEnemyRecord *other_block = challenge_enemy_record(other);
            if (other_block->token_state == 1) {
                s16 other_order = other_block->attack_order;
                if (other_order != -1 && other_order >= order) other_block->attack_order = other_block->attack_order - 1;
            }
        }
        member++;
    }
    block->attack_order = -1;
}
/* localdecomp:end func_L03_0032DA08 */
