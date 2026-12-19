#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern float func_00135E08(float);
/* --- end of declarations from other files --- */

typedef union {
    f32 value;
    u32 word;
} Flt_135A58;

extern s32 D_001B4E50[];
extern s32 D_001B5168[];
extern f32 func_00136B80(f32);
extern s32 func_00136028(f32 *, f32 *, s32, s32, s32, const s32 *);

/* localdecomp:start func_00135A58 */
s32 func_00135A58(f32 x, f32 *y) {
    f32 z, w, t, r, fn;
    f32 tx[3];
    s32 i, j, n, ix, hx;
    s32 e0, nx;

    do {
        Flt_135A58 gf_u;
        gf_u.value = x;
        hx = gf_u.word;
    } while (0);
    ix = hx & 0x7fffffff;
    if (ix <= 0x3f490fd8) {
        y[0] = x;
        y[1] = 0;
        return 0;
    }
    if (ix < 0x4016cbe4) {
        if (hx > 0) {
            z = x - 1.5707855225e+00f;
            if ((ix & 0xfffffff0) != 0x3fc90fd0) {
                y[0] = z - 1.0804334124e-05f;
                y[1] = (z - y[0]) - 1.0804334124e-05f;
            } else {
                z -= 1.0804273188e-05f;
                y[0] = z - 6.0770999344e-11f;
                y[1] = (z - y[0]) - 6.0770999344e-11f;
            }
            return 1;
        } else {
            z = x + 1.5707855225e+00f;
            if ((ix & 0xfffffff0) != 0x3fc90fd0) {
                y[0] = z + 1.0804334124e-05f;
                y[1] = (z - y[0]) + 1.0804334124e-05f;
            } else {
                z += 1.0804273188e-05f;
                y[0] = z + 6.0770999344e-11f;
                y[1] = (z - y[0]) + 6.0770999344e-11f;
            }
            return -1;
        }
    }
    if (ix <= 0x43490f80) {
        t = func_00136B80(x);
        n = (s32)(t * 6.3661980629e-01f + 0.5f);
        fn = (f32)n;
        r = t - fn * 1.5707855225e+00f;
        w = fn * 1.0804334124e-05f;
        if (n < 32 && (ix & 0xffffff00) != D_001B5168[n - 1]) {
            y[0] = r - w;
        } else {
            u32 high;
            j = ix >> 23;
            y[0] = r - w;
            do {
                Flt_135A58 gf_u;
                gf_u.value = y[0];
                high = gf_u.word;
            } while (0);
            i = j - ((high >> 23) & 0xff);
            if (i > 8) {
                t = r;
                w = fn * 1.0804273188e-05f;
                r = t - w;
                w = fn * 6.0770999344e-11f - ((t - r) - w);
                y[0] = r - w;
                do {
                    Flt_135A58 gf_u;
                    gf_u.value = y[0];
                    high = gf_u.word;
                } while (0);
                i = j - ((high >> 23) & 0xff);
                if (i > 25) {
                    t = r;
                    w = fn * 6.0770943833e-11f;
                    r = t - w;
                    w = fn * 6.1232342629e-17f - ((t - r) - w);
                    y[0] = r - w;
                }
            }
        }
        y[1] = (r - y[0]) - w;
        if (hx < 0) {
            y[0] = -y[0];
            y[1] = -y[1];
            return -n;
        } else
            return n;
    }
    if (!1) {
        y[0] = y[1] = x - x;
        return 0;
    }
    e0 = (s32)((ix >> 23) - 134);
    do {
        Flt_135A58 sf_u;
        sf_u.word = ix - ((s32)(e0 << 23));
        z = sf_u.value;
    } while (0);
    for (i = 0; i < 2; i++) {
        tx[i] = (f32)((s32)(z));
        z = (z - tx[i]) * 2.5600000000e+02f;
    }
    tx[2] = z;
    nx = 3;
    while (tx[nx - 1] == 0.0f)
        nx--;
    n = func_00136028(tx, y, e0, nx, 2, D_001B4E50);
    if (hx < 0) {
        y[0] = -y[0];
        y[1] = -y[1];
        return -n;
    }
    return n;
}
/* localdecomp:end func_00135A58 */
/* localdecomp:start func_00135E08 */
f32 func_00135E08(f32 x) {
    f32 z;
    u32 r, hx;
    s32 ix, s, q, m, t, i;

    do {
        Flt_135A58 gf_u;
        gf_u.value = x;
        ix = gf_u.word;
    } while (0);
    hx = ix & 0x7fffffff;

    if (hx < 0x00800000)
        return x;
    if (ix < 0)
        return (x - x) / (x - x);

    m = ix >> 23;
    if (0) {
        for (i = 0; (ix & 0x00800000) == 0; i++)
            ix <<= 1;
        m -= i - 1;
    }
    m -= 127;
    ix = (ix & 0x007fffff) | 0x00800000;
    if (m & 1)
        ix += ix;
    m >>= 1;

    ix += ix;
    q = s = 0;
    r = 0x01000000;

    while (r != 0) {
        t = s + r;
        if (t <= ix) {
            s = t + r;
            ix -= t;
            q += r;
        }
        ix += ix;
        r >>= 1;
    }

    if (ix != 0) {
        q += q & 1;
    }
    ix = (q >> 1) + 0x3f000000;
    ix += m << 23;
    do {
        Flt_135A58 sf_u;
        sf_u.word = ix;
        z = sf_u.value;
    } while (0);
    return z;
}
/* localdecomp:end func_00135E08 */
TEXT_FILL(1);
/* localdecomp:start func_00135ED8 */
f32 func_00135ED8(f32 x, f32 y) {
    f32 a, hz, z, r, qx;
    s32 ix;
    do {
        Flt_135A58 gf_u;
        gf_u.value = x;
        ix = gf_u.word;
    } while (0);
    ix &= 0x7fffffff;
    if (ix < 0x32000000) {
        if ((s32)x == 0)
            return 1.0f;
    }
    z = x * x;
    r = z * (4.1666667908e-02f + z * (-1.3888889225e-03f + z * (2.4801587642e-05f + z * (-2.7557314297e-07f + z * (2.0875723372e-09f + z * -1.1359647598e-11f)))));
    if (ix < 0x3e99999a)
        return 1.0f - (0.5f * z - (z * r - x * y));
    else {
        if (ix > 0x3f480000) {
            qx = 0.28125f;
        } else {
            do {
                Flt_135A58 sf_u;
                sf_u.word = ix - 0x01000000;
                qx = sf_u.value;
            } while (0);
        }
        hz = 0.5f * z - qx;
        a = 1.0f - qx;
        return a - (hz - (z * r - x * y));
    }
}
/* localdecomp:end func_00135ED8 */
