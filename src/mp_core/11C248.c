#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0011C248 */
extern s32 D_0023FFD0[];
long func_0011C248(void *ptr, s32 fd, s32 off, s32 whence) {
    extern long func_00126950();
    long r;
    D_0023FFD0[0] = 0;
    r = func_00126950(fd, off, whence);
    if (r == -1 && D_0023FFD0[0] != 0) {
        *(s32 *)ptr = D_0023FFD0[0];
    }
    return r;
}
/* localdecomp:end func_0011C248 */
