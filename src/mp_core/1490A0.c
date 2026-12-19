#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 func_00148F98(void *, void *, s32 *, s32, void *);
extern s32 func_00149030(void *, void *, s32 *, s32, void *);

/* localdecomp:start func_001490A0 */
s32 func_001490A0(void *a, void *b, void *c, s32 d, void *e, u32 flags) {
    if (flags & 2) {
        return func_00148F98(a, b, c, d, e);
    }
    return func_00149030(a, b, c, d, e);
}
/* localdecomp:end func_001490A0 */
