#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00150550(void);
extern s32 func_00150590(void);
/* --- end of declarations from other files --- */

extern DmeRuntime *D_001A1B38;
extern s32 func_001529F8(DmeLock *, u32 *);
extern s32 func_00152AA8(DmeLock *, u32 *);

/* localdecomp:start func_00150550 */
s32 func_00150550(void) {
    if (!D_001A1B38->lockReady) {
        return 43;
    }
    return func_001529F8(&D_001A1B38->lock, 0);
}
/* localdecomp:end func_00150550 */

/* localdecomp:start func_00150590 */
s32 func_00150590(void) {
    return func_00152AA8(&D_001A1B38->lock, 0);
}
/* localdecomp:end func_00150590 */
