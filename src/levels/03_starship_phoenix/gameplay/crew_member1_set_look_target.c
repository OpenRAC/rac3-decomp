#include "common.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L03_003B1DF0 */
void moby_change_state(s32, s32, s32);
/* Gesture command: changes the moby to state 5. */
void crew_member1_gesture2(s32 moby) {
    moby_change_state(moby, 5, -1);
}
/* localdecomp:end func_L03_003B1DF0 */

/* localdecomp:start func_L03_003B1E10 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct { char pad[0x270]; u128_t v; char pad2[0x294-0x280]; s32 flag; } CrewMember1LookVars;
typedef struct { char pad[0x68]; CrewMember1LookVars *p; } CrewMember1LookMoby;
/* Sets the moby's look target (pvars+0x270) to the position of 'src', or clears it when 'src' is
   0. */
void crew_member1_set_look_target(CrewMember1LookMoby *moby, u128_t *target) {
    CrewMember1LookVars *pvars = moby->p;
    if (target == 0) {
        pvars->flag = 0;
    } else {
        pvars->flag = 1;
        pvars->v = target[1];
    }
}
/* localdecomp:end func_L03_003B1E10 */
