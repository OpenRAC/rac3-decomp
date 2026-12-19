#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_001532E0(DmeTime *timer, u32 *elapsed);
/* --- end of declarations from other files --- */

/* localdecomp:start func_001532E0 */
extern s32 func_00153300(DmeTime *, u32 *);
s32 func_001532E0(DmeTime *start, u32 *out)
{
    return func_00153300(start, out);
}
/* localdecomp:end func_001532E0 */
