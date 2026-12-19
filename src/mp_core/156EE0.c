#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00156EE0 */
extern s32 func_00156F98(DmeRequest *);
extern s32 func_00156340(DmeRequest *, u32, void (*)(DmeRequest *, s32, u32));
extern void func_00155F78(s32 **, s32);

s32 func_00156EE0(DmeRequest *request, u32 address, s32 port,
                  void (*complete)(DmeRequest *, s32, s32, s32, s32, void *), void *user) {
    s32 result;

    if (request == 0) {
        return 2;
    }
    if (request->pending != 0) {
        return 7;
    }
    if (func_00156F98(request) != 0) {
        return 3;
    }
    result = func_00156340(request, 0x1000, (void (*)(DmeRequest *, s32, u32))func_00155F78);
    if (result == 0) {
        request->serverAddress = address;
        request->transfer->state = 1;
        request->transfer->complete = complete;
        request->user = user;
        request->serverPort = port;
    }
    return result;
}
/* localdecomp:end func_00156EE0 */
