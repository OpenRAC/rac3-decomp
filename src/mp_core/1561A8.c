#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_001561A8(DmeRequest *, s32, s32, s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_001561A8 */
void func_001561A8(DmeRequest *request, s32 status, s32 first, s32 second) {
    if (request) {
        request->transfer->state = 0;
        request->transfer->complete(request, status, request->transfer->id, first, second, request->user);
        request->transfer->complete = 0;
        request->user = 0;
    }
}
/* localdecomp:end func_001561A8 */
