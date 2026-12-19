#include "structs/mp_voice_encoder.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00186738(f32 *, s32 *, s32, f32);
extern void func_00186180(f32 *, s32, f32, s32 *, s32 *);
/* --- end of declarations from other files --- */

/* These objects use the small-data area. Ps2EeAs needs their sizes before first use. */
__asm__(".extern D_00240878, 24");
__asm__(".extern D_00240890, 24");
__asm__(".extern D_002408A8, 32");
__asm__(".extern D_002408C8, 32");
__asm__(".extern D_002408E8, 32");
__asm__(".extern D_00240908, 32");
__asm__(".extern D_00240928, 32");
__asm__(".extern D_00240958, 8");

extern void func_00187640(f32 *, s32, s32, s32, s32 *, s32 *);
extern f32 func_001369D0(f32);
extern void func_00186380(f32 *, s32, f32 *, s32);
extern void func_001874C0(f32 *, s32, f32 *, f32 *, f32 *);
extern void func_00187BD0(const f32 *, f32 *, s32, f32);
extern void func_00186508(f32 *, s32, f32 *, s32);

/* localdecomp:start func_00186180 */
void func_00186180(f32 *energy, s32 count, f32 peak, s32 *indices, s32 *n)
{
    f32 coeff[8];
    f32 corr[8];
    f32 reflection[8];
    f32 power[88];
    f32 threshold;
    s32 order;
    s32 i;
    s32 keep;

    func_00187640(energy, 0, 87, 43, indices, n);
    order = (s32)func_001369D0(count * 5.0f / 86.0f);
    if (order > 7) {
        order = 7;
    }
    func_00186380(energy, count, corr, order);
    corr[0] *= 1.000001f;
    func_001874C0(corr, order, coeff, reflection, &threshold);
    func_00187BD0(coeff, coeff, order, 0.98f);
    func_00186508(coeff, order, power, count);
    threshold *= 0.2f;
    peak *= 0.00065536f;
    keep = 0;
    for (i = 0; i < *n; i++) {
        s32 k = indices[i];
        if (k < count && threshold <= energy[k] * power[k] && peak < energy[k]) {
            indices[keep++] = k;
        }
    }
    /* Leave four sentinels after the compacted list. */
    indices[keep] = 0x7FFF;
    indices[keep + 1] = 0x7FFF;
    indices[keep + 2] = 0x7FFF;
    indices[keep + 3] = 0x7FFF;
    *n = keep;
}
/* localdecomp:end func_00186180 */

extern s32 D_0024078C;
extern void *func_00184F30(void *, s32, s32);
extern void func_001848F8(f32 *, f32 *, s32);
extern void func_00183EE8(f32 *, f32 *, s32);

/* localdecomp:start func_00186380 */
void func_00186380(f32 *energy, s32 count, f32 *out, s32 order)
{
    f32 real[65];
    f32 imag[65];
    f32 *r;
    f32 *p;
    f32 fraction = (count * 0.015625f) * 32768.0f;
    s32 step = (s32)(fraction > 0.0f ? fraction + 0.5f : fraction - 0.5f);
    s32 length;
    s32 pairs;
    s32 i;

    length = order + 1;
    r = real;
    /* The DC and Nyquist bins are both zero. */
    *r++ = 0.0f;
    for (i = 1; i < 64; i++) {
        *r++ = energy[(i * step + 0x4000) >> 15];
    }
    *r = 0.0f;
    func_00184F30(imag, 0, sizeof(imag));
    if (D_0024078C > 0) {
        func_001848F8(real, imag, 128);
    } else {
        func_00183EE8(real, imag, 128);
    }

    r = real;
    p = imag;
    pairs = length >> 1;
    for (i = 0; i < pairs; i++) {
        *out++ = *r++ * 0.0078125f;
        *out++ = *p++ * 0.0078125f;
    }
    if ((pairs << 1) != length) {
        *out = *r * 0.0078125f;
    }
}
/* localdecomp:end func_00186380 */

extern void func_001848A0(f32 *, f32 *, s32);
extern void func_00183E90(f32 *, f32 *, s32);

/* localdecomp:start func_00186508 */
void func_00186508(f32 *coeff, s32 order, f32 *out, s32 count)
{
    f32 real[65];
    f32 imag[65];
    f32 *r = real;
    f32 *p = imag;
    s32 bin = (order + 1) >> 1;  /* Number of complete real/imaginary pairs. */
    s32 i;
    s32 step;
    s32 position;
    f32 fraction;
    f32 x;
    f32 y;

    for (i = 0; i < bin; i++) {
        *r++ = coeff[2 * i];
        *p++ = coeff[2 * i + 1];
    }
    if ((bin << 1) != order + 1) {
        *r++ = coeff[i * 2];
        *p++ = 0.0f;
        i++;
    }
    func_00184F30(r, 0, (65 - i) * sizeof(f32));
    func_00184F30(p, 0, (65 - i) * sizeof(f32));
    if (D_0024078C > 0) {
        func_001848A0(real, imag, 128);
    } else {
        func_00183E90(real, imag, 128);
    }

    /* Select the nearest bin using a 15-bit fractional position. */
    fraction = (64.0f / count) * 32768.0f;
    step = (s32)(fraction > 0.0f ? fraction + 0.5f : fraction - 0.5f);
    for (i = 0; i < count - 1; i++) {
        position = step * i + 0x4000;
        bin = position >> 15;
        x = real[bin];
        y = imag[bin];
        out[i] = x * x + y * y;
    }
    bin = (step * i + 0x4000) >> 15;
    if (bin >= 64) {
        out[i] = out[i - 1];
    } else {
        x = real[bin];
        y = imag[bin];
        out[i] = x * x + y * y;
    }
}
/* localdecomp:end func_00186508 */



extern f32 D_001BE818[];
extern f32 D_001BE848[];
extern f32 *D_00240878[6];
extern f32 *D_00240890[6];
extern Codebook D_002408A8;
extern Codebook D_002408C8;
extern Codebook D_002408E8;
extern Codebook D_00240908;
extern Codebook D_00240928;
extern SimpleBook *D_00240958[2];

extern void func_00186A08(const f32 *, s32, const f32 *, f32 *, s32);
extern void func_00186A78(s32 *, f32 *, s32, s32, const f32 *, const f32 *, s32,
                          const f32 *, const f32 *, s32, const s32 *);
extern s32 func_00186EC0(const f32 *, const f32 *, s32);
extern void func_00186F30(u32, const f32 *, u32, f32 *);

/* localdecomp:start func_00186738 */
void func_00186738(f32 *data, s32 *codes, s32 length, f32 factor)
{
    f32 work[12];
    f32 prediction[2];
    Codebook *books[4];
    f32 **matrices;
    f32 *mean;
    s32 fast = D_0024078C > 0;
    s32 candidates = 2;
    s32 i;
    s32 base;

    candidates = fast ? 1 : candidates;
    if (factor > 0.8f) {
        mean = D_001BE818;
        books[0] = &D_002408A8;
        matrices = D_00240878;
    } else {
        books[0] = &D_002408C8;
        mean = D_001BE848;
        matrices = D_00240890;
    }
    books[1] = &D_002408E8;
    books[2] = &D_00240908;
    books[3] = &D_00240928;

    for (i = 0; i < length; i++) {
        work[i] = data[i] - mean[i];
    }
    base = 0;
    /* Four two-stage searches followed by two single-table searches. */
    for (i = 0; i < 6; i++) {
        func_00186A08(work, base, matrices[i], prediction, 2);
        work[base] -= prediction[0];
        work[base + 1] -= prediction[1];
        if (i < 4) {
            Codebook *b = books[i];
            func_00186A78(codes + base, work + base, candidates, b->coarseCount,
                          b->coarse, b->rotation, b->fineCount, b->regular, b->special,
                          b->specialCount, b->list);
        } else {
            const SimpleBook *book = D_00240958[i - 4];
            codes[base] = func_00186EC0(work + base, book->table, book->count);
            codes[base + 1] = 0;
            func_00186F30(codes[base], D_00240958[i - 4]->table,
                          D_00240958[i - 4]->count, work + base);
        }
        work[base++] += prediction[0];
        work[base++] += prediction[1];
    }
    for (i = 0; i < length; i++) {
        data[i] = work[i] + mean[i];
    }
}
/* localdecomp:end func_00186738 */

/* localdecomp:start func_00186A08 */
void func_00186A08(const f32 *vector, s32 width, const f32 *matrix, f32 *output, s32 rows)
{
    s32 i;
    s32 j;

    for (i = 0; i < rows; i++) {
        const f32 *row = matrix + i * width;
        f32 sum = 0.0f;
        for (j = 0; j < width; j++) {
            sum += row[j] * vector[j];
        }
        output[i] = sum;
    }
}
/* localdecomp:end func_00186A08 */
