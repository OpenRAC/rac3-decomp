#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00155FA8(DmeRequest *, s32, u32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00155FA8 */
void func_00155FA8(DmeRequest *request, s32 status, u32 flags) {
    if (request) {
        if (!status) {
            if (flags & 0x1000) {
                request->transfer->state = 3;
                return;
            }
            if (flags & 0x800) {
                request->transfer->retried = 1;
                request->transfer->state = 3;
                return;
            }
        }
        request->transfer->state = 8;
    }
}
/* localdecomp:end func_00155FA8 */
