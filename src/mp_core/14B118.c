#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */


extern StreamApi *D_001A1B68;
extern SessionApi *D_001A1B70;
extern s32 func_00150550(void);
extern s32 func_00150590(void);
extern s32 func_0014F0A8(void);
extern s32 func_0014F298(void *connection);
extern s32 func_0014F2C8(void *connection);

/* localdecomp:start func_0014B118 */
s32 func_0014B118(void) {
    s32 status;

    if (func_00150550()) {
        return 43;
    }
    status = func_0014F0A8();
    if (func_00150590()) {
        return 43;
    }
    return status;
}
/* localdecomp:end func_0014B118 */

/* localdecomp:start func_0014B160 */
s32 func_0014B160(void *connection) {
    s32 status;

    if (func_00150550()) {
        return 43;
    }
    status = func_0014F298(connection);
    if (func_00150590()) {
        return 43;
    }
    return status;
}
/* localdecomp:end func_0014B160 */

/* localdecomp:start func_0014B1B8 */
s32 func_0014B1B8(void *connection) {
    s32 status;

    if (func_00150550()) {
        return 43;
    }
    status = D_001A1B70->leave(connection);
    if (func_00150590()) {
        return 43;
    }
    return status;
}
/* localdecomp:end func_0014B1B8 */

/* localdecomp:start func_0014B218 */
s32 func_0014B218(void *connection) {
    s32 status;

    if (func_00150550()) {
        return 43;
    }
    status = func_0014F2C8(connection);
    if (func_00150590()) {
        return 43;
    }
    return status;
}
/* localdecomp:end func_0014B218 */

/* localdecomp:start func_0014B270 */
s32 func_0014B270(void *connection, void *options) {
    s32 status;

    if (func_00150550()) {
        return 43;
    }
    status = D_001A1B68->configure(connection, options);
    if (func_00150590()) {
        return 43;
    }
    return status;
}
/* localdecomp:end func_0014B270 */

LINKER_REMNANT("asm/mp_core/remnants", func_0014B2E0);
