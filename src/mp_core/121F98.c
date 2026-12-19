#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern const u8 D_001B3330[]; /* _ctype_ */

/* localdecomp:start func_00121F98 */
long func_00121F98(s32 *rptr, const char *nptr, char **endptr, s32 base) {
    const char *s = nptr;
    unsigned long acc;
    s32 c;
    unsigned long cutoff;
    s32 neg = 0, any, cutlim;

    do {
        c = *s++;
    } while ((D_001B3330 + 1)[c] & 8);
    if (c == '-') {
        neg = 1;
        c = *s++;
    } else if (c == '+')
        c = *s++;
    if ((base == 0 || base == 16) && c == '0' && (*s == 'x' || *s == 'X')) {
        c = s[1];
        s += 2;
        base = 16;
    }
    if (base == 0)
        base = c == '0' ? 8 : 10;
    cutoff = neg ? -(unsigned long)(-0x7fffffffffffffffL - 1) : 0x7fffffffffffffffL;
    cutlim = cutoff % (unsigned long)base;
    cutoff /= (unsigned long)base;
    for (acc = 0, any = 0;; c = *s++) {
        if ((D_001B3330 + 1)[c] & 4)
            c -= '0';
        else if ((D_001B3330 + 1)[c] & 3)
            c -= ((D_001B3330 + 1)[c] & 1) ? 'A' - 10 : 'a' - 10;
        else
            break;
        if (c < base) {
            if (any < 0 || acc > cutoff || (acc == cutoff && c > cutlim))
                any = -1;
            else {
                any = 1;
                acc *= base;
                acc += c;
            }
        } else
            break;
    }
    if (any < 0) {
        acc = neg ? (-0x7fffffffffffffffL - 1) : 0x7fffffffffffffffL;
        *rptr = 34;
    } else if (neg)
        acc = -acc;
    if (endptr != 0)
        *endptr = (char *)(any ? s - 1 : nptr);
    return acc;
}
/* localdecomp:end func_00121F98 */
