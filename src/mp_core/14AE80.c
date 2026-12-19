#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 func_00150550(void);
extern s32 func_00150590(void);
extern s32 func_0014E918(void *connection);
extern s32 func_0014E958(void *connection, void *options);

/* localdecomp:start func_0014AE80 */
s32 func_0014AE80(void *connection) {
    s32 status;

    if (func_00150550()) {
        return 43;
    }
    status = func_0014E918(connection);
    if (func_00150590()) {
        return 43;
    }
    return status;
}
/* localdecomp:end func_0014AE80 */

/* localdecomp:start func_0014AED8 */
s32 func_0014AED8(void *connection, void *options) {
    s32 status;

    if (func_00150550()) {
        return 43;
    }
    status = func_0014E958(connection, options);
    if (func_00150590()) {
        return 43;
    }
    return status;
}
/* localdecomp:end func_0014AED8 */

LINKER_REMNANT("asm/mp_core/remnants", func_0014AF38);
