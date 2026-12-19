#include "structs/mp_dme_item.h"
#include "structs/mp_dme_transport.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0016B538();
/* --- end of declarations from other files --- */

extern s32 func_0016A6F8(void);
extern void func_0016A738(void);
extern void *func_0016C668(u32);
extern SocketApi *D_001A1B6C;
extern s32 func_0016E578(s32);

/* localdecomp:start func_0016B538 */
s32 func_0016B538(s32 id, void *data) {
    s32 result;
    TransportLink *connection;
    TransportEndpoint *endpoint;

    result = func_0016A6F8();
    if (result != 0) {
        return result;
    }

    connection = func_0016C668(id);
    if (connection == 0 || data == 0 || (endpoint = connection->endpoint) == 0) {
        result = 2;
    } else {
        result = func_0016E578(D_001A1B6C->operate(endpoint->handle, data));
    }

    func_0016A738();
    return result;
}
/* localdecomp:end func_0016B538 */
