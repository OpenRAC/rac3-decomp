#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/mp_core/remnants", func_00137488);

/* localdecomp:start func_00137490 */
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
extern const char D_001B5440[], D_001B5578[], D_001B54A8[];
extern void func_00128BF0(const char *, ...);
extern s32 func_00129E18(void *, s32, s32, void *, s32, void *, s32, void *, void *);

s32 func_00137490(void) {
    RpcPacket *packet = &D_001CAA00;
    if (!D_001CABAC) {
        func_00128BF0(D_001B5440, D_001B5578);
        func_00128BF0(D_001B54A8);
        return -1;
    }
    func_00129E18(D_001CAB80, 5, 0, 0, 0, packet, 4, 0, 0);
    return packet->result;
}
/* localdecomp:end func_00137490 */
