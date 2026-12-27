#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
#include "structs/globals_moby.h"


/* localdecomp:start func_L07_003CD938 */
extern struct BladeBotAttackMaxRange blade_bot_attack_max_range[];
extern f32 moby_target_distance_xy(void *);
extern void blade_bot_set_state(void *, s32);

/* Picks how to approach for the chosen attack from how far beyond its maximum range the target
   is: walk, run or charge. */
void blade_bot_start_approach(struct Moby *moby) {
    struct BladeBotVars *vars;
    f32 excess;

    vars = moby->pvar;
    excess = moby_target_distance_xy(moby) - blade_bot_attack_max_range[vars->attack].unk_00;
    if (excess < 4.0f) {
        blade_bot_set_state(moby, 7);
        return;
    }
    if (excess < 8.0f) {
        blade_bot_set_state(moby, 8);
        return;
    }
    if (vars->unk_430 != 0) {
        blade_bot_set_state(moby, 0x10);
        return;
    }
    blade_bot_set_state(moby, 9);
}
/* localdecomp:end func_L07_003CD938 */

/* localdecomp:start func_L07_003CD9F8 */
extern struct BladeBotAttackMaxRange blade_bot_attack_min_range[1];
extern struct BladeBotAttackMaxRange D_L07_001DE6F4_sdata[] __attribute__((section(".sdata")));
extern s32 rand_int(s32, s32);

/* Picks a random attack (0 to 4) whose minimum range the target is beyond. With in_range nonzero
   it must also be within the maximum range and differ from the current attack. Returns -1 if
   none fits. */
s32 blade_bot_pick_attack(struct Moby *moby, s32 in_range) {
    struct BladeBotVars *vars = moby->pvar;
    u8 need_in_range = in_range;
    s32 tried = 0;
    s32 remaining = 5;
    s32 k;
    s32 attack;
    f32 distance;

    if (vars->unk_41C != 0) {
        tried = 0x10;
        remaining = 4;
    }
    distance = moby_target_distance_xy(moby);
    while (remaining > 0) {
        remaining--;
        attack = rand_int(0, remaining) & 0xFF;
        k = 0;
        while (k < 5) {
            if (attack < k) {
                k++;
                continue;
            }
            if ((tried >> k) & 1) {
                attack = (attack + 1) & 0xFF;
            }
            k++;
        }
        if (blade_bot_attack_min_range[attack].unk_00 <= distance) {
            if (need_in_range == 0) {
                return attack;
            }
            if (attack != vars->attack && distance <= D_L07_001DE6F4_sdata[attack].unk_00) {
                return attack;
            }
        }
        tried = (tried | (1 << attack)) & 0xFF;
    }
    return -1;
}
/* localdecomp:end func_L07_003CD9F8 */
