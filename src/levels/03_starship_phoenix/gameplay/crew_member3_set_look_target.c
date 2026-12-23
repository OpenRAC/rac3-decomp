#include "common.h"
#include "names/levels/level_03.h"

/* localdecomp:start func_L03_003B19B8 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct { char pad[0x100]; u128_t v; int pad2[5]; int f; } CrewMember3LookVars;
/* Sets the moby's forced look target to the position of 'b', or clears it when 'b' is 0. */
void crew_member3_set_look_target(void *moby, void *target) {
    CrewMember3LookVars *pvars = *(CrewMember3LookVars **)((char *)moby + 0x68);
    if (target == 0) {
        pvars->f = 0;
    } else {
        pvars->f = 1;
        pvars->v = *(u128_t *)((char *)target + 0x10);
    }
}
/* localdecomp:end func_L03_003B19B8 */
