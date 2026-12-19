#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern SessionApi *D_001A1B70;
extern s32 func_00150550(void);
extern s32 func_00150590(void);

/* localdecomp:start func_0016EE30 */
s32 func_0016EE30(s32 *id, const char *name, s32 size) {
    s32 result;

    if (func_00150550() != 0) {
        return 0x2B;
    }

    result = D_001A1B70->registerType(id, name, size);
    return func_00150590() != 0 ? 0x2B : result;
}
/* localdecomp:end func_0016EE30 */

/* localdecomp:start func_0016EEB0 */
s32 func_0016EEB0(s32 type, ObjectEvent create, ObjectUpdate update, ObjectEvent destroy) {
    s32 result;

    if (func_00150550() != 0) {
        return 43;
    }

    result = D_001A1B70->registerCallbacks(type, create, update, destroy);
    if (func_00150590() != 0) {
        return 43;
    }

    return result;
}
/* localdecomp:end func_0016EEB0 */

/* localdecomp:start func_0016EF40 */
s32 func_0016EF40(s32 target, s32 id) {
    s32 result;

    if (func_00150550() != 0) {
        return 0x2B;
    }

    result = D_001A1B70->sendObject(target, id);
    if (func_00150590() != 0) {
        return 0x2B;
    }

    return result;
}
/* localdecomp:end func_0016EF40 */

/* localdecomp:start func_0016EFB0 */
s32 func_0016EFB0(s32 *host, void *connection) {
    s32 result;

    if (func_00150550()) {
        return 0x2B;
    }

    result = D_001A1B70->getHost(host, connection);
    if (func_00150590()) {
        return 0x2B;
    }

    return result;
}
/* localdecomp:end func_0016EFB0 */
TEXT_FILL(1);
