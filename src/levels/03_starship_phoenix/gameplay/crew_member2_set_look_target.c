#include "common.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L03_003B2828 */
void moby_change_state(s32, s32, s32);
/* Gesture command: changes the moby to state 5. */
void crew_member2_gesture1(s32 moby) {
    moby_change_state(moby, 5, -1);
}
/* localdecomp:end func_L03_003B2828 */

/* localdecomp:start func_L03_003B2848 */
void moby_change_state(s32, s32, s32);
/* Gesture command: changes the moby to state 4. */
void crew_member2_gesture0(s32 moby) {
    moby_change_state(moby, 4, -1);
}
/* localdecomp:end func_L03_003B2848 */

/* localdecomp:start func_L03_003B2868 */
void moby_change_state(s32, s32, s32);
/* Gesture command: changes the moby to state 3. */
void crew_member2_gesture3(s32 moby) {
    moby_change_state(moby, 3, -1);
}
/* localdecomp:end func_L03_003B2868 */

/* localdecomp:start func_L03_003B2888 */
void moby_change_state(s32, s32, s32);
/* Gesture command: changes the moby to state 6. */
void crew_member2_gesture2(s32 moby) {
    moby_change_state(moby, 6, -1);
}
/* localdecomp:end func_L03_003B2888 */

/* localdecomp:start func_L03_003B28A8 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct { char pad[0x100]; u128_t v; char pad2[0x14]; int flag; } CrewMember2LookVars;
typedef struct { char pad[0x68]; CrewMember2LookVars *p; } CrewMember2LookMoby;
/* Sets the moby's look target to the position of 'src', or clears it when 'src' is 0. */
void crew_member2_set_look_target(CrewMember2LookMoby *moby, u128_t *target) {
    CrewMember2LookVars *pvars = moby->p;
    if (target == 0) { pvars->flag = 0; return; }
    pvars->flag = 1;
    pvars->v = target[1];
}
/* localdecomp:end func_L03_003B28A8 */







