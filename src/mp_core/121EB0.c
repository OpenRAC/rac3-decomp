#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern u8 *D_0019D880;
extern char *func_00121ED0(char *, const char *, char **);

/* localdecomp:start func_00121EB0 */
char *func_00121EB0(char *s, const char *delim) {
    return func_00121ED0(s, delim, (char **)(D_0019D880 + 0x5C));
}
/* localdecomp:end func_00121EB0 */
