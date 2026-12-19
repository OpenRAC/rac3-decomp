#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00150440(u32 address, s32 port, void *data, s32 size);
extern void func_00150498(s32 client, s32 connected);
extern void func_001504F8(void *source, u8 kind, s32 first, s32 second, s32 flags, s32 size, void *data);
/* --- end of declarations from other files --- */

extern DmeRuntime *D_001A1B38;
extern SessionApi *D_001A1B70;
extern MessageCallback D_001A1BA4;
extern void *D_001A1BA8;
extern DmeConnection *func_0014F738(u32 slot);
extern s32 func_0014A668(DmeConnection *connection, s32 target);
extern void func_0014CE48(s32 index, DmeConnection *connection, s32 client, void *data, s32 size);
extern s32 func_00150410(void);

/* localdecomp:start func_00150440 */
void func_00150440(u32 address, s32 port, void *data, s32 size) {
    D_001A1B38->address = address;
    D_001A1B38->peerPort = port;
    func_0014CE48(func_00150410(), 0, 256, data, size);
}
/* localdecomp:end func_00150440 */

/* localdecomp:start func_00150498 */
void func_00150498(s32 client, s32 connected) {
    if (D_001A1B70 && connected && D_001A1B70->running) {
        func_0014A668(func_0014F738(0), client);
    }
}
/* localdecomp:end func_00150498 */

/* localdecomp:start func_001504F8 */
void func_001504F8(void *source, u8 kind, s32 first, s32 second, s32 flags, s32 size, void *data) {
    IncomingMessage message;

    if (D_001A1BA4) {
        message.source = source;
        message.kind = kind;
        message.first = first;
        message.second = second;
        message.flags = flags;
        message.size = size;
        message.data = data;
        message.user = D_001A1BA8;
        D_001A1BA4(&message);
    }
}
/* localdecomp:end func_001504F8 */
