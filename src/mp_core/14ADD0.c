#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    s32 version;
    u8 pad04[0x1c - 4];
    s32 type;
    u8 pad20[0x48 - 0x20];
} ConnectOptions;

extern s32 func_00150550(void);
extern s32 func_00150590(void);
extern s32 func_0014DDD8(void *info, void *result);
extern void *func_0011D534(void *dst, s32 fill, u32 size);

/* localdecomp:start func_0014ADD0 */
s32 func_0014ADD0(void *info, void *result) {
    s32 status;

    if (func_00150550()) {
        return 43;
    }
    status = func_0014DDD8(info, result);
    if (func_00150590()) {
        return 43;
    }
    return status;
}
/* localdecomp:end func_0014ADD0 */

/* localdecomp:start func_0014AE30 */
s32 func_0014AE30(ConnectOptions *options) {
    if (!options) {
        return 23;
    }
    func_0011D534(options, 0, sizeof(*options));
    options->type = 2;
    options->version = 1;
    return 0;
}
/* localdecomp:end func_0014AE30 */

LINKER_REMNANT("asm/mp_core/remnants", func_0014AE78);
