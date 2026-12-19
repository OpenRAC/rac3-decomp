#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern DmeRuntime *D_001A1B38;
extern s32 D_001A1B3C;
extern u32 D_001A1B40;

extern void *func_0011D534(void *dst, s32 fill, u32 size);
extern s32 func_00152968(DmeLock *lock);
extern s32 func_001529B0(DmeLock *lock);
extern s32 func_00150550(void);
extern s32 func_00150590(void);
extern s32 func_0014D0F8(DmeConfig *config, DmeInitResult *result);
extern s32 func_0014F4C0(void);
extern void func_0014BC98(void);
extern s32 func_0014BF20(u32 *out, s32 client);

/* localdecomp:start func_0014A7C8 */
s32 func_0014A7C8(DmeConfig *config) {
    if (!config) {
        return 23;
    }
    func_0011D534(config, 0, sizeof(*config));
    config->version = 1;
    config->port = 3658;
    config->alias = 0;
    config->address = -1;
    return 0;
}
/* localdecomp:end func_0014A7C8 */

/* localdecomp:start func_0014A820 */
s32 func_0014A820(DmeConfig *config, DmeInitResult *result) {
    s32 status;

    D_001A1B38->port = 3658;
    D_001A1B38->lockReady = 0;
    D_001A1B38->field60 = 0;
    if (!result) {
        return 23;
    }
    result->status = 18;
    result->version = 1;
    if (!config) {
        result->status = 23;
        return 23;
    }
    if (config->version != 1) {
        result->status = 38;
        return 23;
    }

    /* Further users share the initialized runtime. */
    if (D_001A1B40) {
        D_001A1B40++;
        result->status = 0;
        return 0;
    }
    if (D_001A1B38->lockReady || func_00152968(&D_001A1B38->lock)) {
        result->status = 43;
        return 43;
    }
    D_001A1B38->lockReady = 1;
    D_001A1B3C = 1;
    if (func_00150550()) {
        return 43;
    }
    status = func_0014D0F8(config, result);
    if (func_00150590()) {
        return 43;
    }
    if (status) {
        func_001529B0(&D_001A1B38->lock);
        D_001A1B38->lockReady = 0;
        D_001A1B3C = 0;
        return status;
    }
    D_001A1B40 = 1;
    D_001A1B3C = 1;
    return 0;
}
/* localdecomp:end func_0014A820 */

/* localdecomp:start func_0014A988 */
s32 func_0014A988(void) {
    s32 status;

    if (!D_001A1B40) {
        return 17;
    }
    if (D_001A1B40 > 1) {
        D_001A1B40--;
        return 0;
    }
    if (func_00150550()) {
        return 43;
    }
    status = func_0014F4C0();
    if (func_00150590()) {
        return 43;
    }
    if (!status) {
        if (func_001529B0(&D_001A1B38->lock)) {
            return 43;
        }
        D_001A1B38->lockReady = 0;
        D_001A1B3C = 0;
        D_001A1B40 = 0;
    }
    func_0014BC98();
    return status;
}
/* localdecomp:end func_0014A988 */

/* localdecomp:start func_0014AA48 */
s32 func_0014AA48(u32 *out, s32 client) {
    s32 status;

    if (func_00150550()) {
        return 43;
    }
    status = func_0014BF20(out, client);
    if (func_00150590()) {
        return 43;
    }
    return status;
}
/* localdecomp:end func_0014AA48 */

LINKER_REMNANT("asm/mp_core/remnants", func_0014AAA8);
