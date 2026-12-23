#include "common.h"
#include "names/levels/level_07.h"

typedef struct {
    f32 f0;
    s32 f4;
} BladeBotAttackRange;

/* declared by functions of L07_003CC2B0.c, which this file was cut from */
void blade_bot_set_state(void *, s32);
extern void blade_bot_set_state(void *, s32);
extern void blade_bot_set_state(void *, int);

/* localdecomp:start func_L07_003CDDC0 */
void blade_bot_start_taunt(void *);
void blade_bot_set_state(void *, s32);

/* When a leaping move's animation ends, taunts if a hit was landed, otherwise returns to state
   6. */
void blade_bot_dodge_end(void *moby) {
    void *vars;

    vars = *(void **)((u8 *)moby + 0x68);
    if (*(u8 *)((u8 *)moby + 0x60) & 0x2) {
        if (*(u8 *)((u8 *)vars + 0x406) != 0) {
            blade_bot_start_taunt(moby);
            *(u8 *)((u8 *)vars + 0x406) = 0;
        } else {
            blade_bot_set_state(moby, 0x6);
        }
    }
}
/* localdecomp:end func_L07_003CDDC0 */

/* localdecomp:start func_L07_003CDE10 */
extern void blade_bot_set_state(void *, int);
/* When the animation ends, turns the blade trail off and returns to state 6. */
void blade_bot_taunt_end(char *moby)
{
    char *vars = *(char **)(moby + 0x68);
    if (moby[0x60] & 2) {
        vars[0x407] = 0;
        blade_bot_set_state(moby, 6);
    }
}
/* localdecomp:end func_L07_003CDE10 */
