#include "common.h"
#include "names/levels/shared.h"
#include "pvars/shared_moby.h"
#include "structs/moby.h"

/* localdecomp:start func_L40_004167D0 */
/*
 * One-shot flag: when pVar byte +0x14C is 0, clears the short, sets the byte to 1 and returns 1;
 * later calls return 0.
 * @return 1 the first time.
 */
s32 moby_trigger_once(struct Moby *moby) {
    struct MobyTriggerOnceVars *vars = moby->pvar;
    if (vars->unk_14C == 0) {
        vars->unk_14E = 0;
        vars->unk_14C = 1;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L40_004167D0 */
