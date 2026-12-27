#include "common.h"
#include "names/levels/level_03.h"
#include "pvars/starship_phoenix.h"
#include "structs/moby.h"
#include "vu0.h"


/* localdecomp:start func_L03_003B19B8 */
/* Sets the moby's forced look target to the position of 'b', or clears it when 'b' is 0. */
void crew_member3_set_look_target(struct Moby *moby, struct Moby *target) {
    struct CrewMember3SetLookTargetVars *pvars = moby->pvar;
    if (target == 0) {
        pvars->unk_124 = 0;
    } else {
        pvars->unk_124 = 1;
        *(vu0_q *)&pvars->unk_100 = *(vu0_q *)&target->position;
    }
}
/* localdecomp:end func_L03_003B19B8 */
