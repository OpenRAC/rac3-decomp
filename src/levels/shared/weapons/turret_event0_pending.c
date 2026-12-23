#include "common.h"

/* localdecomp:start func_L40_004279D8 */
extern void *func_L39_0066DD30(s32, s32, s32);
/* turret_event0_pending: Tells whether a moby has an unsent kind-0 network event.
 * @param a0 the moby.
 */
s32 func_L40_004279D8(s32 moby) {
    return func_L39_0066DD30(moby, 0, 0) != 0;
}
/* localdecomp:end func_L40_004279D8 */

/* localdecomp:start func_L40_00427A00 */
extern void *func_L39_0066DD30(s32, s32, s32);
/* turret_event1_pending: Tells whether a moby has an unsent kind-1 network event.
 * @param a0 the moby.
 */
s32 func_L40_00427A00(s32 moby) {
    return func_L39_0066DD30(moby, 1, 0) != 0;
}
/* localdecomp:end func_L40_00427A00 */

/* localdecomp:start func_L40_00427A28 */
extern void *func_L39_0066DD30(s32, s32, s32);
/* turret_event2_pending: Tells whether a moby has an unsent kind-2 network event.
 * @param a0 the moby.
 */
s32 func_L40_00427A28(s32 moby) {
    return func_L39_0066DD30(moby, 2, 0) != 0;
}
/* localdecomp:end func_L40_00427A28 */

/* localdecomp:start func_L40_00427A50 */
extern s32 func_L39_0066DCC8(s32 a0, s32 a1, s32 a2, s32 a3);
extern void func_L39_00662AA0(s32 a0, void *a1, s32 a2);
/* turret_event0_send: Queues a kind-0 network event (priority 250) and writes a 32-bit value into it.
 * @param a0 the moby.
 * @param a1 the value.
 */
void func_L40_00427A50(s32 moby, s32 value) {
    s32 data;
    s32 event = func_L39_0066DCC8(moby, 0, 0, 250);
    data = value;
    func_L39_00662AA0(event, &data, 4);
}
/* localdecomp:end func_L40_00427A50 */
