#include "common.h"
#include "names/us/levels/level_07.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003E10D8 */
extern s32 func_L07_00444CC8(struct Moby *, s32, s32);
extern void func_L07_00442528(struct Moby *, s32, s32);
extern void func_L07_0040CA00(void *, void *, f32);

/* If the moby is not already in state 4 and func_L07_00444CC8 finds a target, copies the target's
 * position into its vars, sets a 0x32 timer and full 0x30 byte, and switches to state 4. */
void hover_drone_check_damage_us(struct Moby *object) {
    struct HoverDroneVars *vars = object->pvar;
    s32 result;
    if (object->state != 4) {
        result = func_L07_00444CC8(object, -1, 0);
        if (result != 0) {
            func_L07_0040CA00(&vars->velocity2, (void *)(result + 0x10), 0.416666687f);
            vars->timer = 0x32;
            object->update_dist = 0xFF;
            func_L07_00442528(object, 4, -1);
        }
    }
}
/* localdecomp:end func_L07_003E10D8 */
