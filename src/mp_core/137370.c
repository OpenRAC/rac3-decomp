#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct { u8 data[0x38]; } Record;
typedef struct { s32 result; u8 pad04[0x0C]; u8 payload[0x100]; Record record; u8 pad148[0x38]; } Reply;

typedef union {
    u8 *buffer;
    s32 result;
    Reply reply;
} RpcPacket;

extern s32 D_001CABAC;
extern u8 D_001CAB80[];
extern RpcPacket D_001CAA00;
extern const char D_001B5440[], D_001B5490[], D_001B54A8[], D_001B54F8[], D_001B5520[];
extern void func_00128BF0(const char *, ...);
extern void func_00126B28(void *, void *);
extern s32 func_00129E18(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern s32 func_00137700(s32);

/* localdecomp:start func_00137370 */
s32 func_00137370(u8 *buffer) {
    RpcPacket *packet = &D_001CAA00;
    s32 result;
    if (!D_001CABAC) {
        func_00128BF0(D_001B5440, D_001B5490);
        func_00128BF0(D_001B54A8);
        return -1;
    }
    if ((u32)buffer & 0x3F) {
        func_00128BF0(D_001B5440, D_001B5490);
        func_00128BF0(D_001B54F8, buffer, 64);
        return -22;
    }
    func_00126B28(buffer, buffer + 0x133F);
    packet->buffer = buffer;
    func_00129E18(D_001CAB80, 1, 0, packet, 4, packet, 4, 0, 0);
    result = packet->result;
    func_00128BF0(D_001B5440, D_001B5490);
    func_00128BF0(D_001B5520, result);
    do {
        result = func_00137700(2000);
    } while (result >= 2);
    return result;
}
/* localdecomp:end func_00137370 */
