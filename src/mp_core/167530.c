#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00167530(DmeEndpointState *, DmeRemote *, u8, DmePacketHeader *);
/* --- end of declarations from other files --- */

extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start func_00167530 */
void func_00167530(DmeEndpointState *session, DmeRemote *peer, u8 flags, DmePacketHeader *header) {
    func_0011D534(header, 0, 12);
    header->channel = session->slot.playerId;
    if (peer)
        header->id = peer->value;
    else
        header->id = session->id;
    header->flags = flags;
    if (flags & 4) {
        if (peer) {
            header->sequence = peer->sequence;
            peer->sequence++;
            if (!peer->sequence)
                peer->sequence++;
        }
        return;
    }
    if (flags & 2) {
        header->sequence = session->sequence;
        session->sequence++;
        if (!session->sequence)
            session->sequence++;
    }
}
/* localdecomp:end func_00167530 */
