#include "structs/mp_dme_item.h"
#include "structs/mp_dme_transport.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern SocketApi *D_001A1B6C;
extern s32 func_001521C0(void *);

/* localdecomp:start func_001562E0 */
s32 func_001562E0(DmeRequest *handle) {
    DmeRequest *request = 0;

    if (!handle) {
        return 2;
    }
    request = handle;
    if (request->transfer) {
        D_001A1B6C->close(request->transfer->socket);
        func_001521C0(&request->transfer);
    }
    func_001521C0(&request);
    return 0;
}
/* localdecomp:end func_001562E0 */
