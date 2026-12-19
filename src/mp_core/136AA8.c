#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern float func_00136B80(float);
extern f32 func_00136B80(f32);
extern f32 func_00136BA8(f32);
/* --- end of declarations from other files --- */

typedef union {
    f32 value;
    u32 word;
} Flt_136AA8;

extern s32 func_00135A58(f32, f32 *);
extern f32 func_00135ED8(f32, f32);
extern f32 func_00136890(f32, f32, s32);

/* localdecomp:start func_00136AA8 */
f32 func_00136AA8(f32 x) {
    f32 y[2], z = 0.0f;
    s32 n, ix;
    do {
        Flt_136AA8 gf_u;
        gf_u.value = x;
        ix = gf_u.word;
    } while (0);
    ix &= 0x7fffffff;
    if (ix <= 0x3f490fd8) {
        return func_00135ED8(x, z);
    } else {
        n = func_00135A58(x, y);
        switch (n & 3) {
        case 0:
            return func_00135ED8(y[0], y[1]);
        case 1:
            return -func_00136890(y[0], y[1], 1);
        case 2:
            return -func_00135ED8(y[0], y[1]);
        default:
            return func_00136890(y[0], y[1], 1);
        }
    }
}
/* localdecomp:end func_00136AA8 */
TEXT_FILL(1);
/* localdecomp:start func_00136B80 */
f32 func_00136B80(f32 x) {
    u32 ix;
    do {
        Flt_136AA8 gf_u;
        gf_u.value = x;
        ix = gf_u.word;
    } while (0);
    do {
        Flt_136AA8 sf_u;
        sf_u.word = ix & 0x7fffffff;
        x = sf_u.value;
    } while (0);
    return x;
}
/* localdecomp:end func_00136B80 */
/* localdecomp:start func_00136BA8 */
f32 func_00136BA8(f32 x) {
    s32 i0, j0;
    u32 i, ix;
    do {
        Flt_136AA8 gf_u;
        gf_u.value = x;
        i0 = gf_u.word;
    } while (0);
    ix = i0 & 0x7fffffff;
    j0 = (ix >> 23) - 0x7f;
    if (j0 < 23) {
        if (j0 < 0) {
            if (1.0e30f + x > 0.0f) {
                if (i0 >= 0) {
                    i0 = 0;
                } else if (!(ix < 0x00800000)) {
                    i0 = 0xbf800000;
                }
            }
        } else {
            i = 0x007fffff >> j0;
            if ((i0 & i) == 0)
                return x;
            if (1.0e30f + x > 0.0f) {
                if (i0 < 0)
                    i0 += 0x00800000 >> j0;
                i0 &= ~i;
            }
        }
    } else {
        return x;
    }
    do {
        Flt_136AA8 sf_u;
        sf_u.word = i0;
        x = sf_u.value;
    } while (0);
    return x;
}
/* localdecomp:end func_00136BA8 */
