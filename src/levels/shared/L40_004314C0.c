#include "common.h"

/* declared by functions of L40_00430928.c, which this file was cut from */
extern u8 *func_L39_0066DD30(s32, s32, s32);

/* localdecomp:start func_L40_004314C0 */
extern s32 func_L39_0066DCC8(s32 a0, s32 a1, s32 a2, s32 a3);
extern void func_L39_00662AA0(u8 *a0, s32 a1, s32 a2);
extern u8 *func_L39_0066DD30(s32 a0, s32 a1, s32 a2);
extern void func_L39_006626E8(u8 *a0);

/* moby_guber_event_send_block: Queues a kind-0 network event (priority 250) for a moby and writes 8 bytes into it, then flushes its kind-1 event if one is waiting and marked ready (+0x55).
 * @param id the moby.
 * @param value pointer to the 8 bytes.
 */
void func_L40_004314C0(s32 moby, s32 bytes) {
    u8 *ready_event;

    func_L39_00662AA0(func_L39_0066DCC8(moby, 0, 0, 250), bytes, 8);
    ready_event = func_L39_0066DD30(moby, 1, 0);
    if (ready_event != 0 && ready_event[85] != 0) {
        func_L39_006626E8(ready_event);
    }
}
/* localdecomp:end func_L40_004314C0 */

/* localdecomp:start func_L40_00431540 */
extern u8 *func_L39_0066DD30(s32 a0, s32 a1, s32 a2);
/* base_structure_event0_pending: Tells whether a moby has an unsent kind-0 network event.
 * @param a0 the moby.
 */
s32 func_L40_00431540(s32 moby) {
    return ((s32 (*)(s32, s32, s32))func_L39_0066DD30)(moby, 0, 0) != 0;
}
/* localdecomp:end func_L40_00431540 */
