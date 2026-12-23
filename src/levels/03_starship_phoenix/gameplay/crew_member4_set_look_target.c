#include "common.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L03_003B2470 */
void moby_change_state(s32, s32, s32);
/* Gesture command: changes the moby to state 3. */
void crew_member4_gesture1(s32 moby) {
    moby_change_state(moby, 3, -1);
}
/* localdecomp:end func_L03_003B2470 */

/* localdecomp:start func_L03_003B2490 */
void moby_change_state(s32, s32, s32);
/* Gesture command: changes the moby to state 4. */
void crew_member4_gesture0(s32 moby) {
    moby_change_state(moby, 4, -1);
}
/* localdecomp:end func_L03_003B2490 */

/* localdecomp:start func_L03_003B24B0 */
void moby_change_state(s32, s32, s32);
/* Gesture command: changes the moby to state 2. */
void crew_member4_gesture3(s32 moby) {
    moby_change_state(moby, 2, -1);
}
/* localdecomp:end func_L03_003B24B0 */

/* localdecomp:start func_L03_003B24D0 */
void moby_change_state(s32, s32, s32);
/* Gesture command: changes the moby to state 5. */
void crew_member4_gesture2(s32 moby) {
    moby_change_state(moby, 5, -1);
}
/* localdecomp:end func_L03_003B24D0 */

/* localdecomp:start func_L03_003B24F0 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    char pad0[0x100];
    u128_t vec;
    char pad1[0x18];
    int flag;
} CrewMember4LookVars;
typedef struct {
    char pad0[0x68];
    CrewMember4LookVars *p;
} CrewMember4LookMoby;
typedef struct {
    char pad0[0x10];
    u128_t vec;
} CrewLookTargetView;
/* Sets the moby's look target to the position of 'src', or clears it when 'src' is 0. */
void crew_member4_set_look_target(CrewMember4LookMoby *moby, CrewLookTargetView *target) {
    CrewMember4LookVars *pvars = moby->p;
    if (target == 0) {
        pvars->flag = 0;
    } else {
        pvars->flag = 1;
        pvars->vec = target->vec;
    }
}
/* localdecomp:end func_L03_003B24F0 */
