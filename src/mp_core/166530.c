#include "structs/mp_dme_item.h"
#include "structs/mp_socket.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00166530(DmeEndpointState *, DmeRemote *, u8, s32, s32);
/* --- end of declarations from other files --- */

extern SocketApi *D_001A1B6C;
extern void *func_0011D380(void *dst, const void *src, u32 size);
s32 func_00166778(DmeEndpointState *endpoint, u32 address, s32 port, const void *data, u32 size);

INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_00166530);
/* localdecomp:start func_00166778 */
s32 func_00166778(DmeEndpointState *endpoint, u32 address, s32 port, const void *data, u32 size)
{
    DmePacketHeader *header;
    u32 sent = 0;
    s32 result;

    if (endpoint == 0) {
        return 2;
    }
    if (address == 0) {
        return 1;
    }
    if (port == 0) {
        return 1;
    }
    if (data == 0) {
        return 1;
    }
    if (size == 0 || endpoint->capacity < size) {
        return 1;
    }
    header = (DmePacketHeader *)endpoint->buffer;
    header->flags = 0;
    header->length = size;
    header->channel = endpoint->slot.playerId;
    header->id = 0;
    header->sequence = 0;
    func_0011D380(endpoint->buffer + sizeof(DmePacketHeader), data, size);
    result = D_001A1B6C->sendTo((DmeItem *)endpoint->handle, address, port, endpoint->buffer,
                                size + sizeof(DmePacketHeader), &sent);
    if (result != 0 || sent != size + sizeof(DmePacketHeader)) {
        return 0x10;
    }
    return 0;
}
/* localdecomp:end func_00166778 */
