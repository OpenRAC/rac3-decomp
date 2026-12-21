#include "structs/mp_voice_encoder.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void voice_quantize_spectrum(f32 *, s32 *, s32, f32);
extern void voice_select_spectral_peaks(f32 *, s32, f32, s32 *, s32 *);
/* --- end of declarations from other files --- */

/* These objects use the small-data area. Ps2EeAs needs their sizes before first use. */
__asm__(".extern voice_strong_predictors, 24");
__asm__(".extern voice_weak_predictors, 24");
__asm__(".extern voice_strong_first_book, 32");
__asm__(".extern voice_weak_first_book, 32");
__asm__(".extern voice_second_pair_book, 32");
__asm__(".extern voice_third_pair_book, 32");
__asm__(".extern voice_fourth_pair_book, 32");
__asm__(".extern voice_simple_books, 8");

extern void voice_find_local_peaks(f32 *, s32, s32, s32, s32 *, s32 *);
extern f32 func_001369D0(f32);
extern void voice_spectrum_correlation(f32 *, s32, f32 *, s32);
extern void voice_levinson_durbin(f32 *, s32, f32 *, f32 *, f32 *);
extern void voice_weight_predictor(const f32 *, f32 *, s32, f32);
extern void voice_prediction_power(f32 *, s32, f32 *, s32);

/* localdecomp:start voice_select_spectral_peaks */
/* voice_select_spectral_peaks: Keep peaks among count energy bins above both the prediction floor
 * and a fraction of peak. Write indices and peakCount. */
void voice_select_spectral_peaks(f32 *energy, s32 count, f32 peak, s32 *indices, s32 *peakCount)
{
    f32 coeff[8];
    f32 corr[8];
    f32 reflection[8];
    f32 power[88];
    f32 threshold;
    s32 order;
    s32 i;
    s32 keep;

    voice_find_local_peaks(energy, 0, 87, 43, indices, peakCount);
    order = (s32)func_001369D0(count * 5.0f / 86.0f);
    if (order > 7) {
        order = 7;
    }
    voice_spectrum_correlation(energy, count, corr, order);
    corr[0] *= 1.000001f;
    voice_levinson_durbin(corr, order, coeff, reflection, &threshold);
    voice_weight_predictor(coeff, coeff, order, 0.98f);
    voice_prediction_power(coeff, order, power, count);
    threshold *= 0.2f;
    peak *= 0.00065536f;
    keep = 0;
    for (i = 0; i < *peakCount; i++) {
        s32 bin = indices[i];
        if (bin < count && threshold <= energy[bin] * power[bin] && peak < energy[bin]) {
            indices[keep++] = bin;
        }
    }
    /* Four sentinel indices let the pitch search read past the final peak. */
    indices[keep] = 0x7FFF;
    indices[keep + 1] = 0x7FFF;
    indices[keep + 2] = 0x7FFF;
    indices[keep + 3] = 0x7FFF;
    *peakCount = keep;
}
/* localdecomp:end voice_select_spectral_peaks */

extern s32 voice_vu_mode;
extern void *func_00184F30(void *, s32, s32);
extern void voice_vu_inverse_fft(f32 *, f32 *, s32);
extern void voice_inverse_real_fft(f32 *, f32 *, s32);

/* localdecomp:start voice_spectrum_correlation */
/* voice_spectrum_correlation: Resample count energy bins and invert a 128-point spectrum. Write
 * correlations for lags zero through order to out. */
void voice_spectrum_correlation(f32 *energy, s32 count, f32 *out, s32 order)
{
    f32 real[65];
    f32 imag[65];
    f32 *even;
    f32 *odd;
    f32 fraction = (count * 0.015625f) * 32768.0f;
    s32 step = (s32)(fraction > 0.0f ? fraction + 0.5f : fraction - 0.5f);
    s32 length;
    s32 pairs;
    s32 i;

    length = order + 1;
    even = real;
    /* The DC and Nyquist bins are both zero. */
    *even++ = 0.0f;
    for (i = 1; i < 64; i++) {
        *even++ = energy[(i * step + 0x4000) >> 15];
    }
    *even = 0.0f;
    func_00184F30(imag, 0, sizeof(imag));
    if (voice_vu_mode > 0) {
        voice_vu_inverse_fft(real, imag, 128);
    } else {
        voice_inverse_real_fft(real, imag, 128);
    }

    even = real;
    odd = imag;
    pairs = length >> 1;
    for (i = 0; i < pairs; i++) {
        /* Normalize the inverse transform by 128. */
        *out++ = *even++ * 0.0078125f;
        *out++ = *odd++ * 0.0078125f;
    }
    if ((pairs << 1) != length) {
        *out = *even * 0.0078125f;
    }
}
/* localdecomp:end voice_spectrum_correlation */

extern void voice_vu_forward_fft(f32 *, f32 *, s32);
extern void voice_real_fft(f32 *, f32 *, s32);

/* localdecomp:start voice_prediction_power */
/* voice_prediction_power: Transform coeff through order and sample the squared magnitude at count
 * frequencies into out. */
void voice_prediction_power(f32 *coeff, s32 order, f32 *out, s32 count)
{
    f32 real[65];
    f32 imag[65];
    f32 *realWrite = real;
    f32 *imagWrite = imag;
    s32 bin = (order + 1) >> 1;  /* Number of complete real/imaginary pairs. */
    s32 i;
    s32 step;
    s32 position;
    f32 fraction;
    f32 x;
    f32 y;

    for (i = 0; i < bin; i++) {
        *realWrite++ = coeff[2 * i];
        *imagWrite++ = coeff[2 * i + 1];
    }
    if ((bin << 1) != order + 1) {
        *realWrite++ = coeff[i * 2];
        *imagWrite++ = 0.0f;
        i++;
    }
    func_00184F30(realWrite, 0, (65 - i) * sizeof(f32));
    func_00184F30(imagWrite, 0, (65 - i) * sizeof(f32));
    if (voice_vu_mode > 0) {
        voice_vu_forward_fft(real, imag, 128);
    } else {
        voice_real_fft(real, imag, 128);
    }

    /* Select the nearest bin using a 15-bit fractional position. */
    fraction = (64.0f / count) * 32768.0f;
    step = (s32)(fraction > 0.0f ? fraction + 0.5f : fraction - 0.5f);
    for (i = 0; i < count - 1; i++) {
        /* Round the frequency index from 15 fractional bits. */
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
/* localdecomp:end voice_prediction_power */



extern f32 voice_strong_mean[];
extern f32 voice_weak_mean[];
extern f32 *voice_strong_predictors[6];
extern f32 *voice_weak_predictors[6];
extern Codebook voice_strong_first_book;
extern Codebook voice_weak_first_book;
extern Codebook voice_second_pair_book;
extern Codebook voice_third_pair_book;
extern Codebook voice_fourth_pair_book;
extern SimpleBook *voice_simple_books[2];

extern void voice_predict_vector(const f32 *, s32, const f32 *, f32 *, s32);
extern void voice_quantize_pair(s32 *, f32 *, s32, s32, const f32 *, const f32 *, s32,
                          const f32 *, const f32 *, s32, const s32 *);
extern s32 voice_nearest_pair(const f32 *, const f32 *, s32);
extern void voice_read_pair(u32, const f32 *, u32, f32 *);

/* localdecomp:start voice_quantize_spectrum */
/* voice_quantize_spectrum: Predict and code six pairs from length values in data. Select
 * codebooks by factor and store both codes and the reconstruction. */
void voice_quantize_spectrum(f32 *data, s32 *codes, s32 length, f32 factor)
{
    f32 work[12];
    f32 prediction[2];
    Codebook *books[4];
    f32 **matrices;
    f32 *mean;
    s32 fast = voice_vu_mode > 0;
    s32 candidates = 2;
    s32 i;
    s32 base;

    candidates = fast ? 1 : candidates;
    if (factor > 0.8f) {
        mean = voice_strong_mean;
        books[0] = &voice_strong_first_book;
        matrices = voice_strong_predictors;
    } else {
        books[0] = &voice_weak_first_book;
        mean = voice_weak_mean;
        matrices = voice_weak_predictors;
    }
    books[1] = &voice_second_pair_book;
    books[2] = &voice_third_pair_book;
    books[3] = &voice_fourth_pair_book;

    for (i = 0; i < length; i++) {
        work[i] = data[i] - mean[i];
    }
    base = 0;
    /* Four two-stage searches followed by two single-table searches. */
    for (i = 0; i < 6; i++) {
        voice_predict_vector(work, base, matrices[i], prediction, 2);
        work[base] -= prediction[0];
        work[base + 1] -= prediction[1];
        /* The last two pairs use only one codebook each. */
        if (i < 4) {
            Codebook *bookPair = books[i];
            voice_quantize_pair(codes + base, work + base, candidates, bookPair->coarseCount,
                          bookPair->coarse, bookPair->rotation, bookPair->fineCount, bookPair->regular, bookPair->special,
                          bookPair->specialCount, bookPair->list);
        } else {
            const SimpleBook *book = voice_simple_books[i - 4];
            codes[base] = voice_nearest_pair(work + base, book->table, book->count);
            codes[base + 1] = 0;
            voice_read_pair(codes[base], voice_simple_books[i - 4]->table,
                          voice_simple_books[i - 4]->count, work + base);
        }
        work[base++] += prediction[0];
        work[base++] += prediction[1];
    }
    for (i = 0; i < length; i++) {
        data[i] = work[i] + mean[i];
    }
}
/* localdecomp:end voice_quantize_spectrum */

/* localdecomp:start voice_predict_vector */
/* voice_predict_vector: Multiply rows of matrix by the width preceding values in vector and write
 * the prediction to output. */
void voice_predict_vector(const f32 *vector, s32 width, const f32 *matrix, f32 *output, s32 rows)
{
    s32 rowIndex;
    s32 column;

    for (rowIndex = 0; rowIndex < rows; rowIndex++) {
        const f32 *row = matrix + rowIndex * width;
        f32 sum = 0.0f;
        for (column = 0; column < width; column++) {
            sum += row[column] * vector[column];
        }
        output[rowIndex] = sum;
    }
}
/* localdecomp:end voice_predict_vector */
