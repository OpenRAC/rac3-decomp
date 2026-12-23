#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"

typedef struct {
    f32 f0;
    s32 f4;
} BladeBotAttackRange;

/* declared by functions of L07_003CC2B0.c, which this file was cut from */
void blade_bot_set_state(void *, s32);
extern void blade_bot_set_state(void *, s32);
extern void blade_bot_set_state(void *, int);

/* localdecomp:start func_L07_003CDC80 */
extern f32 fast_atan2(f32, f32);
extern f32 rand_range(f32, f32);
extern void angle_approach(void *, void *, s32, f32, f32, f32, f32);
extern void blade_bot_set_state(void *, s32);
extern void blade_bot_start_approach(void *);
extern s32 blade_bot_pick_attack(void *, s32);
extern void attack_queue_leave(void *);
extern s32 blade_bot_try_dodge(void *);

/* Keeps facing the target during an attack and, when the animation ends, chains another attack,
   leaps away or returns to choosing. */
void blade_bot_attack_update(u8 *moby) {
    u8 *yaw = moby + 0xF8;
    u8 *vars = *(u8 **)(moby + 0x68);
    f32 heading;
    f32 roll;
    s32 attack;

    heading = fast_atan2(*(f32 *)(vars + 0x130) - *(f32 *)(moby + 0x10),
                        *(f32 *)(vars + 0x134) - *(f32 *)(moby + 0x14));
    angle_approach(yaw, vars + 0x204, 0, heading,
                      *(f32 *)(vars + 0x164), *(f32 *)(vars + 0x168),
                      *(f32 *)(vars + 0x16C));
    if (moby[0x60] & 2) {
        vars[0x407] = 0;
        if (moby[0x20] == 0x10) {
            blade_bot_start_approach(moby);
            return;
        }
        attack = -1;
        vars[0x405] = vars[0x405] + 1;
        if (vars[0x406] == 0) {
            roll = rand_range(0.0f, 1.0f);
            if (roll < 0.7f) {
                attack = blade_bot_pick_attack(moby, 1);
            }
        }
        if (attack == -1) {
            attack_queue_leave(moby);
            if (blade_bot_try_dodge(moby) == 0) {
                blade_bot_set_state(moby, 6);
            }
        } else {
            vars[0x404] = attack;
            blade_bot_set_state(moby, attack + 0xC);
        }
    }
}
/* localdecomp:end func_L07_003CDC80 */
