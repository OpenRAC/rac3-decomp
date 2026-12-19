#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef union {
    double value;
    struct {
        u32 lsw;
        u32 msw;
    } parts;
} Dbl_11FA68;
extern const double D_001B3660; /* tiny, 1.0e-300 */
extern const double D_001B3668; /* huge, 1.0e+300 */
extern double func_0011F998(double, double);

/* localdecomp:start func_0011FA68 */
double func_0011FA68(double x, s32 n) {
    s32 k, hx, lx;

    do {
        Dbl_11FA68 ew_u;
        ew_u.value = x;
        hx = ew_u.parts.msw;
        lx = ew_u.parts.lsw;
    } while (0);
    k = (hx & 0x7ff00000) >> 20;
    if (k == 0) {
        if ((lx | (hx & 0x7fffffff)) == 0)
            return x;
        x *= 1.80143985094819840000e+16;
        do {
            Dbl_11FA68 gh_u;
            gh_u.value = x;
            hx = gh_u.parts.msw;
        } while (0);
        k = ((hx & 0x7ff00000) >> 20) - 54;
        if (n < -50000)
            return x * D_001B3660;
    }
    if (k == 0x7ff)
        return x + x;
    k = k + n;
    if (k > 0x7fe)
        return func_0011F998(D_001B3668, x) * D_001B3668;
    if (k > 0) {
        do {
            Dbl_11FA68 sh_u;
            sh_u.value = x;
            sh_u.parts.msw = (hx & 0x800fffff) | (k << 20);
            x = sh_u.value;
        } while (0);
        return x;
    }
    if (k <= -54) {
        if (n > 50000)
            return func_0011F998(D_001B3668, x) * D_001B3668;
        else
            return func_0011F998(D_001B3660, x) * D_001B3660;
    }
    k += 54;
    do {
        Dbl_11FA68 sh_u;
        sh_u.value = x;
        sh_u.parts.msw = (hx & 0x800fffff) | (k << 20);
        x = sh_u.value;
    } while (0);
    return x * 5.55111512312578270212e-17;
}
/* localdecomp:end func_0011FA68 */
TEXT_FILL(1);
