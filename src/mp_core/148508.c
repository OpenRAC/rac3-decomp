#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u8 pad[0x30];
    s32 capacity;
} RingRpcClient;
extern const char D_001B6A40[];
extern const char D_001B6A78[];
extern void func_00128BF0(const char *, ...);
extern s32 func_00192AA0(RingRpcClient *, s32, s32, void *, s32, void *, s32, void (*)(void *), void *);

/* localdecomp:start func_00148508 */
s32 func_00148508(void *handle, s32 command, void *buffer, s32 sendSize, s32 recvSize) {
    RingRpcClient *client = handle;
    s32 capacity;

    sendSize = (s32)(((u32)sendSize + 63U) & ~63U);
    recvSize = (s32)(((u32)recvSize + 63U) & ~63U);
    capacity = client->capacity;
    if (capacity < sendSize || capacity < recvSize) {
        func_00128BF0(D_001B6A40);
        func_00128BF0(D_001B6A78, command, sendSize, recvSize, capacity);
        return -543;
    }
    return func_00192AA0(client, command, 0, buffer, sendSize, buffer, recvSize, 0, 0);
}
/* localdecomp:end func_00148508 */
