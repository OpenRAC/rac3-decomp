#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern double func_00136998(double);
/* --- end of declarations from other files --- */

typedef union {
    f32 value;
    u32 word;
} Flt_136890;


/* localdecomp:start func_00136890 */
f32 func_00136890(f32 x, f32 y, s32 iy) {
    f32 z, r, v;
    s32 ix;
    do {
        Flt_136890 gf_u;
        gf_u.value = x;
        ix = gf_u.word;
    } while (0);
    ix &= 0x7fffffff;
    if (ix < 0x32000000) {
        if ((s32)x == 0)
            return x;
    }
    z = x * x;
    v = z * x;
    r = 8.333334e-03f + z * (-1.9841270114e-04f + z * (2.7557314297e-06f + z * (-2.505076e-08f + z * 1.5896909e-10f)));
    if (iy == 0)
        return x + v * (-1.6666666e-01f + z * r);
    else
        return x - ((z * (0.5f * y - v * r) - y) - v * -1.6666666e-01f);
}
/* localdecomp:end func_00136890 */
TEXT_FILL(1);
/* localdecomp:start func_00136998 */
typedef union {
    double value;
    struct {
        u32 lsw;
        u32 msw;
    } parts;
} Dbl_136998;

double func_00136998(double x) {
    u32 high;
    do {
        Dbl_136998 gh_u;
        gh_u.value = x;
        high = gh_u.parts.msw;
    } while (0);
    do {
        Dbl_136998 sh_u;
        sh_u.value = x;
        sh_u.parts.msw = high & 0x7fffffff;
        x = sh_u.value;
    } while (0);
    return x;
}
/* localdecomp:end func_00136998 */
TEXT_FILL(1);
/* localdecomp:start func_001369D0 */
f32 func_001369D0(f32 x) {
    s32 i0, j0;
    u32 i, ix;
    do {
        Flt_136890 gf_u;
        gf_u.value = x;
        i0 = gf_u.word;
    } while (0);
    ix = i0 & 0x7fffffff;
    j0 = (ix >> 23) - 0x7f;
    if (j0 < 23) {
        if (j0 < 0) {
            if (1.0e30f + x > 0.0f) {
                if (i0 < 0) {
                    i0 = 0x80000000;
                } else if (!(ix < 0x00800000)) {
                    i0 = 0x3f800000;
                }
            }
        } else {
            i = 0x007fffff >> j0;
            if ((i0 & i) == 0)
                return x;
            if (1.0e30f + x > 0.0f) {
                if (i0 > 0)
                    i0 += 0x00800000 >> j0;
                i0 &= ~i;
            }
        }
    } else {
        return x;
    }
    do {
        Flt_136890 sf_u;
        sf_u.word = i0;
        x = sf_u.value;
    } while (0);
    return x;
}
/* localdecomp:end func_001369D0 */
