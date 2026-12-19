#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00167FF8(DmeEndpointState *);
extern s32 func_001680B8(DmeEndpointState *);
/* --- end of declarations from other files --- */

extern SocketApi *D_001A1B6C;
extern DmeBlock *func_00162300(DmeWriteCursor *);
extern s32 func_001621E8(DmeWriteCursor *, DmeBlock *);
extern u8 *func_00162610(u8 *);

extern SocketApi *D_001A1B6C;
extern void func_00168158(DmeEndpointState *, u32, s32, u32);

/* localdecomp:start func_00167FF8 */
s32 func_00167FF8(DmeEndpointState *ctx) {
    DmeBlock *node;
    DmeBlock *current;
    u32 written = 0;

    node = func_00162300(&ctx->queue);
    while (node != 0) {
        if (node->size >= 13U) {
            if (D_001A1B6C->sendTo(ctx->handle, ctx->address, ctx->port, func_00162610((u8 *)node), node->size, &written) != 0)
                break;
            if (node->size != written)
                break;
        }
        current = node;
        node = node->next;
        func_001621E8(&ctx->queue, current);
    }
    return 0;
}
/* localdecomp:end func_00167FF8 */

/* localdecomp:start func_001680B8 */
s32 func_001680B8(DmeEndpointState *conn) {
    u32 address;
    s32 port;
    u32 received = 0;
    u32 capacity;

    do {
        received = 0;
        capacity = 0x5AA;
        if (conn->slot.index >= 8U)
            capacity = conn->capacity + 12U;
        if (D_001A1B6C->receiveFrom(conn->handle, &address, &port, conn->receiveBuffer, capacity, &received) == 0) {
            if (received == 0)
                break;
            if (received >= 12U) {
                func_00168158(conn, address, port, received);
            }
        }
    } while (received != 0);
    return 0;
}
/* localdecomp:end func_001680B8 */
