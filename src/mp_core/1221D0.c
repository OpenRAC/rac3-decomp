#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern long func_001221D0(s32, s32, s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_001221D0 */
extern void *D_0019D880[];
extern long func_00121F98(void *, s32, s32, s32);

long func_001221D0(s32 s, s32 endp, s32 base)
{
    return func_00121F98(D_0019D880[0], s, endp, base);
}
/* localdecomp:end func_001221D0 */
TEXT_FILL(1);
