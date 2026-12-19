#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern const char D_001B8690[];
extern const char D_001B86C8[];
extern const char D_001B87D0[];
extern s32 func_0011E718(const char *format, ...);

/* localdecomp:start func_00159298 */
s32 func_00159298(XmlSession *session, s32 value) {
    if (!session) {
        func_0011E718(D_001B8690, D_001B86C8, 328, D_001B87D0);
        return 3;
    }
    session->field8c18 = value;
    return 0;
}
/* localdecomp:end func_00159298 */

/* localdecomp:start func_001592F0 */
s32 func_001592F0(XmlSession *session, s32 value) {
    if (!session) {
        func_0011E718(D_001B8690, D_001B86C8, 343, D_001B87D0);
        return 3;
    }
    session->field8c24 = value;
    return 0;
}
/* localdecomp:end func_001592F0 */

/* localdecomp:start func_00159348 */
s32 func_00159348(XmlSession *session, s32 value) {
    if (!session) {
        func_0011E718(D_001B8690, D_001B86C8, 358, D_001B87D0);
        return 3;
    }
    session->field8c28 = value;
    return 0;
}
/* localdecomp:end func_00159348 */
