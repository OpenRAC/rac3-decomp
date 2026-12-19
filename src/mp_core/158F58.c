#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00158F58(XmlParser *, s32 *);
/* --- end of declarations from other files --- */

extern u32 func_00159408(XmlSession *);

/* localdecomp:start func_00158F58 */
s32 func_00158F58(XmlParser *context, s32 *out) {
    if (!context) {
        return 5;
    }
    if (!out) {
        return 5;
    }
    *out = func_00159408(context->session);
    return 0;
}
/* localdecomp:end func_00158F58 */
TEXT_PADDING(2);
