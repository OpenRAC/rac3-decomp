#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00173FC0(DmeConnection *connection, u32 client, s32 objectCount, s32 streamCount);
/* --- end of declarations from other files --- */

typedef struct {
    u32 time;
    u16 objectBase;
    u16 streamBase;
} JoinMessage_173FC0;

extern DmeRuntime *D_001A1B38;
extern s32 func_0016F1E0(s32 *out, DmeConnection *connection);
extern DmeClient *func_0014F8E8(DmeConnection *connection, s32 client);
extern ClientInfo *func_0014A490(DmeConnection *connection, s32 client);
extern ClientInfo *func_0014A4F0(DmeConnection *connection, s32 client);
extern s32 func_00173ED8(s32 count);
extern s32 func_00173470(s32 count);
extern s32 func_0014CE08(DmeConnection *connection, s32 target, s32 id, s32 size, void *data);
extern void func_0014ECD8(s32 client);

/* localdecomp:start func_00173FC0 */
void func_00173FC0(DmeConnection *connection, u32 client, s32 objectCount, s32 streamCount) {
    JoinMessage_173FC0 message;
    s32 host;
    u32 order;
    ClientInfo *info;
    DmeClient *peer;
    u32 max;
    u32 i;

    if (connection == 0) {
        return;
    }
    if (client >= 0x100) {
        return;
    }
    func_0016F1E0(&host, connection);
    if (host == 0x100) {
        return;
    }
    if ((u32)host >= 0x100) {
        return;
    }
    if (func_0014F8E8(connection, client) == 0) {
        return;
    }
    if (connection->index != host) {
        return;
    }
    if (func_0014A490(connection, client) != 0) {
        return;
    }
    info = func_0014A4F0(connection, client);
    if (info == 0) {
        return;
    }
    if (objectCount != 0) {
        info->objectBase = (u16)func_00173ED8(objectCount);
    }
    if (streamCount != 0) {
        info->streamBase = (u16)func_00173470(streamCount);
    }
    message.time = D_001A1B38->time;
    message.objectBase = info->objectBase;
    message.streamBase = info->streamBase;
    func_0014CE08(connection, client, 9, 8, &message);
    max = 0;
    i = 0;
    do {
        peer = func_0014F8E8(connection, i);
        i++;
        if (peer != 0) {
            if (max < peer->joinOrder) {
                max = peer->joinOrder;
            }
        }
    } while (i < 0x100);
    max++;
    if (max > 0xFFFFFFE) {
        max = 1;
    }
    order = max;
    peer = func_0014F8E8(connection, client);
    if (peer != 0) {
        peer->joinOrder = order;
    }
    func_0014CE08(connection, client, 0x17, 4, &order);
    func_0014ECD8(client);
    func_0014ECD8(client);
    func_0014ECD8(client);
}
/* localdecomp:end func_00173FC0 */
TEXT_FILL(1);
