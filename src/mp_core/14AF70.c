#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 func_00150550(void);
extern s32 func_00150590(void);
extern s32 func_0014C198(s32 *out, DmeConnection *connection);
extern u32 func_0014C690(void);
extern u32 func_0014C6B0(void);
extern s32 func_0014C6C0(s32 *out, DmeConnection *connection);
extern void *func_0011D534(void *dst, s32 fill, u32 size);

/* localdecomp:start func_0014AF70 */
s32 func_0014AF70(s32 *out, DmeConnection *connection) {
    s32 status;

    if (func_00150550()) {
        return 43;
    }
    status = func_0014C198(out, connection);
    if (func_00150590()) {
        return 43;
    }
    return status;
}
/* localdecomp:end func_0014AF70 */

/* localdecomp:start func_0014AFD0 */
s32 func_0014AFD0(s32 *time) {
    if (!time) {
        return 23;
    }
    *time = func_0014C690();
    return 0;
}
/* localdecomp:end func_0014AFD0 */

/* localdecomp:start func_0014B008 */
s32 func_0014B008(s32 *time) {
    if (!time) {
        return 23;
    }
    *time = func_0014C6B0();
    return 0;
}
/* localdecomp:end func_0014B008 */

/* localdecomp:start func_0014B040 */
s32 func_0014B040(s32 *out, DmeConnection *connection) {
    s32 status;

    if (func_00150550()) {
        return 43;
    }
    status = func_0014C6C0(out, connection);
    if (func_00150590()) {
        return 43;
    }
    return status;
}
/* localdecomp:end func_0014B040 */

/* localdecomp:start func_0014B0A0 */
s32 func_0014B0A0(VoiceConfig *config) {
    if (!config) {
        return 23;
    }
    func_0011D534(config, 0, sizeof(*config));
    config->mode = 1;
    config->field0c = 1;
    config->field10 = 0;
    config->inputChannels = 1;
    config->inputBits = 16;
    config->inputRate = 8000;
    config->outputChannels = 1;
    config->outputBits = 16;
    config->outputRate = 8000;
    config->version = 1;
    return 0;
}
/* localdecomp:end func_0014B0A0 */

LINKER_REMNANT("asm/mp_core/remnants", func_0014B110);
