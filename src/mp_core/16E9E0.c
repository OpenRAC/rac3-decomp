#include "structs/mp_dme_transport.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0016E9E0(u32 address);
/* --- end of declarations from other files --- */

extern ClientApi *D_001A1DE0;

/* localdecomp:start func_0016E9E0 */
s32 func_0016E9E0(u32 address) {
    if (D_001A1DE0) {
        return D_001A1DE0->lookup(address & 0x7FFFFFFF, 0xFFFF, 0, 0);
    }
    return 0;
}
/* localdecomp:end func_0016E9E0 */
