#include "structs/mp_dme_transport.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00166198(void *, u32 *, s32 *);
extern s32 func_00166198();
/* --- end of declarations from other files --- */

extern SocketApi *D_001A1B6C;
typedef struct {
    u8 pad00[0x78];
    s32 port;
} DmeSocket;

/* localdecomp:start func_00166198 */
s32 func_00166198(void *handle, u32 *address, s32 *port) {
    DmeSocket *socket = handle;

    if (!socket) {
        return 2;
    }
    if (D_001A1B6C->getAddress(address)) {
        return 16;
    }
    *port = socket->port;
    return 0;
}
/* localdecomp:end func_00166198 */
