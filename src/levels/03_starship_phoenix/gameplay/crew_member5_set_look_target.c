#include "common.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"

/* declared by functions of L03_003B2828.c, which this file was cut from */
void moby_change_state(s32, s32, s32);
typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L03_003B2B88 */
void moby_change_state(s32, s32, s32);
/* Gesture command: changes the moby to state 4. */
void crew_member5_gesture1(s32 moby) {
    moby_change_state(moby, 4, -1);
}
/* localdecomp:end func_L03_003B2B88 */

/* localdecomp:start func_L03_003B2BA8 */
void moby_change_state(s32, s32, s32);
/* Gesture command: changes the moby to state 3. */
void crew_member5_gesture0(s32 moby) {
    moby_change_state(moby, 3, -1);
}
/* localdecomp:end func_L03_003B2BA8 */

/* localdecomp:start func_L03_003B2BC8 */
void moby_change_state(s32, s32, s32);
/* Gesture command: changes the moby to state 2. */
void crew_member5_gesture3(s32 moby) {
    moby_change_state(moby, 2, -1);
}
/* localdecomp:end func_L03_003B2BC8 */

/* localdecomp:start func_L03_003B2BE8 */
void moby_change_state(s32, s32, s32);
/* Gesture command: changes the moby to state 5. */
void crew_member5_gesture2(s32 moby) {
    moby_change_state(moby, 5, -1);
}
/* localdecomp:end func_L03_003B2BE8 */

/* localdecomp:start func_L03_003B2C08 */
typedef struct { char pad[0x100]; u128_t v; char pad2[0x14]; int flag; } CrewMember5LookVars;
typedef struct { char pad[0x68]; CrewMember5LookVars *p; } CrewMember5LookMoby;
/* Sets the moby's look target to the position of 'src', or clears it when 'src' is 0. */
void crew_member5_set_look_target(CrewMember5LookMoby *moby, u128_t *target) {
    CrewMember5LookVars *pvars = moby->p;
    if (target == 0) { pvars->flag = 0; return; }
    pvars->flag = 1;
    pvars->v = target[1];
}
/* localdecomp:end func_L03_003B2C08 */
