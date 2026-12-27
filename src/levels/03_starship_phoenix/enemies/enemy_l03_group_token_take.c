#include "common.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001df99c.h"
#include "names/variants/levels/03_starship_phoenix/enemies/enemy_l03_group_token_take.h"
#include "structs/gameplay_types.h"
#include "structs/moby.h"
#include "structs/starship_phoenix_records.h"


typedef struct EnemyGroupTokenVars {
    u8 pad[0xB4];
    s32 cnt[16];
} EnemyGroupTokenVars;


/* localdecomp:start func_L03_0032D598 */
void *challenge_enemy_record();

/* Gives an enemy an attack token from its group's count. Returns 1 if it holds one (or is in
   token state 3), 0 if the controller is missing or none is left. */
s32 enemy_l03_group_token_take(struct Moby *controller, ChallengeEnemyRecord *member) {
    EnemyGroupTokenVars *vars;
    s32 group;

    member = challenge_enemy_record(member);
    if (member->token_state == 1 || member->token_state == 3) {
        return 1;
    }
    if (controller != 0) {
        if (controller->oclass == 0x1936) {
            vars = controller->pvar;
            group = member->type;
            if (vars->cnt[group] > 0) {
                goto body;
            }
        }
    }
    return 0;
body:
    member->token_state = 1;
    {
        s32 group_id = member->type;
        vars->cnt[group_id] = vars->cnt[group_id] - 1;
    }
    return 1;
}
/* localdecomp:end func_L03_0032D598 */

/* localdecomp:start func_L03_0032D640 */

void *challenge_enemy_record();

/* Clears an enemy's token state, returning its token to the group count if it held one. */
void enemy_group_token_give_back(struct Moby *controller, void *member) {
    ChallengeEnemyRecord *block;
    if (controller != 0) {
        if (controller->oclass == 0x1936) {
            block = challenge_enemy_record(member);
            if (block->token_state != 1) {
                block->token_state = 0;
            } else {
                EnemyGroupTokenVars *vars = controller->pvar;
                vars->cnt[block->type]++;
                block->token_state = 0;
            }
        }
    }
}
/* localdecomp:end func_L03_0032D640 */

/* localdecomp:start func_L03_0032D6B8 */
extern int moby_group_member_lists_0032D6B8[];
extern char *moby_array_0032D6B8;
__asm__(".extern D_L03_001DF99C_0032D6B8, 16");
extern int moby_group_last_index_sda;
__asm__(".extern D_001DF9D8_sda, 4");
ChallengeEnemyRecord *challenge_enemy_record_func_L03_0032D6B8();
f32 angle_to_positive(f32 a);
f32 fast_atan2(f32 a, f32 b);
f32 angle_add(f32 a, f32 b);

/* Sets the angle an enemy should take around its target. If other group members of its class
   share that target and token state, the angle moves to the middle of the gap between the
   nearest neighbors; otherwise it stays at the current bearing. */
void enemy_group_spread_angle(struct Moby *moby) {
    ChallengeEnemyRecord *block;
    ChallengeEnemyRecord *other_block;
    struct Moby *other;
    short *member;
    f32 gap_one_way, gap_other_way, bearing, difference, turn_one_way, turn_other_way;
    block = challenge_enemy_record_func_L03_0032D6B8(moby);
    gap_one_way = 100.0f;
    gap_other_way = gap_one_way;
    if (block->target != 0) {
        block->bearing = fast_atan2(moby->position.x - block->target->position.x, moby->position.y - block->target->position.y);
        bearing = angle_to_positive(block->bearing);
        if (moby->group == 0xFF) {
            goto same;
        }
        member = (short *)moby_group_member_lists_0032D6B8[moby->group];
        for (; moby->group != 0xFF && moby_group_last_index_sda >= moby->group && member != 0 &&
               (member[-1] >= 0 || member == (short *)moby_group_member_lists_0032D6B8[moby->group]); member++) {
            other = (struct Moby *)(moby_array_0032D6B8 + ((*(unsigned short *)member & 0x7FFF) << 8));
            if (other == 0) break;
            if (other == moby) continue;
            if (other->oclass != moby->oclass) continue;
            other_block = challenge_enemy_record_func_L03_0032D6B8(other);
            if (block->target != other_block->target) continue;
            if (block->token_state != other_block->token_state) continue;
            difference = bearing - angle_to_positive(other_block->bearing);
            turn_one_way = angle_to_positive(difference);
            turn_other_way = angle_to_positive(-difference);
            if (turn_one_way < gap_one_way) gap_one_way = turn_one_way;
            if (turn_other_way < gap_other_way) gap_other_way = turn_other_way;
        }
        if (10.0f < gap_one_way) goto same;
        block->spread_angle = angle_add(block->bearing, (gap_other_way - gap_one_way) * 0.5f);
        return;
same:
        block->spread_angle = block->bearing;
    }
}
/* localdecomp:end func_L03_0032D6B8 */

/* localdecomp:start func_L03_0032D8C0 */
extern u16 *moby_group_member_lists[];
extern u8 *moby_array;
__asm__(".extern D_L03_001DF99C, 16");
extern s32 moby_group_last_index;

/* Returns the enemy's place in the attack order: -1 in token states 2 and 3, its existing place
   if it has one, else one more than the highest among its class's token holders in the group. */
s32 enemy_group_attack_order_next(struct Moby *moby) {
    s32 highest;
    u16 *member;
    struct Moby *other;
    ChallengeEnemyRecord *block;

    block = challenge_enemy_record(moby);
    if ((u8)(block->token_state - 2) < 2) return -1;
    if (block->attack_order != -1) return block->attack_order;
    highest = -1;
    member = moby_group_member_lists[moby->group];
    while (moby->group != 0xFF && moby->group <= moby_group_last_index && member != 0 &&
           ((s16)member[-1] >= 0 || member == moby_group_member_lists[moby->group])) {
        other = moby_array + ((*member & 0x7FFF) << 8);
        if (other == 0) break;
        if (other != moby && other->oclass == moby->oclass && other->state != 1) {
            block = challenge_enemy_record(other);
            if (block->token_state == 1) {
                s16 order = block->attack_order;
                if (highest < order) highest = order;
            }
        }
        member++;
    }
    return highest + 1;
}
/* localdecomp:end func_L03_0032D8C0 */
