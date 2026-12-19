#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef union {
    float value;
    u32 word;
} Flt_11FCA8;

extern float func_0011FCA8(float, float);

/* localdecomp:start func_0011FCA8 */
float func_0011FCA8(float x, float y) {
    u32 ix, iy;
    do {
        Flt_11FCA8 gf_u;
        gf_u.value = x;
        ix = gf_u.word;
    } while (0);
    do {
        Flt_11FCA8 gf_u;
        gf_u.value = y;
        iy = gf_u.word;
    } while (0);
    do {
        Flt_11FCA8 sf_u;
        sf_u.word = (ix & 0x7fffffff) | (iy & 0x80000000);
        x = sf_u.value;
    } while (0);
    return x;
}
/* localdecomp:end func_0011FCA8 */
TEXT_FILL(1);
/* localdecomp:start func_0011FCE8 */
float func_0011FCE8(float x, s32 n) {
    s32 k, ix;
    u32 hx;

    do {
        Flt_11FCA8 gf_u;
        gf_u.value = x;
        ix = gf_u.word;
    } while (0);
    hx = ix & 0x7fffffff;
    k = hx >> 23;
    if (hx < 0x00800000)
        return x;
    k = k + n;
    if (k > 0xff)
        return 1.0e+30f * func_0011FCA8(1.0e+30f, x);
    if (k > 0) {
        do {
            Flt_11FCA8 sf_u;
            sf_u.word = (ix & 0x807fffff) | (k << 23);
            x = sf_u.value;
        } while (0);
        return x;
    }
    if (n > 50000)
        return 1.0e+30f * func_0011FCA8(1.0e+30f, x);
    else
        return 1.0e-30f * func_0011FCA8(1.0e-30f, x);
}
/* localdecomp:end func_0011FCE8 */
