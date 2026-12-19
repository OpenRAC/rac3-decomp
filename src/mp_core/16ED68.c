#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern SessionApi *D_001A1B70;
extern s32 func_00150550(void);
extern s32 func_00150590(void);

/* localdecomp:start func_0016ED68 */
s32 func_0016ED68(s32 value) {
    s32 status;

    if (func_00150550()) {
        return 43;
    }
    status = D_001A1B70->setFirst(value);
    if (func_00150590()) {
        return 43;
    }
    return status;
}
/* localdecomp:end func_0016ED68 */
