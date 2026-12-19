#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00127BC0 */
typedef s32 (*Out_127BC0)(s32, s32 *, s32);
extern double D_001B40F8;
extern double D_001B4100;
extern double D_001B4108;
extern char D_001B40E0[];
extern char D_001B40E8[];
extern char D_001B40F0[];
extern s32 func_00127B30(long);
extern s32 func_00128B58(Out_127BC0, s32, s32 *, char *, ...);

s32 func_00127BC0(Out_127BC0 out, s32 a1, s32 *a2, double value) {
    s32 exponent = 0;
    s32 n = 0;
    s32 digits;

    if (*a2 == 0) {
        return 0;
    }
    if (value < 0.0) {
        value = 0.0 - value;
        out(a1, a2, '-');
        *a2 -= 1;
        n = 1;
    }
    if (value < 0.1) {
        while (value < 0.1) {
            value *= 10.0;
            exponent--;
        }
    } else if (value >= 1.0) {
        while (value >= 1.0) {
            value /= 10.0;
            exponent++;
        }
    }
    digits = func_00127B30((unsigned long)(value * 1000000.0));
    n += func_00128B58(out, a1, a2, D_001B40E0, digits);
    if (exponent >= 0) {
        n += func_00128B58(out, a1, a2, D_001B40E8, exponent);
    } else {
        n += func_00128B58(out, a1, a2, D_001B40F0, exponent);
    }
    return n;
}
/* localdecomp:end func_00127BC0 */
