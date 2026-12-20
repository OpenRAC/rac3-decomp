#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00169430(DmeEndpointState *connection, s32 destination, s32 channel, u32 value);
/* --- end of declarations from other files --- */

extern SocketApi *D_001A1B6C;
extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start func_00169430 */
s32 func_00169430(DmeEndpointState *connection, s32 destination, s32 channel, u32 value) {
    DmePacketHeader packet;
    u32 transferred = 0;

    if (connection == 0) {
        return 2;
    }

    func_0011D534(&packet, 0, sizeof(packet));
    packet.flags = 8;
    packet.channel = connection->slot.playerId;
    packet.id = value;
    D_001A1B6C->sendTo(connection->handle, destination, channel, &packet, sizeof(packet), &transferred);
    return 0;
}
/* localdecomp:end func_00169430 */
