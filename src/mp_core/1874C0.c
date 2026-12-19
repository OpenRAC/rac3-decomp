#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00187640(f32 *, s32, s32, s32, s32 *, s32 *);
extern void func_001874C0(f32 *, s32, f32 *, f32 *, f32 *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_001874C0 */
void func_001874C0(f32 *corr, s32 order, f32 *coeff, f32 *reflection, f32 *residual)
{
    f32 scratch[20];
    f32 *next;
    f32 *prev;
    f32 error = corr[0];
    s32 i;
    s32 j;

    if (error == 0.0f) {
        error = 1.0e-37f;
    }
    /* Alternate the two buffers so the final iteration writes to the output. */
    if (order & 1) {
        next = coeff;
        coeff = scratch;
    } else {
        next = scratch;
    }
    next[0] = 1.0f;
    coeff[0] = 1.0f;
    for (i = 0; i < order; i++) {
        f32 k = 0.0f;
        s32 m;

        for (m = 0; m <= i; m++) {
            k += coeff[m] * corr[i + 1 - m];
        }
        k /= error;
        if (k > 0.9999f) {
            k = 0.9999f;
        }
        if (k < -0.9999f) {
            k = -0.9999f;
        }
        prev = coeff;
        coeff = next;
        next = prev;
        *reflection++ = k;
        coeff[i + 1] = -k;
        for (j = 1, m = i; j <= i; j++, m--) {
            coeff[j] = next[j] - k * next[m];
        }
        error *= 1.0f - k * k;
    }
    *residual = error;
}
/* localdecomp:end func_001874C0 */

/* localdecomp:start func_00187640 */
void func_00187640(f32 *energy, s32 start, s32 end, s32 limit, s32 *indices, s32 *count)
{
    s32 n = 0;

    start++;
    end--;
    for (; start < end; start++) {
        if (energy[start] >= energy[start - 1] && energy[start] > energy[start + 1]) {
            *indices++ = start;
            start++;
            n++;
            if (n == limit) {
                break;
            }
        }
    }
    *count = n;
}
/* localdecomp:end func_00187640 */

extern s32 func_00187868(f32 *, f32 *, f32 *, s32, f32, f32 *, f32 *, s32);
extern f32 func_00184C40(f32);
extern f32 func_00184C60(f32);

/* localdecomp:start func_001876C0 */
void func_001876C0(f32 *spectrum, f32 *peaks, f32 *positions, s32 count, f32 width,
                   f32 *out, s32 limit)
{
    f32 levels[100];
    f32 bins[256];
    s32 n = func_00187868(spectrum, peaks, positions, count, width, levels, bins, limit);
    s32 i = 0;
    s32 end = 0;
    s32 j;
    s32 start;
    f32 level = func_00184C60(func_00184C40(levels[0]) + (-0.05f));
    f32 previous = 0.0f;

    for (j = 0; j < n; j++) {
        f32 bin = bins[j];
        start = end;
        end = (s32)((previous + bin) * 0.5f + 0.5f);
        for (i = start; i < end; i++) {
            out[i] = level;
        }
        level = levels[j];
        previous = bin;
    }
    end += (s32)width;
    if (end > 256) {
        end = 256;
    }
    for (j = i; j < end; j++) {
        out[j] = level;
    }
    for (j = end; j < 256; j++) {
        out[j] = out[j - 1] * 0.999f;
    }
}
/* localdecomp:end func_001876C0 */

/* localdecomp:start func_00187868 */
s32 func_00187868(f32 *spectrum, f32 *peaks, f32 *positions, s32 count, f32 width,
                  f32 *levels, f32 *bins, s32 limit)
{
    f32 half = width * 0.5f;
    f32 low = half;
    f32 high = half + width;
    s32 n = 0;
    s32 start = 0;
    s32 i;

    while (positions[start] < low && start < count) {
        start++;
    }
    while (low < 256.0f - half && n < limit) {
        f32 best = 0.0f;

        if (start < count) {
            for (i = start; positions[i] < high && i < count; i++) {
                if (peaks[i] > best) {
                    best = peaks[i];
                    start = i;
                }
            }
        }
        if (best > 0.0f) {
            levels[n] = best;
            bins[n] = positions[start];
        } else {
            i = (s32)((low + high) * 0.5f + 0.5f);
            levels[n] = spectrum[i] + 1.0e-6f;
            bins[n] = i;
        }
        low = bins[n] + half;
        high = low + width;
        if (high > 256.0f) {
            high = 256.0f;
        }
        n++;
        while (positions[start] < low && start < count) {
            start++;
        }
    }
    return n;
}
/* localdecomp:end func_00187868 */

extern void func_00184B70(const f32 *, const f32 *, s32, f32 *);
extern void func_00187640(f32 *, s32, s32, s32, s32 *, s32 *);
extern f32 func_00187DA0(f32, f32, f32, f32 *);

/* localdecomp:start func_00187A70 */
void func_00187A70(f32 *real, f32 *imag, f32 *energy, f32 *peaks, f32 *positions,
                   s32 *count, s32 limit)
{
    s32 indices[100];
    s32 i;

    func_00184B70(real, imag, 256, energy);
    func_00187640(energy, 0, 256, limit, indices, count);
    for (i = 0; i < *count; i++) {
        s32 k = indices[i];
        positions[i] = k + func_00187DA0(energy[k - 1], energy[k], energy[k + 1], &peaks[i]);
    }
    if (*count < 4) {
        f32 step = 7.0f;
        f32 bin = step;
        s32 j = 7;

        /* Use every seventh bin when there are too few peaks to interpolate. */
        for (limit = 0; limit < 36; limit++) {
            positions[limit] = bin;
            bin += step;
            peaks[limit] = energy[j];
            j += 7;
        }
        *count = limit;
    }
}
/* localdecomp:end func_00187A70 */
