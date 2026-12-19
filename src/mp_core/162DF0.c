#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00162DF0();
/* --- end of declarations from other files --- */

extern s32 func_00165FE8(DmeEndpointState *, DmeEndpointOptions *);

/* localdecomp:start func_00162DF0 */
s32 func_00162DF0(DmeService *service, DmeEndpointOptions *options, void (*callback)(void *, s32, s32)) {
    if (!service) {
        return 2;
    }
    if (!callback) {
        return 2;
    }
    if (func_00165FE8(service->context, options)) {
        return 5;
    }
    service->callback = callback;
    return 0;
}
/* localdecomp:end func_00162DF0 */
