#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern char *func_00121ED0(char *, const char *, char **);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00121ED0 */
char *func_00121ED0(char *s, const char *delim, char **last) {
    const char *spanp;
    int c, sc;
    char *tok;

    if (s == 0 && (s = *last) == 0) {
        return 0;
    }

again:
    c = *s++;
    for (spanp = delim; (sc = *spanp++) != 0; ) {
        if (c == sc)
            goto again;
    }
    if (c == 0) {
        *last = 0;
        return 0;
    }
    tok = s - 1;
    for (;;) {
        c = *s++;
        spanp = delim;
        do {
            if ((sc = *spanp++) == c) {
                if (c == 0)
                    s = 0;
                else
                    s[-1] = 0;
                *last = s;
                return tok;
            }
        } while (sc != 0);
    }
}
/* localdecomp:end func_00121ED0 */
