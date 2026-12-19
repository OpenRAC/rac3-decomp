#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 func_00150550(void);
extern s32 func_00150590(void);
extern s32 func_0014CDD0(s8 kind, DmeConnection *connection, s32 target, s32 channel, s32 size, void *payload);

/* localdecomp:start func_0014AD08 */
s32 func_0014AD08(s8 kind, void *connection, s32 target, s32 channel, s32 size, void *payload) {
    s32 status;

    if (func_00150550()) {
        return 43;
    }
    status = func_0014CDD0(kind, connection, target, channel, size, payload);
    if (func_00150590()) {
        return 43;
    }
    return status;
}
/* localdecomp:end func_0014AD08 */

LINKER_REMNANT("asm/mp_core/remnants", func_0014ADB0);
