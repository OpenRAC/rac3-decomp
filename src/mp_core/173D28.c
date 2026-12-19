#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern DmeClient *func_0014F8E8(DmeConnection *connection, s32 client);
extern void func_0014BDB0(DmeConnection *connection, s32 target);
extern void func_00173FC0(DmeConnection *connection, u32 client, s32 objectCount, s32 streamCount);

/* localdecomp:start func_00173D28 */
s32 func_00173D28(DmeConnection *connection, s32 index, u32 client, u8 *payload) {
    DmeClient *peer;
    s32 self;

    if (connection == 0) {
        return -1;
    }
    if (client >= 0x100) {
        return -1;
    }
    peer = func_0014F8E8(connection, payload[1]);
    if (peer == 0) {
        return -1;
    }
    if (peer->connected == 0) {
        return -1;
    }
    self = connection->index;
    peer->state = payload[0];
    if (self == 0x100) {
        return -1;
    }
    func_0014BDB0(connection, payload[1]);
    if (connection->clients[self]->state == 5) {
        func_00173FC0(connection, payload[1], payload[2], payload[3]);
    }
    return 4;
}
/* localdecomp:end func_00173D28 */
