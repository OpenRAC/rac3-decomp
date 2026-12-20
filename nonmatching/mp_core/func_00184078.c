/* PAL mp_core near miss for src/mp_core/183F50.c, flags `-O2 -G8 -mno-check-zero-division` (the
 * file's). 36 differing words (tools/check.py), all in the loop body's order: the code before the
 * loop matches. The voice codec's real-FFT split: the first pair, then the doubled middle bin, then
 * the twiddled pairs i and n - i (D_001BCE90 for n == 256, D_001BD288 otherwise).
 * Retail computes x's two products (dr * c, si * s) before y's and stores re[i] first. With the
 * stores through re and im all ordered (they may alias), gcc's first scheduling pass puts y first
 * (its value reaches the first store). Under -fargument-noalias the loop takes retail's shape
 * (loads, x before y) but for two swapped registers (c and bi) and the im[i] store moving ahead:
 * 37 words. Loading the twiddles first, computing ar + br first, writing y before x and two other
 * store orders all give the same 37. */
#include "common.h"

extern const f32 D_001BCE90[];
extern const f32 D_001BD288[];

void func_00184078(f32 *re, f32 *im, s32 n) {
    f32 *lr = re;
    f32 *li = im;
    f32 *hr = re + n;
    f32 *hi = im + n;
    const f32 *tw;
    f32 ar;
    f32 ai;
    f32 br;
    f32 bi;
    f32 c;
    f32 s;
    f32 dr;
    f32 si;
    f32 di;
    f32 sr;
    f32 x;
    f32 y;
    s32 i;

    ar = *lr;
    ai = *li;
    br = *hr;
    bi = *hi;
    hr--;
    hi--;
    *lr = (ar + br) - (ai + bi);
    lr++;
    *li = (ar - br) + (ai - bi);
    li++;
    if (n == 256) {
        tw = D_001BCE90;
    } else {
        tw = D_001BD288;
    }
    n >>= 1;
    re[n] += re[n];
    im[n] += im[n];
    for (i = 1; i < n; i++) {
        ar = *lr;
        ai = *li;
        br = *hr;
        bi = *hi;
        c = *tw++;
        s = *tw++;
        dr = ar - br;
        si = ai + bi;
        di = ai - bi;
        x = dr * c + si * s;
        y = si * c - dr * s;
        sr = ar + br;
        *lr++ = sr - y;
        *li++ = di + x;
        *hr-- = sr + y;
        *hi-- = -(di - x);
    }
}
