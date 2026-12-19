#include "structs/mp_dme_transport.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0016B480();
/* --- end of declarations from other files --- */

extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start func_0016B480 */
void func_0016B480(ServerParams *params) {
    func_0011D534(params, 0, sizeof(*params));
    params->localPort = 10075;
    params->timeout = 15000;
    params->field1c = 30;
    params->mode = 0;
    params->second = 0x8000;
    params->first = 0x8000;
}
/* localdecomp:end func_0016B480 */
