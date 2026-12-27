#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"


/* declared by functions of L07_003CC2B0.c, which this file was cut from */
void blade_bot_set_state(void *, s32);
extern void blade_bot_set_state(void *, s32);
extern void blade_bot_set_state(void *, int);

/* localdecomp:start func_L07_003CDC80 */
extern f32 fast_atan2(f32, f32);
extern f32 rand_range(f32, f32);
extern void angle_approach(void *, void *, s32, f32, f32, f32, f32);
extern void blade_bot_start_approach(void *);
extern s32 blade_bot_pick_attack(void *, s32);
extern void attack_queue_leave(void *);
extern s32 blade_bot_try_dodge(void *);

/* Keeps facing the target during an attack and, when the animation ends, chains another attack,
   leaps away or returns to choosing. */
void blade_bot_attack_update(struct Moby *moby) {
    u8 *yaw = &moby->rotation.z;
    struct BladeBotVars *vars = moby->pvar;
    f32 heading;
    f32 roll;
    s32 attack;

    heading = fast_atan2(vars->target_info.position.x - moby->position.x,
                        vars->target_info.position.y - moby->position.y);
    angle_approach(yaw, &vars->walker.turn_speed, 0, heading,
                      vars->walker.turn_accel, vars->walker.turn_brake,
                      vars->walker.max_turn_speed);
    if (moby->anim_flags & 2) {
        vars->unk_407 = 0;
        if (moby->state == 0x10) {
            blade_bot_start_approach(moby);
            return;
        }
        attack = -1;
        vars->unk_405 = vars->unk_405 + 1;
        if (vars->unk_406 == 0) {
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
            vars->attack = attack;
            blade_bot_set_state(moby, attack + 0xC);
        }
    }
}
/* localdecomp:end func_L07_003CDC80 */
