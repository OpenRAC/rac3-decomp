#include "common.h"
#include "names/levels/level_07.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"


/* declared by functions of L07_003CC2B0.c, which this file was cut from */
void blade_bot_set_state(void *, s32);

/* localdecomp:start func_L07_003CD6A8 */
extern struct DL07001DE6F4Sdata D_L07_001DE6F4_sdata[] __attribute__((section(".sdata")));
void blade_bot_circle_step(void *);
f32 moby_target_distance_xy(void *);
s32 attack_queue_join(void *);
s32 attack_queue_is_first(void *);
void blade_bot_set_state(void *, s32);

/* Circles toward the target and, once within the chosen attack's range, joins the group's queue
   and attacks when first. A positive margin starts the attack directly and makes the robot
   switch to state 9 if the target gets that much farther out; otherwise it goes through state 11
   first. */
void blade_bot_close_in(struct Moby *moby, f32 margin) {
    struct BladeBotVars *vars = moby->pvar;
    f32 distance;

    blade_bot_circle_step(moby);
    distance = moby_target_distance_xy(moby);
    if (0.0f < margin) {
        if (distance < D_L07_001DE6F4_sdata[vars->attack].unk_00) {
            if (vars->unk_418 == -1) {
                vars->unk_418 = attack_queue_join(moby);
            }
            if (attack_queue_is_first(moby)) {
                blade_bot_set_state(moby, vars->attack + 0xC);
            }
        } else if (margin + D_L07_001DE6F4_sdata[vars->attack].unk_00 < distance) {
            blade_bot_set_state(moby, 9);
        }
    } else {
        if (distance < D_L07_001DE6F4_sdata[vars->attack].unk_00) {
            if (vars->unk_418 == -1) {
                vars->unk_418 = attack_queue_join(moby);
            }
            if (attack_queue_is_first(moby)) {
                blade_bot_set_state(moby, 0xB);
            }
        }
    }
}
/* localdecomp:end func_L07_003CD6A8 */
