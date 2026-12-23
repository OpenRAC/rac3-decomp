#include "common.h"
#include "names/us/levels/level_20.h"

typedef struct {
    u8 pad0[0x394];
    s32 state;
    u8 pad398[0x3F4 - 0x398];
    s16 mode;
} SoldierBotL20AnimVars;

typedef struct {
    u8 pad0[0x68];
    SoldierBotL20AnimVars *vars;
} ShapeGroupTable;

/* localdecomp:start func_L20_003F93A0 */
extern s32 soldier_bot_l20_in_thruster_anim(void *);
extern void func_L20_003FCB98(void *, s32, s32, s32);

/* Does nothing when `soldier_bot_l20_in_thruster_anim` returns non-zero, else starts func_L20_003FCB98 with 5, 4 or
 * 6 depending on the moby's mode and state. */
void soldier_bot_l20_start_idle_anim_us(ShapeGroupTable *object) {
    SoldierBotL20AnimVars *vars = object->vars;
    if (soldier_bot_l20_in_thruster_anim(object) != 0) {
        return;
    }
    if (vars->mode != 0) {
        if (vars->state != 0) {
            func_L20_003FCB98(object, 5, 0, 10);
        } else {
            func_L20_003FCB98(object, 4, 0, 10);
        }
    } else {
        func_L20_003FCB98(object, 6, 0, 10);
    }
}
/* localdecomp:end func_L20_003F93A0 */
