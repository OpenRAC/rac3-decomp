#include "common.h"
#include "names/us/levels/level_09.h"
#include "pvars/tyhrranosis.h"
#include "structs/moby.h"

/* localdecomp:start func_L09_003E75A0 */
extern void func_L09_0045B510(s32, s32, s32);

/* Stores value (or 0x96 when value is -1) at offset 0x70 of the moby's vars, then calls
 * func_L09_0045B510 on it with 2 and -1. */
void collapsing_platform_trigger_us(struct Moby *object, s32 value) {
    struct CollapsingPlatformVars *vars = object->pvar;
    if (value != -1) {
        vars->delay = value;
    } else {
        vars->delay = 0x96;
    }
    func_L09_0045B510((s32)object, 2, -1);
}
/* localdecomp:end func_L09_003E75A0 */
