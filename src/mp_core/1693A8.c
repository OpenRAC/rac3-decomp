#include "structs/mp_dme_item.h"
#include "structs/mp_dme_transport.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_001693A8(DmeEndpointState *, DmeRemote *);
/* --- end of declarations from other files --- */

typedef struct {
    u8 type;
    u8 playerId;
    u8 reserved[2];
    u32 value;
    u32 extra;
} ControlMessage;
typedef s32 (*SendProc)(DmeItem *, u32, s32, const void *, u32, u32 *);
extern SocketApi *D_001A1B6C;
extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start func_001693A8 */
s32 func_001693A8(DmeEndpointState *context, DmeRemote *peer) {
    ControlMessage message;
    u32 result;
    SendProc send;

    result = 0;
    func_0011D534(&message, 0, 12);
    message.playerId = context->slot.playerId;
    message.type = 8;
    message.value = peer->value;
    send = D_001A1B6C->sendTo;
    send(context->handle, peer->destination, peer->channel, &message, 12, &result);
    return 0;
}
/* localdecomp:end func_001693A8 */
