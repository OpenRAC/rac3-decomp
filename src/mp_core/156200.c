#include "common.h"
#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern SocketApi *D_001A1B6C;
extern s32 func_00152150(void *, unsigned long);
extern s32 func_001521C0(void *);

/* localdecomp:start func_00156200 */
/* Allocate the request and its transfer block before querying the local address. */
s32 func_00156200(DmeRequest **out, DmeItem *socket, u32 port) {
    DmeRequest *session = 0;

    if (!out) {
        return 2;
    }
    *out = 0;
    if (!socket) {
        return 2;
    }
    if (func_00152150(&session, sizeof(DmeRequest))) {
        return 3;
    }
    if (func_00152150(&session->transfer, sizeof(DmeTransfer))) {
        func_001521C0(&session);
        return 3;
    }
    if (D_001A1B6C->getAddress(&session->internalAddress)) {
        func_001521C0(&session->transfer);
        func_001521C0(&session);
        return 5;
    }
    session->internalPort = port;
    session->socket = socket;
    *out = session;
    return 0;
}
/* localdecomp:end func_00156200 */
