#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 D_001A2ABC;
extern s32 func_001529F8(DmeLock *, u32 *);
extern DmeLock D_001D7E18;

/* localdecomp:start func_0016A6F8 */
s32 func_0016A6F8(void) {
    if (!D_001A2ABC) {
        return 26;
    }
    return func_001529F8(&D_001D7E18, 0) ? 26 : 0;
}
/* localdecomp:end func_0016A6F8 */
