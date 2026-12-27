#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "structs/annihilation_nation_records.h"
#include "structs/moby.h"

typedef struct {
    f32 unk_00;
    s16 unk_04;
    u8 unk_06;
    u8 unk_07;
    u8 unk_08;
    u8 unk_09;
    u8 unk_0A[0x2E];
    s16 unk_38;
} R_00334740;

/* localdecomp:start func_L07_003346D8 */
extern struct ArenaGroupMayRecord *enemy_group_block();
extern s32 arena_group_attack_limits[2];
/* Returns whether an enemy may attack now: always if its group has no limit or in token states 2
   and 3, else only if its place in the attack order is below the limit. */
s32 arena_group_may_attack(struct Moby *moby) {
    struct ArenaGroupMayRecord *block = enemy_group_block(moby);
    s32 limit = arena_group_attack_limits[block->unk_1D];
    s32 order;
    if (limit == -1) {
        return 1;
    }
    if ((u8)(block->unk_1C - 2) < 2) {
        return 1;
    }
    order = block->order;
    if (order == -1) {
        return 0;
    }
    return order < limit;
}
/* localdecomp:end func_L07_003346D8 */

/* localdecomp:start func_L07_00334740 */
extern R_00334740 *moby_damage_record(struct Moby *);
extern R_00334740 *moby_reaction_vars(struct Moby *);
extern struct ArenaGroupMayRecord *enemy_group_block(struct Moby *);
extern void moby_sounds_stop(struct Moby *, s32);
extern void moby_sound_slots_release(struct Moby *);
extern void enemy_group_attack_order_release(struct Moby *);
extern void arena_group_token_give_back(s32, struct Moby *);

/* Takes a pooled arena enemy out of play ready for reuse: refills its health, clears its target
   data, collision and sounds, hides it and gives up its attack order place and token. */
void arena_enemy_deactivate(struct Moby *moby) {
    R_00334740 *damage;
    R_00334740 *target;
    void *block;

    moby->unk_7F = 0;
    damage = moby_damage_record(moby);
    damage->unk_00 = (f32)damage->unk_04;
    target = moby_reaction_vars(moby);
    if (target != 0) {
        target->unk_38 = 0;
        target->unk_07 = 0;
        target->unk_09 = 0;
        target->unk_08 = 0;
    }
    block = enemy_group_block(moby);
    moby->hit = 0xFF;
    moby->collision = 0;
    moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
    moby_sounds_stop(moby, 1);
    moby->mode_flags = moby->mode_flags | 6;
    moby_sound_slots_release(moby);
    enemy_group_attack_order_release(moby);
    arena_group_token_give_back(*(s32 *)block, moby);
}
/* localdecomp:end func_L07_00334740 */

/* localdecomp:start func_L07_00334800 */
#include "vu0.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0xA8];
    /* 0xA8 */ u8 unk_A8;
} ArenaChallengeResultVars;


/* Brings a pooled arena enemy into play: clears its hit flags, restores its class collision,
   clears the hiding mode flags and zeroes its angles. */
void arena_enemy_activate(struct Moby *moby) {
    struct ArenaEnemyActivateDamage *damage = (struct ArenaEnemyActivateDamage *)moby_damage_record(moby);

    damage->unk_2E = 0;
    damage->unk_30 = 0;
    damage->unk_2F = 0;
    if (damage->unk_0E != 3) {
        damage->unk_0E = 1;
    }
    moby->mode_flags &= 0xBFB8;
    moby->collision = moby->pclass->collision;
    qzero(&moby->rotation);
}
/* localdecomp:end func_L07_00334800 */

/* localdecomp:start func_L07_00334868 */
/* Returns the challenge result byte from the controller's pvars: 4 while running, 0 won,
   otherwise why it failed. */
u8 arena_challenge_result(struct Moby *controller) {
    return (((ArenaChallengeResultVars *)controller->pvar)->unk_A8);
}
/* localdecomp:end func_L07_00334868 */

/* localdecomp:start func_L07_00334878 */
typedef struct ArenaChallengeRules {
    u8 damage_allowed;
    u8 unk_01;
    u8 health_drain;
    u8 weapon_roulette;
    s32 time_limit;
    s32 weapon;
} ArenaChallengeRules;

extern s32 arena_objective_get(s32, s32);

/* Gives the three rule icons of a challenge (0 for an empty one); all three are 0xEC5B when the
   rules differ by round. */
void arena_challenge_rule_icons(s32 challenge, s32 *icon_a, s32 *icon_b, s32 *icon_c) {
    ArenaChallengeRules *objective = (ArenaChallengeRules *)arena_objective_get(challenge, -1);

    if (objective != 0) {
        *icon_a = objective->unk_01 != 0 ? 0xEC54 : 0;
        *icon_b = objective->damage_allowed == 0 ? 0xEC56 : (objective->health_drain != 0 ? 0xEC57 : (objective->time_limit == -1 ? 0 : 0xEC5A));
        *icon_c = objective->weapon != -1 ? 0xEC58 : (objective->weapon_roulette != 0 ? 0xEC59 : 0);
    } else {
        *icon_a = *icon_b = *icon_c = 0xEC5B;
    }
}
/* localdecomp:end func_L07_00334878 */
