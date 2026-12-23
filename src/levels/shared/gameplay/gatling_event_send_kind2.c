#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_00427B10 */
extern s32 moby_guber_event_new(s32, s32, s32, s32);
/* gatling_event_send_kind2: queues the turret's damage event (kind 2, delay 250) with nothing written; gatling_turret_event reads it back.
 * @param turret the turret moby */
void gatling_event_send_kind2(s32 turret) {
    moby_guber_event_new(turret, 2, 0, 250);
}
/* localdecomp:end func_L40_00427B10 */
