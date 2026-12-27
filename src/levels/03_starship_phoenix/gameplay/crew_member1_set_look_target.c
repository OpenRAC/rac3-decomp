#include "common.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L03_003B1DF0 */
void moby_change_state(s32, s32, s32);
/* Gesture command: changes the moby to state 5. */
void crew_member1_gesture2(s32 moby) {
    moby_change_state(moby, 5, -1);
}
/* localdecomp:end func_L03_003B1DF0 */

/* localdecomp:start func_L03_003B1E10 */
typedef struct {
    /* 0x000 */ char pad[0x270];
    /* 0x270 */ vu0_q v;
    /* 0x280 */ char pad2[0x294-0x280];
    /* 0x294 */ s32 flag;
} CrewMember1LookVars;
/* Sets the moby's look target (pvars+0x270) to the position of 'src', or clears it when 'src' is
   0. */
void crew_member1_set_look_target(struct Moby *moby, vu0_q *target) {
    CrewMember1LookVars *pvars = *(CrewMember1LookVars **)&moby->pvar;
    if (target == 0) {
        pvars->flag = 0;
    } else {
        pvars->flag = 1;
        pvars->v = target[1];
    }
}
/* localdecomp:end func_L03_003B1E10 */
