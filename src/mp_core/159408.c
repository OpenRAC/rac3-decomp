#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern u32 func_00159408(XmlSession *);
/* --- end of declarations from other files --- */

extern const char D_001B8690[];
extern const char D_001B86C8[];
extern const char D_001B87D0[];
extern s32 func_0011E718(const char *format, ...);

/* localdecomp:start func_00159408 */
u32 func_00159408(XmlSession *session) {
    if (!session) {
        func_0011E718(D_001B8690, D_001B86C8, 389, D_001B87D0);
        return 0;
    }
    return session->state == 26;
}
/* localdecomp:end func_00159408 */
