#include "common.h"

/* localdecomp:start func_L40_00434048 */
extern s32 D_001A6A80[];
extern s32 func_L39_005B4398(s32);
extern s32 func_0019D510(void);
extern s32 func_L40_00449B20(s32);
extern s32 func_L40_00449C10(void);
extern s32 func_L40_0044A430(s32 a0);

/* check_pick_request: Picks a random request for the consistency check: it draws a mode by weights (75 for the first kind if D_001A6A80 bit 0 is set, 75 more when bit 1 is set, 25 for the third if D_001A6A80[1] is set), then looks for a random place that is valid (up to 20 tries).
 * Consistency check between consoles (the consoles ask each other for the value at a random place in the game data and compare the answers; it reads like a tamper check).
 * @param a0 receives the request code.
 * @param a1 receives 1 for the second kind of request, else 0.
 * @return the lookup result id, or 0 when none was found.
 */
s32 func_L40_00434048(s32 *code_out, u8 *kind_out) {
    s32 a;
    s32 b;
    s32 c;
    s32 r;
    s32 i;
    s32 result;

    *code_out = -1;
    *kind_out = 0;
    a = 0;
    b = 75;
    c = 25;
    if (D_001A6A80[0] & 2) a = b;
    if (!(D_001A6A80[0] & 1)) b = 0;
    if (D_001A6A80[1] == 0) c = 0;
    r = func_L39_005B4398(b + a + c);
    if (r <= b) {
        *code_out = func_0019D510() & ~1;
        result = func_L40_00449B20(*code_out);
        for (i = 0; result == 0; i++) {
            *code_out = func_0019D510() & ~1;
            result = func_L40_00449B20(*code_out);
            if (i == 20) break;
        }
    } else if (r - b <= c) {
        *code_out = func_0019D510() & ~1;
        result = func_L40_0044A430(*code_out);
        *kind_out = 1;
        for (i = 0; result == 0; i++) {
            *code_out = func_0019D510() & ~1;
            result = func_L40_0044A430(*code_out);
            if (i == 20) break;
        }
    } else {
        *code_out = func_L40_00449C10();
        result = func_L40_0044A430(*code_out);
        *kind_out = 1;
        for (i = 0; result == 0; i++) {
            *code_out = func_L40_00449C10();
            result = func_L40_00449B20(*code_out);
            if (i == 20) break;
        }
    }
    return result;
}
/* localdecomp:end func_L40_00434048 */

/* localdecomp:start func_L40_004341E8 */
extern s32 func_L40_00449788(s32 a0, u8 *a1);
extern s32 func_L40_0044A4C8(s32 a0, u8 *a1);
/* check_entry_resolve: Tries to resolve a pending check entry (its word +4 set): looks the answer up in the cache for its kind; when found, the entry is cleared. Consistency check between consoles (the consoles ask each other for the value at a random place in the game data and compare the answers; it reads like a tamper check).
 * @param a0 the entry (+8 id, +0xA kind).
 * @return 1 when the entry is no longer pending.
 */
s32 func_L40_004341E8(u8 *entry) {
    s32 found;
    if (*(s32 *)(entry + 4) != 0) {
        if (entry[10] == 0) {
            found = func_L40_00449788(*(s16 *)(entry + 8), entry);
        } else {
            found = func_L40_0044A4C8(*(s16 *)(entry + 8), entry);
        }
        if (found != 0) {
            *(s32 *)(entry + 4) = 0;
        }
    }
    return *(s32 *)(entry + 4) == 0;
}
/* localdecomp:end func_L40_004341E8 */

/* localdecomp:start func_L40_00434248 */
extern void *func_L39_0066DD30(s32, s32, s32);
/* check_event0_pending: Tells whether a moby has an unsent kind-0 network event.
 * @param a0 the moby.
 */
s32 func_L40_00434248(s32 moby) {
    return func_L39_0066DD30(moby, 0, 0) != 0;
}
/* localdecomp:end func_L40_00434248 */

/* localdecomp:start func_L40_00434270 */
extern s32 func_L39_0066DCC8(int, int, int, int);
extern void func_L39_00662AA0(u8 *a0, void *a1, s32 a2);
extern void *func_0011D534(void *, s32, s32);
extern s32 D_001A5CD0[];
extern void func_L39_006626E8(u8 *a0);
extern s32 func_L40_00434048(s32 *a0, u8 *a1);

typedef struct {
    s32 f0;
    s32 f4;
    s16 f8;
    u8 fA;
} S_00434270;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    s32 f14;
    u8 pad18[0x8];
    u8 f20[0xC];
    u8 pad2C[0x4];
    u8 f30[0x20];
    u8 f50[0x8];
    S_00434270 f58[8];
} P_00434270;

/* check_send_request: Starts a check round: clears the moby's record, picks a request (check_pick_request), sends it in a kind-0 network event (the code and the kind) and logs it in the entry of this console's client slot with the time.
 * If no request could be made the empty event is sent at once.
 * @param a0 the check moby.
 */
void func_L40_00434270(u8 *moby) {
    u8 kind[16];
    u8 kind_byte[16];
    s32 code[2];
    P_00434270 *rec;
    u8 *event;
    s32 result;
    s32 i;

    rec = *(P_00434270 **)(moby + 0x68);
    event = ((u8 * (*)(u8 *, s32, s32, s32))func_L39_0066DCC8)(moby, 0, 0, 0);
    func_0011D534(rec->f30, 0, 0x20);
    func_0011D534(rec->f20, 0, 0xC);
    func_0011D534(rec->f50, 0, 8);
    rec->f14 = 0;
    result = func_L40_00434048(&code[0], kind);
    if (result != 0) {
        code[1] = code[0];
        func_L39_00662AA0(event, &code[1], 4);
        kind_byte[0] = kind[0];
        func_L39_00662AA0(event, kind_byte, 1);
        i = D_001A5CD0[2];
        func_0011D534(&rec->f58[i], 0, 0xC);
        rec->f58[i].f8 = result;
        rec->f58[i].f4 = 1;
        rec->f58[i].f0 = 0;
        rec->f58[i].fA = kind[0];
        rec->f10 = 1;
        rec->f14 = D_001A5CD0[0x128 / 4];
    } else {
        func_L39_006626E8(event);
    }
}
/* localdecomp:end func_L40_00434270 */

/* localdecomp:start func_L40_00434398 */
extern s32 func_L39_0066DCC8(int, int, int, int);
extern void func_L39_00662AA0(u8 *a0, void *a1, s32 a2);

/* check_send_answer: Queues a kind-1 network event with the answering client's index (as send priority) and the value found.
 * @param a0 the check moby.
 * @param a1 the client index.
 * @param a2 the value.
 */
void func_L40_00434398(s32 moby, s32 client, s32 value)
{
    s32 data;
    s32 client_byte = client & 0xFF;
    u8 *event = ((u8 * (*)(s32, s32, s32, s32))func_L39_0066DCC8)(moby, 1, 0, 0);

    *(s32 *)(event + 0x50) = client_byte;
    data = value;
    func_L39_00662AA0(event, &data, 4);
}
/* localdecomp:end func_L40_00434398 */

/* localdecomp:start func_L40_004343F0 */
extern s32 func_L39_0066DCC8(int, int, int, int);

/* check_send_report: Queues a kind-2 network event: the report that the answers did not agree.
 * @param a0 the check moby.
 */
void func_L40_004343F0(int moby)
{
    func_L39_0066DCC8(moby, 2, 0, 0);
}
/* localdecomp:end func_L40_004343F0 */
