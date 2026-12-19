#include "structs/mp_stdio.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void *D_0019D880[];
extern StdioFile *func_0011AE88(StdioState *, const char *, const char *);

/* localdecomp:start func_0011AF68 */
StdioFile *func_0011AF68(const char *path, const char *mode) {
    return func_0011AE88(D_0019D880[0], path, mode);
}
/* localdecomp:end func_0011AF68 */
TEXT_FILL(1);
