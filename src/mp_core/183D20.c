#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00183D20 */
extern void func_00183E38(f32 *real, f32 *imag, s32 size);

/* Splits interleaved samples into the real and imaginary FFT inputs: the first quarter of the
 * pairs at the end of the first half, the rest from the start, then zeros. */
void func_00183D20(f32 *samples, s32 count, s32 bits, f32 *real, f32 *imag)
{
    s32 quarter = count >> 2;
    s32 half = count >> 1;
    s32 size = 1 << bits;
    f32 *re = &real[256 - quarter];
    f32 *im = &imag[256 - quarter];
    s32 i;
    s32 n;

    for (i = 0; i < quarter; i++) {
        *re++ = *samples++;
        *im++ = *samples++;
    }
    re = real;
    im = imag;
    n = (count - quarter * 2) >> 1;
    for (i = 0; i < n; i++) {
        *re++ = *samples++;
        *im++ = *samples++;
    }
    if (count != half * 2) {
        *re++ = *samples;
        *im++ = 0.0f;
        i++;
    }
    for (; i < 256 - quarter; i++) {
        *re++ = 0.0f;
        *im++ = 0.0f;
    }
    func_00183E38(real, imag, size);
}
/* localdecomp:end func_00183D20 */
