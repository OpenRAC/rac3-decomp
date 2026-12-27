#include "common.h"
#include "names/us/levels/level_07.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003B6F80 */
extern void func_L07_0044BF10(void *, void *, s32, f32, f32);

/* Clamps the angle at offset 0x218 of the moby's data to +-1.396 radians (80 degrees), then calls
 * func_L07_0044BF10 on the block at offset 0x1B0. */
void arena_boss_drive_joints_us(struct Moby *object) {
    struct ArenaBossVars *vars = object->pvar;
    if (vars->layer.target.z > 1.3962634f) {
        vars->layer.target.z = 1.3962634f;
    } else if (vars->layer.target.z < -1.3962634f) {
        vars->layer.target.z = -1.3962634f;
    }
    func_L07_0044BF10(object, &vars->layer, 1, 0.03f, 0.3f);
}
/* localdecomp:end func_L07_003B6F80 */
