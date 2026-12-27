#include "common.h"
#include "names/levels/level_07.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"


/* declared by functions of L07_003CC2B0.c, which this file was cut from */
void blade_bot_set_state(void *, s32);
extern void blade_bot_set_state(void *, s32);
extern void blade_bot_set_state(void *, int);

/* localdecomp:start func_L07_003CDDC0 */
void blade_bot_start_taunt(void *);
void blade_bot_set_state(void *, s32);

/* When a leaping move's animation ends, taunts if a hit was landed, otherwise returns to state
   6. */
void blade_bot_dodge_end(struct Moby *moby) {
    struct BladeBotVars *vars;

    vars = moby->pvar;
    if (moby->anim_flags & 0x2) {
        if (vars->unk_406 != 0) {
            blade_bot_start_taunt(moby);
            vars->unk_406 = 0;
        } else {
            blade_bot_set_state(moby, 0x6);
        }
    }
}
/* localdecomp:end func_L07_003CDDC0 */

/* localdecomp:start func_L07_003CDE10 */
/* When the animation ends, turns the blade trail off and returns to state 6. */
void blade_bot_taunt_end(struct Moby *moby)
{
    struct BladeBotVars *vars = moby->pvar;
    if (moby->anim_flags & 2) {
        vars->unk_407 = 0;
        blade_bot_set_state(moby, 6);
    }
}
/* localdecomp:end func_L07_003CDE10 */
