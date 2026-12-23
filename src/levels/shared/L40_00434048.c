#include "common.h"

/* localdecomp:start func_L40_00434048 */
extern s32 D_001A6A80[];
extern s32 func_L39_005B4398(s32);
extern s32 func_0019D510(void);
extern s32 func_L40_00449B20(s32);
extern s32 func_L40_00449C10(void);
extern s32 func_L40_0044A430(s32 a0);

/* check_pick_request: picks a request for the consistency check between consoles, which ask each
   other for the value at a random place in the game data and compare the answers (it reads like
   a tamper check). Draws one of three ways of choosing by weight (75 if bit 0 of D_001A6A80 is
   set, 75 if bit 1 is set, 25 if D_001A6A80[1] is non-zero), then tries up to 20 more times
   until a place is accepted. Returns the request id, or 0 when none was accepted; code_out
   receives the request code and kind_out 1 for the second kind of request. */
s32 func_L40_00434048(s32 *code_out, u8 *kind_out) {
    s32 second_weight;
    s32 first_weight;
    s32 third_weight;
    s32 roll;
    s32 i;
    s32 request_id;

    *code_out = -1;
    *kind_out = 0;
    second_weight = 0;
    first_weight = 75;
    third_weight = 25;
    if (D_001A6A80[0] & 2) second_weight = first_weight;
    if (!(D_001A6A80[0] & 1)) first_weight = 0;
    if (D_001A6A80[1] == 0) third_weight = 0;
    roll = func_L39_005B4398(first_weight + second_weight + third_weight);
    if (roll <= first_weight) {
        *code_out = func_0019D510() & ~1;
        request_id = func_L40_00449B20(*code_out);
        for (i = 0; request_id == 0; i++) {
            *code_out = func_0019D510() & ~1;
            request_id = func_L40_00449B20(*code_out);
            if (i == 20) break;
        }
    } else if (roll - first_weight <= third_weight) {
        *code_out = func_0019D510() & ~1;
        request_id = func_L40_0044A430(*code_out);
        *kind_out = 1;
        for (i = 0; request_id == 0; i++) {
            *code_out = func_0019D510() & ~1;
            request_id = func_L40_0044A430(*code_out);
            if (i == 20) break;
        }
    } else {
        *code_out = func_L40_00449C10();
        request_id = func_L40_0044A430(*code_out);
        *kind_out = 1;
        for (i = 0; request_id == 0; i++) {
            *code_out = func_L40_00449C10();
            request_id = func_L40_00449B20(*code_out);
            if (i == 20) break;
        }
    }
    return request_id;
}
/* localdecomp:end func_L40_00434048 */

/* localdecomp:start func_L40_004341E8 */
extern s32 func_L40_00449788(s32 a0, u8 *a1);
extern s32 func_L40_0044A4C8(s32 a0, u8 *a1);
/* check_entry_resolve: for an entry of the consistency check that is still pending (word +4
   set), looks the answer up in the cache for its kind (+0xA) by its id (+8) and clears the
   pending word when found. Returns 1 when the entry is no longer pending. */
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
/* check_event0_pending: tells whether the check moby has an unsent kind 0 network event. Returns
   1 or 0. */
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

/* check_send_request: starts a check round. Clears the moby's record, picks a request
   (check_pick_request), sends the code and kind in a kind 0 network event and logs it with the
   time in the entry of this console's client slot. When no request could be made the empty event
   is handed to func_L39_006626E8. */
void func_L40_00434270(u8 *moby) {
    u8 kind[16];
    u8 kind_byte[16];
    s32 code[2];
    P_00434270 *rec;
    u8 *event;
    s32 request_id;
    s32 client_slot;

    rec = *(P_00434270 **)(moby + 0x68);
    event = ((u8 * (*)(u8 *, s32, s32, s32))func_L39_0066DCC8)(moby, 0, 0, 0);
    func_0011D534(rec->f30, 0, 0x20);
    func_0011D534(rec->f20, 0, 0xC);
    func_0011D534(rec->f50, 0, 8);
    rec->f14 = 0;
    request_id = func_L40_00434048(&code[0], kind);
    if (request_id != 0) {
        code[1] = code[0];
        func_L39_00662AA0(event, &code[1], 4);
        kind_byte[0] = kind[0];
        func_L39_00662AA0(event, kind_byte, 1);
        client_slot = D_001A5CD0[2];
        func_0011D534(&rec->f58[client_slot], 0, 0xC);
        rec->f58[client_slot].f8 = request_id;
        rec->f58[client_slot].f4 = 1;
        rec->f58[client_slot].f0 = 0;
        rec->f58[client_slot].fA = kind[0];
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

/* check_send_answer: queues a kind 1 network event carrying the value found, with the client
   index stored at event +0x50 (probably the send priority). */
void func_L40_00434398(s32 moby, s32 client, s32 value)
{
    s32 payload;
    s32 client_byte = client & 0xFF;
    u8 *event = ((u8 * (*)(s32, s32, s32, s32))func_L39_0066DCC8)(moby, 1, 0, 0);

    *(s32 *)(event + 0x50) = client_byte;
    payload = value;
    func_L39_00662AA0(event, &payload, 4);
}
/* localdecomp:end func_L40_00434398 */

/* localdecomp:start func_L40_004343F0 */
extern s32 func_L39_0066DCC8(int, int, int, int);

/* check_send_report: queues a kind 2 network event, the report that the answers did not agree. */
void func_L40_004343F0(int moby)
{
    func_L39_0066DCC8(moby, 2, 0, 0);
}
/* localdecomp:end func_L40_004343F0 */
