/* Near miss of func_00183F50 (src/mp_core/183F50.c: real-FFT post-processing pass, the
   twiddle table D_001BCE90 for n == 256, else D_001BD288). Flags of the file's line
   (-O2 -G8 -mno-check-zero-division): 23 diff (tools/check.py --target mp_core, this draft in
   place of the INCLUDE_ASM; the prototype is the one 1848A0.c calls).
   What differs: only floating-point register choice. Retail loads im[0] into $f3 in the
   prologue (ours $f2); in the loop it computes ar - br into $f5 and ai + bi into $f0 (ours the
   other way round) and ai - bi into $f2 (ours $f3), so the products, sums and the four stores
   that follow use other registers, and one store is scheduled a slot later after the neg.s.
   Getting to 23 took loading ar, ai, bi, br in that order, the statements in the order c0,
   t2, s0, s1, t1, s2, and reading re[0]/im[0] into ar/ai in the prologue; other load and
   statement orders tried give more. */
#include "common.h"

extern f32 D_001BCE90[];
extern f32 D_001BD288[];

void func_00183F50(f32 *re, f32 *im, s32 n) {
    f32 *b;
    f32 *c;
    f32 *d;
    f32 *tw;
    f32 r;
    f32 i0;
    s32 i;
    f32 ar, br, ai, bi, c0, s0;
    f32 t1, t2, s1, s2, x, y;

    ar = re[0];
    ai = im[0];
    b = re + n;
    d = im + n;
    c = im + 1;
    re[0] = ar + ai;
    *b = ar - ai;
    re++;
    im[0] = 0;
    b--;
    *d = 0;
    d--;
    if (n == 256) {
        tw = D_001BCE90;
    } else {
        tw = D_001BD288;
    }
    n >>= 1;
    for (i = 1; i < n; i++) {
        ar = *re;
        ai = *c;
        bi = *d;
        br = *b;
        c0 = *tw++;
        t2 = (ai + bi) * 0.5f;
        s0 = *tw++;
        s1 = (ar + br) * 0.5f;
        t1 = (ar - br) * 0.5f;
        s2 = (ai - bi) * 0.5f;
        x = t1 * c0 - t2 * s0;
        y = t2 * c0 + t1 * s0;
        *re++ = s1 + y;
        *b-- = s1 - y;
        *c++ = s2 - x;
        *d-- = -(s2 + x);
    }
    im[i] = -im[i];
}
