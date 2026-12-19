#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern f64 func_00121E88(const char *, char **);
/* --- end of declarations from other files --- */

extern void *D_0019D880[];
extern f64 func_00120F70(void *, const char *, char **);

/* localdecomp:start func_00121E88 */
f64 func_00121E88(const char *text, char **end) {
    return func_00120F70(D_0019D880[0], text, end);
}
/* localdecomp:end func_00121E88 */
