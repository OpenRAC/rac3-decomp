#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */


extern StreamApi *D_001A1B68;
extern SessionApi *D_001A1B70;
extern s32 func_00150550(void);
extern s32 func_00150590(void);

/* localdecomp:start func_0014B2E8 */
s32 func_0014B2E8(void *connection, s32 stream, void *out) {
    s32 status;

    if (func_00150550()) {
        return 43;
    }
    status = D_001A1B68->getStream(connection, stream, out);
    if (func_00150590()) {
        return 43;
    }
    return status;
}
/* localdecomp:end func_0014B2E8 */

/* localdecomp:start func_0014B368 */
s32 func_0014B368(void *connection, s32 stream) {
    s32 status;

    if (func_00150550()) {
        return 43;
    }
    status = D_001A1B68->stopStream(connection, stream);
    if (func_00150590()) {
        return 43;
    }
    return status;
}
/* localdecomp:end func_0014B368 */

/* localdecomp:start func_0014B3D8 */
s32 func_0014B3D8(void *connection, void *out) {
    s32 status;

    if (func_00150550()) {
        return 43;
    }
    status = D_001A1B68->getStatus(connection, out);
    if (func_00150590()) {
        return 43;
    }
    return status;
}
/* localdecomp:end func_0014B3D8 */

/* localdecomp:start func_0014B448 */
s32 func_0014B448(void *connection, void *options) {
    s32 status;

    if (func_00150550()) {
        return 43;
    }
    status = D_001A1B70->join(connection, options);
    if (func_00150590()) {
        return 43;
    }
    return status;
}
/* localdecomp:end func_0014B448 */

LINKER_REMNANT("asm/mp_core/remnants", func_0014B4B8);
