#include "common.h"

/* declared by functions of L39_0066C808.c, which this file was cut from */
extern u8 *D_L39_00246330;
extern u32 *func_L39_006625A8(s32, s32, s32, s32);
extern void func_L39_00662AA0(void *, void *, s32);

/* localdecomp:start func_L39_0066DA90 */
extern u8 *D_L39_00246330;
extern u32 *func_L39_006625A8(s32, s32, s32, s32);
extern void func_L39_00662AA0(void *, void *, s32);

/* Sends a grant event (type 1) to client a1 with the guber's UID, the sequence number and the
   sender, and records the event's time on the guber. */
void func_L39_0066DA90(s32 *guber, s32 client, u8 sequence, u8 sender) {
    u8 b[2];
    s32 uid;
    u32 *event;

    event = func_L39_006625A8((*(s32 *)&D_L39_00246330), 1, 0, 0);
    event[20] = client;
    uid = *guber;
    func_L39_00662AA0(event, &uid, 4);
    b[0] = sequence;
    func_L39_00662AA0(event, b, 1);
    b[0] = sender;
    func_L39_00662AA0(event, b, 1);
    guber[12] = event[1] + (event[0] >> 13);
}
/* localdecomp:end func_L39_0066DA90 */

/* localdecomp:start func_L39_0066DB50 */
extern u8 *D_L39_00246330;
extern u32 *func_L39_006625A8(s32, s32, s32, s32);
extern void func_L39_00662AA0(void *, void *, s32);

/* Sends a hand-over event (type 3) to the current controller with the guber's UID, the new
   client, the sequence number and the sender. */
void func_L39_0066DB50(s32 *guber, u8 new_client, u8 sequence, u8 sender) {
    u8 b[2];
    s32 uid;
    u32 *event;

    event = func_L39_006625A8((*(s32 *)&D_L39_00246330), 3, 0, 0);
    event[20] = guber[18];
    uid = *guber;
    func_L39_00662AA0(event, &uid, 4);
    b[0] = new_client;
    func_L39_00662AA0(event, b, 1);
    b[0] = sequence;
    func_L39_00662AA0(event, b, 1);
    b[0] = sender;
    func_L39_00662AA0(event, b, 1);
    guber[12] = event[1] + (event[0] >> 13);
}
/* localdecomp:end func_L39_0066DB50 */

/* localdecomp:start func_L39_0066DC28 */
extern void func_L39_00662AA0(void *, void *, s32);
extern u32 *func_L39_006625A8(s32, s32, s32, s32);
extern u8 *D_L39_00246330;
/* Sends a release event (type 2) to the current controller with the guber's UID, the sequence
   number and the sender. */
void func_L39_0066DC28(s32 *guber, u8 sequence, u8 sender) {
    u8 tmp[16];
    s32 w[4];
    s32 event = ((s32 (*)(s32, s32, s32, s32))func_L39_006625A8)((*(s32 *)&D_L39_00246330), 2, 0, 0);
    *(s32 *)(event + 80) = guber[18];
    w[0] = guber[0];
    ((void (*)(s32, void *, s32))func_L39_00662AA0)(event, w, 4);
    tmp[0] = sequence;
    ((void (*)(s32, void *, s32))func_L39_00662AA0)(event, tmp, 1);
    tmp[0] = sender;
    ((void (*)(s32, void *, s32))func_L39_00662AA0)(event, tmp, 1);
}
/* localdecomp:end func_L39_0066DC28 */

/* localdecomp:start func_L39_0066DCC8 */
extern u32 *func_L39_006625A8(s32, s32, s32, s32);
extern s32 func_L39_0061D7B0(s32);
/* Creates a guber event of the given type for a moby's guber; returns it, or 0 for a moby
   without one. */
s32 func_L39_0066DCC8(s32 moby, s32 type, s32 b, s32 c) {
    s32 guber = func_L39_0061D7B0(moby);
    s32 event;
    if (guber == 0) {
        event = 0;
    } else {
        event = ((s32 (*)(s32, s32, s32, s32))func_L39_006625A8)(guber, type, b, c);
    }
    return event;
}
/* localdecomp:end func_L39_0066DCC8 */
