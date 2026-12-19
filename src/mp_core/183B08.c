#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00183B08(char *, s32, s32, char *);
/* --- end of declarations from other files --- */

extern char D_001BCE88[];
extern s32 func_00120048(char *, const char *, ...);

/* localdecomp:start func_00183B08 */
s32 func_00183B08(char *a, s32 b, s32 c, char *dst) {
    func_00120048(dst, D_001BCE88, a, b);
    return 0;
}
/* localdecomp:end func_00183B08 */
