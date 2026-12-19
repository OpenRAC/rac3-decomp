#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0011F178 */
extern s32 D_0023FFD0[];
extern s32 func_001268A8();

long func_0011F178(void *ptr, s32 fd, void *buf, s32 cnt)
{
    long ret;

    D_0023FFD0[0] = 0;
    if ((ret = func_001268A8(fd, buf, cnt)) == -1 && D_0023FFD0[0] != 0) {
        *(s32 *)ptr = D_0023FFD0[0];
    }
    return ret;
}
/* localdecomp:end func_0011F178 */
