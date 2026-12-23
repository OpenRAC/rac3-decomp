#include "common.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L03_003B1D90 */
void moby_change_state(s32, s32, s32);
/* Gesture command: changes the moby to state 4. */
void crew_member1_gesture1(s32 moby) {
    moby_change_state(moby, 4, -1);
}
/* localdecomp:end func_L03_003B1D90 */

/* localdecomp:start func_L03_003B1DB0 */
void moby_change_state(s32, s32, s32);
/* Gesture command: changes the moby to state 3. */
void crew_member1_gesture0(s32 moby) {
    moby_change_state(moby, 3, -1);
}
/* localdecomp:end func_L03_003B1DB0 */
