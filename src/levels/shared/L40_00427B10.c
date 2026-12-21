#include "common.h"

/* localdecomp:start func_L40_00427B10 */
extern s32 func_L39_0066DCC8(s32, s32, s32, s32);
/* gatling_event_send_kind2: queues the turret's damage event (kind 2, delay 250) with nothing written; gatling_turret_event reads it back.
 * @param turret the turret moby */
void func_L40_00427B10(s32 turret) {
    func_L39_0066DCC8(turret, 2, 0, 250);
}
/* localdecomp:end func_L40_00427B10 */
