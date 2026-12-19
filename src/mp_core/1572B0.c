#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern u32 func_00120884(const char *);
extern char *func_00120D28(char *, const char *, u32);

/* localdecomp:start func_001572B0 */
s32 func_001572B0(char *buf, u32 *offset, const char *str) {
    u32 len;

    len = func_00120884(str) + 1;
    if (*offset + len < 0x100) {
        func_00120D28(buf + *offset, str, len);
        *offset += len;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_001572B0 */
