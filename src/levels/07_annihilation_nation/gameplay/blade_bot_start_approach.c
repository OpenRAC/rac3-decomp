#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"

typedef struct {
    f32 f0;
    s32 f4;
} BladeBotAttackRange;

/* localdecomp:start func_L07_003CD938 */
extern BladeBotAttackRange blade_bot_attack_max_range[];
extern f32 moby_target_distance_xy(void *);
extern void blade_bot_set_state(void *, s32);

/* Picks how to approach for the chosen attack from how far beyond its maximum range the target
   is: walk, run or charge. */
void blade_bot_start_approach(void *moby) {
    void *vars;
    f32 excess;

    vars = *(void **)((u8 *)moby + 0x68);
    excess = moby_target_distance_xy(moby) - blade_bot_attack_max_range[*(u8 *)((u8 *)vars + 0x404)].f0;
    if (excess < 4.0f) {
        blade_bot_set_state(moby, 7);
        return;
    }
    if (excess < 8.0f) {
        blade_bot_set_state(moby, 8);
        return;
    }
    if (*(u8 *)((u8 *)vars + 0x430) != 0) {
        blade_bot_set_state(moby, 0x10);
        return;
    }
    blade_bot_set_state(moby, 9);
}
/* localdecomp:end func_L07_003CD938 */

/* localdecomp:start func_L07_003CD9F8 */
extern BladeBotAttackRange blade_bot_attack_min_range[1];
extern BladeBotAttackRange D_L07_001DE6F4_sdata[] __attribute__((section(".sdata")));
extern f32 moby_target_distance_xy(void *);
extern s32 rand_int(s32, s32);

/* Picks a random attack (0 to 4) whose minimum range the target is beyond. With in_range nonzero
   it must also be within the maximum range and differ from the current attack. Returns -1 if
   none fits. */
s32 blade_bot_pick_attack(void *moby, s32 in_range) {
    u8 *vars = *(u8 **)((u8 *)moby + 0x68);
    u8 need_in_range = in_range;
    s32 tried = 0;
    s32 remaining = 5;
    s32 k;
    s32 attack;
    f32 distance;

    if (vars[0x41C] != 0) {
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
        if (blade_bot_attack_min_range[attack].f0 <= distance) {
            if (need_in_range == 0) {
                return attack;
            }
            if (attack != vars[0x404] && distance <= D_L07_001DE6F4_sdata[attack].f0) {
                return attack;
            }
        }
        tried = (tried | (1 << attack)) & 0xFF;
    }
    return -1;
}
/* localdecomp:end func_L07_003CD9F8 */
