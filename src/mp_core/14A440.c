#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern SessionApi *D_001A1B70;
extern ClientInfo **D_001CCD20;
extern void *func_0014C1E8(u32 size);
extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start func_0014A440 */
void *func_0014A440(void) {
    D_001CCD20 = func_0014C1E8(256 * sizeof(*D_001CCD20));
    if (D_001A1B70) {
        D_001A1B70->count = 0;
    }
    return func_0011D534(D_001CCD20, 0, 256 * sizeof(*D_001CCD20));
}
/* localdecomp:end func_0014A440 */
