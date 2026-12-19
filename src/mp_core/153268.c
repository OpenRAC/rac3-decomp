#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00153268(u32 *);
/* --- end of declarations from other files --- */

extern s32 func_00153560(DmeTime *);
extern s32 func_001534E8(DmeTime *, u32 *);

/* localdecomp:start func_00153268 */
s32 func_00153268(u32 *out) {
    DmeTime now;
    s32 status;

    if (!out) {
        return 2;
    }
    status = func_00153560(&now);
    if (status) {
        return status;
    }
    return func_001534E8(&now, out);
}
/* localdecomp:end func_00153268 */
