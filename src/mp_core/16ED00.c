#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern SessionApi *D_001A1B70;
extern s32 func_00150550(void);
extern s32 func_00150590(void);

/* localdecomp:start func_0016ED00 */
s32 func_0016ED00(NetObject **out, s32 index) {
    if (func_00150550() != 0) {
        return 43;
    }
    if (out == 0) {
        return 23;
    }
    *out = D_001A1B70->getObject(index);
    if (func_00150590() != 0) {
        return 43;
    }
    return 0;
}
/* localdecomp:end func_0016ED00 */
