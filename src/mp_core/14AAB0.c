#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 func_00150550(void);
extern s32 func_00150590(void);
extern s32 func_0014C0D0(DmeConnection *connection, s32 first, s32 second);

/* localdecomp:start func_0014AAB0 */
s32 func_0014AAB0(DmeConnection *connection, s32 first, s32 second) {
    s32 status;

    if (func_00150550()) {
        return 43;
    }
    status = func_0014C0D0(connection, first, second);
    if (func_00150590()) {
        return 43;
    }
    return status;
}
/* localdecomp:end func_0014AAB0 */

LINKER_REMNANT("asm/mp_core/remnants", func_0014AB28);
