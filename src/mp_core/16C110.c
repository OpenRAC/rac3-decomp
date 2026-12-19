#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* A transport peer as 0016C110 builds it (0x2D8 bytes). */
typedef struct {
    u32 pad00[2];
    u32 id;
    u32 pad0c[15];
    u32 incomingSize;
    u32 outgoingSize;
    DmeRing incoming;
    DmeRing outgoing;
    u32 pad80[0x96];
} TransportPeerBuffers;

extern s32 func_00152150(void *, unsigned long);
extern s32 func_00151598(DmeRing *, u32, u8 *);
extern void func_0016C1B8();

/* localdecomp:start func_0016C110 */
TransportPeerBuffers *func_0016C110(u32 id, u32 incomingSize, u32 outgoingSize)
{
    TransportPeerBuffers *peer = 0;
    TransportPeerBuffers *p;

    while (1) {
        func_00152150(&peer, sizeof(TransportPeerBuffers));
        p = peer;
        if (p == 0) {
            break;
        }
        p->id = id;
        if (func_00151598(&p->outgoing, incomingSize, 0) != 0) {
            break;
        }
        p = peer;
        p->incomingSize = incomingSize;
        if (func_00151598(&p->incoming, outgoingSize, 0) != 0) {
            break;
        }
        peer->outgoingSize = outgoingSize;
        return peer;
    }
    func_0016C1B8(peer);
    return 0;
}
/* localdecomp:end func_0016C110 */
