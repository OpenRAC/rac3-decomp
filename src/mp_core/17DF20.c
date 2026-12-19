#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern char *func_00120D28(char *, const char *, u32);
extern char D_001A30E8[];

/* localdecomp:start func_0017DF20 */
s32 func_0017DF20(char *key) {
    if (!D_001A30E8[0]) {
        return -11;
    }
    func_00120D28(key, D_001A30E8, 17);
    return 0;
}
/* localdecomp:end func_0017DF20 */
