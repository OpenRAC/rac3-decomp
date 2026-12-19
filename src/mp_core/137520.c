#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00137700(s32);
/* --- end of declarations from other files --- */

typedef struct { u8 data[0x38]; } Record;
typedef struct { s32 result; u8 pad04[0x0C]; u8 payload[0x100]; Record record; u8 pad148[0x38]; } Reply;

typedef union {
    u8 *buffer;
    s32 result;
    Reply reply;
} RpcPacket;

extern s32 D_001CABAC;
extern RpcPacket D_001CAA00;
extern u8 D_001CAB80[];
extern const char D_001B5440[];
extern const char D_001B5590[];
extern const char D_001B54A8[];
extern void func_00128BF0(const char *, ...);
extern s32 func_00129E18(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern u8 D_001CABB0[];
extern const char D_001B55A8[];
extern void func_00137BA0(void *, Record *, void *);
extern void func_001378A8(void *, void *, Record *, void *);
extern const char D_001B55C0[];
extern const char D_001B5520[];

/* localdecomp:start func_00137520 */
s32 func_00137520(void) {
    s32 *result = &D_001CAA00.result;

    if (!D_001CABAC) {
        func_00128BF0(D_001B5440, D_001B5590);
        func_00128BF0(D_001B54A8);
        return -1;
    }

    func_00129E18(D_001CAB80, 6, 0, 0, 0, result, 4, 0, 0);
    return *result;
}
/* localdecomp:end func_00137520 */

/* localdecomp:start func_001375B0 */
s32 func_001375B0(Record *out, void *arg1, void *arg2) {
    Reply *reply = &D_001CAA00.reply;
    u8 *work;

    if (!D_001CABAC) {
        func_00128BF0(D_001B5440, D_001B55A8);
        func_00128BF0(D_001B54A8);
        return -1;
    }

    func_00129E18(D_001CAB80, 3, 0, 0, 0, reply, 0x180, 0, 0);
    work = D_001CABB0;
    *out = reply->record;
    func_00137BA0(reply->payload, out, work);
    func_001378A8(arg1, arg2, out, work);
    return reply->result;
}
/* localdecomp:end func_001375B0 */

/* localdecomp:start func_00137700 */
s32 func_00137700(s32 value) {
    s32 *buffer = &D_001CAA00.result;

    if (!D_001CABAC) {
        func_00128BF0(D_001B5440, D_001B55C0);
        func_00128BF0(D_001B54A8);
        return -1;
    }

    *buffer = value;
    func_00129E18(D_001CAB80, 4, 0, buffer, 4, buffer, 4, 0, 0);
    if (*buffer != -1) {
        func_00128BF0(D_001B5440, D_001B55C0);
        func_00128BF0(D_001B5520, *buffer);
    }
    return *buffer;
}
/* localdecomp:end func_00137700 */
TEXT_FILL(1);
