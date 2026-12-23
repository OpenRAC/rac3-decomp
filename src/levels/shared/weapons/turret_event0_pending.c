#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_004279D8 */
extern void *moby_guber_event_find(s32, s32, s32);
/* turret_event0_pending: Tells whether a moby has an unsent kind-0 network event.
 * @param a0 the moby.
 */
s32 turret_event0_pending(s32 moby) {
    return moby_guber_event_find(moby, 0, 0) != 0;
}
/* localdecomp:end func_L40_004279D8 */

/* localdecomp:start func_L40_00427A00 */
extern void *moby_guber_event_find(s32, s32, s32);
/* turret_event1_pending: Tells whether a moby has an unsent kind-1 network event.
 * @param a0 the moby.
 */
s32 turret_event1_pending(s32 moby) {
    return moby_guber_event_find(moby, 1, 0) != 0;
}
/* localdecomp:end func_L40_00427A00 */

/* localdecomp:start func_L40_00427A28 */
extern void *moby_guber_event_find(s32, s32, s32);
/* turret_event2_pending: Tells whether a moby has an unsent kind-2 network event.
 * @param a0 the moby.
 */
s32 turret_event2_pending(s32 moby) {
    return moby_guber_event_find(moby, 2, 0) != 0;
}
/* localdecomp:end func_L40_00427A28 */

/* localdecomp:start func_L40_00427A50 */
extern s32 moby_guber_event_new(s32 a0, s32 a1, s32 a2, s32 a3);
extern void guber_event_write(s32 a0, void *a1, s32 a2);
/* turret_event0_send: Queues a kind-0 network event (priority 250) and writes a 32-bit value into it.
 * @param a0 the moby.
 * @param a1 the value.
 */
void turret_event0_send(s32 moby, s32 value) {
    s32 data;
    s32 event = moby_guber_event_new(moby, 0, 0, 250);
    data = value;
    guber_event_write(event, &data, 4);
}
/* localdecomp:end func_L40_00427A50 */
