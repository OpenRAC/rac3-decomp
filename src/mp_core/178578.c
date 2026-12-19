#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u8 pad00[0x20];
    void (*close)(void *handle);
    u8 pad24[12];
    s32 active;
    s32 pending;
    u32 field38;
    void *handle;
} PeerEndpoint;

/* localdecomp:start func_00178578 */
s32 func_00178578(PeerEndpoint *peer) {
    if (!peer || !peer->handle) {
        return -1;
    }
    if (peer->close) {
        peer->close(peer->handle);
    }
    peer->active = 0;
    peer->pending = 0;
    return 0;
}
/* localdecomp:end func_00178578 */
