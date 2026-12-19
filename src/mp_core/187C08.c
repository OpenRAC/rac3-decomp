#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern f32 func_00187DA0(f32, f32, f32, f32 *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00187C08 */
void func_00187C08(f32 *levels, f32 *bins, s32 count, f32 *weights, f32 *distances,
                   s32 *size, s32 limit, f32 range)
{
    s32 n = 0;
    s32 length;
    s32 i;

    /* The caller also supplies 54.4f in f12. The peak spacing calculation ignores it. */
    length = limit < count ? limit : count;
    for (i = 0; i < length; i++) {
        weights[n] = levels[i];
        distances[n] = bins[i];
        n++;
    }
    length = limit - n < count - 1 ? limit - n : count - 1;
    for (i = 0; i < length; i++) {
        weights[n] = levels[i + 1] * levels[i];
        distances[n] = bins[i + 1] - bins[i];
        n++;
    }
    length = limit - n < count - 2 ? limit - n : count - 2;
    for (i = 0; i < length; i++) {
        weights[n] = levels[i + 2] * levels[i];
        distances[n] = bins[i + 2] - bins[i];
        n++;
    }
    *size = n;
    if (n >= 10) {
        s32 keep = 0;
        for (i = 0; i < n; i++) {
            if (weights[i] > 0.05f) {
                weights[keep] = weights[i];
                distances[keep] = distances[i];
                keep++;
            }
        }
        *size = keep;
    }
}
/* localdecomp:end func_00187C08 */

/* localdecomp:start func_00187DA0 */
f32 func_00187DA0(f32 left, f32 center, f32 right, f32 *peak)
{
    f32 a = (left + right) * 0.5f - center;
    f32 b = (right - left) * 0.5f;
    f32 x;

    if (a != 0.0f) {
        x = -b / (a + a);
    } else {
        x = 0.0f;
    }
    *peak = (a * x + b) * x + center;
    return x;
}
/* localdecomp:end func_00187DA0 */

extern s32 D_0024078C;
extern void func_00189E30(f32 *, f32 *);
extern f32 func_00184C60(f32);
extern void *func_00184F30(void *, s32, s32);
extern void func_001848F8(f32 *, f32 *, s32);
extern void func_00183EE8(f32 *, f32 *, s32);
extern void func_001874C0(f32 *, s32, f32 *, f32 *, f32 *);
extern f32 func_00184C40(f32);

/* localdecomp:start func_00187E00 */
void func_00187E00(f32 *spectrum, s32 order, f32 *gain, f32 *coeff, f32 *reflection)
{
    f32 corr[16];
    f32 real[65];
    f32 imag[65];
    f32 residual;
    f32 *src;
    f32 *realBin;
    f32 *out;
    f32 *imagBin;
    s32 pairs;
    s32 i;

    func_00189E30(spectrum, spectrum);
    src = spectrum;
    realBin = real;
    for (i = 252; i >= 0; i -= 4) {
        *realBin++ = func_00184C60(*src);
        src += 4;
    }
    *realBin = func_00184C60(spectrum[255]);
    func_00184F30(imag, 0, sizeof(imag));
    if (D_0024078C > 0) {
        func_001848F8(real, imag, 128);
    } else {
        func_00183EE8(real, imag, 128);
    }
    realBin = real;
    imagBin = imag;
    out = corr;
    *out++ = *realBin++ * 0.0078125f;
    *out++ = *imagBin++ * 0.0078125f * 0.999999f;
    pairs = order >> 1;
    for (i = 0; i < pairs; i++) {
        *out++ = *realBin++ * 0.0078125f * 0.999999f;
        *out++ = *imagBin++ * 0.0078125f * 0.999999f;
    }
    if ((pairs << 1) != order) {
        *out = *realBin * 0.0078125f * 0.999999f;
    }
    func_001874C0(corr, order, coeff, reflection, &residual);
    *gain = func_00184C40(residual) * 0.5f;
}
/* localdecomp:end func_00187E00 */
TEXT_PADDING(2);
