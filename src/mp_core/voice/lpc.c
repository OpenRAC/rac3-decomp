#include "structs/mp_voice_encoder.h"
#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void voice_read_window(void *, s32, s32, f32 *);
extern void voice_find_local_peaks(f32 *, s32, s32, s32, s32 *, s32 *);
extern void voice_levinson_durbin(f32 *, s32, f32 *, f32 *, f32 *);
extern void voice_weight_predictor(const f32 *, f32 *, s32, f32);
/* --- end of declarations from other files --- */

extern void voice_cosine_window(f32 *, s32, f32, f32);

/* localdecomp:start voice_hamming_window */
/* voice_hamming_window: Apply a Hamming window to samples with normalization two over length. */
void voice_hamming_window(f32 *samples, s32 length)
{
    f32 scale = 2.0f / length;

    voice_cosine_window(samples, length, scale * 0.54f, scale * 0.46f);
}
/* localdecomp:end voice_hamming_window */

extern f32 func_00136AA8(f32);

/* localdecomp:start voice_cosine_window */
/* voice_cosine_window: Weight length samples from both ends with offset minus a cosine scaled by
 * scale. */
void voice_cosine_window(f32 *samples, s32 length, f32 offset, f32 scale)
{
    f32 *end = samples + (length - 1);
    s32 half = length >> 1;
    f32 cosPrev = scale;
    f32 cosNext;
    f32 step = func_00136AA8(6.2831855f / (length - 1));
    f32 cosCurrent = step * scale;
    f32 weight;
    s32 i;

    /* Twice the cosine advances the recurrence without more trig calls. */
    step += step;
    weight = offset - cosPrev;
    *samples++ *= weight;
    *end-- *= weight;
    weight = offset - cosCurrent;
    *samples++ *= weight;
    *end-- *= weight;
    /* Advance the cosine recurrence three pairs at a time. */
    for (i = 2; i + 2 < half; i += 3) {
        cosNext = step * cosCurrent - cosPrev;
        weight = offset - cosNext;
        *samples++ *= weight;
        *end-- *= weight;
        cosPrev = step * cosNext;
        cosPrev -= cosCurrent;
        weight = offset - cosPrev;
        *samples++ *= weight;
        *end-- *= weight;
        cosCurrent = step * cosPrev;
        cosCurrent -= cosNext;
        weight = offset - cosCurrent;
        *samples++ *= weight;
        *end-- *= weight;
    }
    if (i < half) {
        cosNext = step * cosCurrent - cosPrev;
        weight = offset - cosNext;
        *samples++ *= weight;
        *end-- *= weight;
        if (++i < half) {
            cosPrev = step * cosNext;
            cosPrev -= cosCurrent;
            weight = offset - cosPrev;
            *samples++ *= weight;
            *end-- *= weight;
        }
    }
    if (length & 1) {
        *samples *= offset + scale;
    }
}
/* localdecomp:end voice_cosine_window */

extern void *(*voice_allocate)(s32, s32);

/* localdecomp:start voice_create_sample_ring */
/* voice_create_sample_ring: Allocate a ring for capacity samples and store it in out. Return 1 if
 * the ring header allocation fails or 0 after requesting storage. */
s32 voice_create_sample_ring(s32 capacity, SampleRing **out)
{
    SampleRing *ring = voice_allocate(1, sizeof(*ring));
    s32 result;

    if (!ring) {
        result = 1;
    } else {
        *out = ring;
        ring->capacity = capacity;
        ring->cursor = 0;
        ring->data = voice_allocate(capacity, sizeof(f32));
        result = 0;
    }
    return result;
}
/* localdecomp:end voice_create_sample_ring */

extern void (*voice_release)(void *);

/* localdecomp:start voice_free_sample_ring */
/* voice_free_sample_ring: Release the sample array and ring at out, then clear out. */
void voice_free_sample_ring(SampleRing **out)
{
    if (*out) {
        if ((*out)->data) {
            voice_release((*out)->data);
            (*out)->data = 0;
        }
        if (*out) {
            voice_release(*out);
            *out = 0;
        }
    }
}
/* localdecomp:end voice_free_sample_ring */

extern s32 voice_wrap_index(s32, s32, s32);
extern void *func_00184FF8(void *, const void *, s32);

/* localdecomp:start voice_append_samples */
/* voice_append_samples: Copy count samples from src into ring at delta from its cursor. Advance
 * the original cursor by count. */
void voice_append_samples(SampleRing *ring, s32 delta, s32 count, const f32 *src)
{
    s32 capacity = ring->capacity;
    s32 cursor = ring->cursor;
    f32 *data = ring->data;
    s32 start = voice_wrap_index(delta, cursor, capacity);
    s32 remain = capacity - start;

    if (remain >= count) {
        func_00184FF8(data + start, src, count * sizeof(f32));
    } else {
        func_00184FF8(data + start, src, remain * sizeof(f32));
        func_00184FF8(data, src + remain, (count - remain) * sizeof(f32));
    }
    ring->cursor = voice_wrap_index(count, cursor, capacity);
}
/* localdecomp:end voice_append_samples */

/* localdecomp:start voice_read_window */
/* voice_read_window: Copy count samples centered center samples behind the source cursor to dst,
 * wrapping as needed. */
void voice_read_window(void *source, s32 center, s32 count, f32 *dst)
{
    SampleRing *ring = source;
    s32 capacity = ring->capacity;
    s32 cursor = ring->cursor;
    f32 *data = ring->data;
    s32 start = voice_wrap_index(-(center + ((count + 1) >> 1)), cursor, capacity);
    s32 remain = capacity - start;

    if (remain >= count) {
        func_00184FF8(dst, data + start, count * sizeof(f32));
    } else {
        func_00184FF8(dst, data + start, remain * sizeof(f32));
        func_00184FF8(dst + remain, data, (count - remain) * sizeof(f32));
    }
}
/* localdecomp:end voice_read_window */

/* localdecomp:start voice_wrap_index */
/* voice_wrap_index: Return start plus delta wrapped into the ring of count samples. */
s32 voice_wrap_index(s32 delta, s32 start, s32 count) {
    return (count + (start + delta % count)) % count;
}
/* localdecomp:end voice_wrap_index */

/* localdecomp:start voice_levinson_durbin */
/* voice_levinson_durbin: Solve the order-step prediction problem from corr. Write predictor
 * coeff, reflection coefficients and residual energy. */
void voice_levinson_durbin(f32 *corr, s32 order, f32 *coeff, f32 *reflection, f32 *residual)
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
        f32 reflectionValue = 0.0f;
        s32 lag;

        for (lag = 0; lag <= i; lag++) {
            reflectionValue += coeff[lag] * corr[i + 1 - lag];
        }
        reflectionValue /= error;
        /* Keep reflection magnitudes below one so the residual stays positive. */
        if (reflectionValue > 0.9999f) {
            reflectionValue = 0.9999f;
        }
        if (reflectionValue < -0.9999f) {
            reflectionValue = -0.9999f;
        }
        prev = coeff;
        coeff = next;
        next = prev;
        *reflection++ = reflectionValue;
        coeff[i + 1] = -reflectionValue;
        for (j = 1, lag = i; j <= i; j++, lag--) {
            coeff[j] = next[j] - reflectionValue * next[lag];
        }
        error *= 1.0f - reflectionValue * reflectionValue;
    }
    *residual = error;
}
/* localdecomp:end voice_levinson_durbin */

/* localdecomp:start voice_find_local_peaks */
/* voice_find_local_peaks: Scan energy between start and end. Store up to limit peak indices and
 * write count. */
void voice_find_local_peaks(f32 *energy, s32 start, s32 end, s32 limit, s32 *indices, s32 *count)
{
    s32 found = 0;

    start++;
    end--;
    for (; start < end; start++) {
        if (energy[start] >= energy[start - 1] && energy[start] > energy[start + 1]) {
            *indices++ = start;
            start++;
            found++;
            if (found == limit) {
                break;
            }
        }
    }
    *count = found;
}
/* localdecomp:end voice_find_local_peaks */

extern s32 voice_pick_band_peaks(f32 *, f32 *, f32 *, s32, f32, f32 *, f32 *, s32);
extern f32 func_00184C40(f32);
extern f32 func_00184C60(f32);

/* localdecomp:start voice_build_envelope */
/* voice_build_envelope: Fill out with 256 levels from count peaks and positions over spectrum.
 * Use width for spacing and limit the number of bands. Taper the tail. */
void voice_build_envelope(f32 *spectrum, f32 *peaks, f32 *positions, s32 count, f32 width,
                   f32 *out, s32 limit)
{
    f32 levels[100];
    f32 bins[256];
    s32 bands = voice_pick_band_peaks(spectrum, peaks, positions, count, width, levels, bins, limit);
    s32 i = 0;
    s32 end = 0;
    s32 j;
    s32 start;
    f32 level = func_00184C60(func_00184C40(levels[0]) + (-0.05f));
    f32 previous = 0.0f;

    for (j = 0; j < bands; j++) {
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
/* localdecomp:end voice_build_envelope */

/* localdecomp:start voice_pick_band_peaks */
/* voice_pick_band_peaks: Choose the strongest of count peaks and positions in each width-wide
 * band. Fill levels and bins, falling back to spectrum. Return the number up to limit. */
s32 voice_pick_band_peaks(f32 *spectrum, f32 *peaks, f32 *positions, s32 count, f32 width,
                  f32 *levels, f32 *bins, s32 limit)
{
    f32 half = width * 0.5f;
    f32 low = half;
    f32 high = half + width;
    s32 bands = 0;
    s32 start = 0;
    s32 i;

    while (positions[start] < low && start < count) {
        start++;
    }
    while (low < 256.0f - half && bands < limit) {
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
            levels[bands] = best;
            bins[bands] = positions[start];
        } else {
            i = (s32)((low + high) * 0.5f + 0.5f);
            levels[bands] = spectrum[i] + 1.0e-6f;
            bins[bands] = i;
        }
        low = bins[bands] + half;
        high = low + width;
        if (high > 256.0f) {
            high = 256.0f;
        }
        bands++;
        while (positions[start] < low && start < count) {
            start++;
        }
    }
    return bands;
}
/* localdecomp:end voice_pick_band_peaks */

extern void voice_complex_energy(const f32 *, const f32 *, s32, f32 *);
extern void voice_find_local_peaks(f32 *, s32, s32, s32, s32 *, s32 *);
extern f32 voice_parabolic_peak(f32, f32, f32, f32 *);

/* localdecomp:start voice_measure_peaks */
/* voice_measure_peaks: Compute energy from real and imag, then interpolate up to limit peaks and
 * positions. Write count or substitute 36 samples for a sparse spectrum. */
void voice_measure_peaks(f32 *real, f32 *imag, f32 *energy, f32 *peaks, f32 *positions,
                   s32 *count, s32 limit)
{
    s32 indices[100];
    s32 i;

    voice_complex_energy(real, imag, 256, energy);
    voice_find_local_peaks(energy, 0, 256, limit, indices, count);
    for (i = 0; i < *count; i++) {
        s32 peakBin = indices[i];
        positions[i] = peakBin + voice_parabolic_peak(energy[peakBin - 1], energy[peakBin], energy[peakBin + 1], &peaks[i]);
    }
    /* Use every seventh bin when fewer than four peaks survive. */
    if (*count < 4) {
        f32 step = 7.0f;
        f32 bin = step;
        s32 fallbackBin = 7;

        /* Use every seventh bin when there are too few peaks to interpolate. */
        for (limit = 0; limit < 36; limit++) {
            positions[limit] = bin;
            bin += step;
            peaks[limit] = energy[fallbackBin];
            fallbackBin += 7;
        }
        *count = limit;
    }
}
/* localdecomp:end voice_measure_peaks */

/* localdecomp:start voice_weight_predictor */
/* voice_weight_predictor: Multiply each coefficient from src through order by the corresponding
 * power of scale and write dst. */
void voice_weight_predictor(const f32 *src, f32 *dst, s32 order, f32 scale) {
    s32 i;
    f32 weight = 1.0f;

    for (i = 0; i <= order; ++i) {
        *dst++ = *src++ * weight;
        weight *= scale;
    }
}
/* localdecomp:end voice_weight_predictor */

/* localdecomp:start voice_peak_distances */
/* voice_peak_distances: Build weights and distances from count levels and bins plus one- and
 * two-peak differences. Write size within limit. range is unused. */
void voice_peak_distances(f32 *levels, f32 *bins, s32 count, f32 *weights, f32 *distances,
                   s32 *size, s32 limit, f32 range)
{
    s32 pairs = 0;
    s32 length;
    s32 i;

    /* The caller also supplies 54.4f in f12. The peak spacing calculation ignores it. */
    length = limit < count ? limit : count;
    for (i = 0; i < length; i++) {
        weights[pairs] = levels[i];
        distances[pairs] = bins[i];
        pairs++;
    }
    length = limit - pairs < count - 1 ? limit - pairs : count - 1;
    for (i = 0; i < length; i++) {
        weights[pairs] = levels[i + 1] * levels[i];
        distances[pairs] = bins[i + 1] - bins[i];
        pairs++;
    }
    length = limit - pairs < count - 2 ? limit - pairs : count - 2;
    for (i = 0; i < length; i++) {
        weights[pairs] = levels[i + 2] * levels[i];
        distances[pairs] = bins[i + 2] - bins[i];
        pairs++;
    }
    *size = pairs;
    if (pairs >= 10) {
        s32 keep = 0;
        for (i = 0; i < pairs; i++) {
            if (weights[i] > 0.05f) {
                weights[keep] = weights[i];
                distances[keep] = distances[i];
                keep++;
            }
        }
        *size = keep;
    }
}
/* localdecomp:end voice_peak_distances */

/* localdecomp:start voice_parabolic_peak */
/* voice_parabolic_peak: Fit left, center and right. Write the interpolated peak and return its
 * offset from center, or zero for zero curvature. */
f32 voice_parabolic_peak(f32 left, f32 center, f32 right, f32 *peak)
{
    f32 curvature = (left + right) * 0.5f - center;
    f32 slope = (right - left) * 0.5f;
    f32 offset;

    if (curvature != 0.0f) {
        offset = -slope / (curvature + curvature);
    } else {
        offset = 0.0f;
    }
    *peak = (curvature * offset + slope) * offset + center;
    return offset;
}
/* localdecomp:end voice_parabolic_peak */

extern s32 voice_vu_mode;
extern void voice_warp_spectrum(f32 *, f32 *);
extern f32 func_00184C60(f32);
extern void *func_00184F30(void *, s32, s32);
extern void voice_vu_inverse_fft(f32 *, f32 *, s32);
extern void voice_inverse_real_fft(f32 *, f32 *, s32);
extern void voice_levinson_durbin(f32 *, s32, f32 *, f32 *, f32 *);
extern f32 func_00184C40(f32);

/* localdecomp:start voice_analyze_predictor */
/* voice_analyze_predictor: Derive gain, predictor coeff and reflection coefficients of the
 * requested order from spectrum via inverse transform and autocorrelation. */
void voice_analyze_predictor(f32 *spectrum, s32 order, f32 *gain, f32 *coeff, f32 *reflection)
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

    voice_warp_spectrum(spectrum, spectrum);
    src = spectrum;
    realBin = real;
    for (i = 252; i >= 0; i -= 4) {
        *realBin++ = func_00184C60(*src);
        src += 4;
    }
    *realBin = func_00184C60(spectrum[255]);
    func_00184F30(imag, 0, sizeof(imag));
    if (voice_vu_mode > 0) {
        voice_vu_inverse_fft(real, imag, 128);
    } else {
        voice_inverse_real_fft(real, imag, 128);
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
    voice_levinson_durbin(corr, order, coeff, reflection, &residual);
    *gain = func_00184C40(residual) * 0.5f;
}
/* localdecomp:end voice_analyze_predictor */
TEXT_PADDING(2);

extern f32 func_00136CC8(f32);

/* localdecomp:start voice_reflection_angles */
/* voice_reflection_angles: Write the inverse sine of count reflection coefficients from src to
 * dst. */
void voice_reflection_angles(s32 count, const f32 *src, f32 *dst)
{
    while (count) {
        count--;
        *dst++ = func_00136CC8(*src++);
    }
}
/* localdecomp:end voice_reflection_angles */

extern f32 voice_blend_period(f32, f32, f32, f32);
extern void voice_window_pitch_samples(SampleRing *, f32 *, s32 *, s32, f32);
extern f32 voice_refine_lag(f32 *, s32, f32, f32, f32 *);
extern f32 voice_interpolate_strength(f32, f32, f32, f32 *, f32);

/* localdecomp:start voice_interpolate_frame */
/* voice_interpolate_frame: Estimate the intermediate period and strength in frame from state,
 * center and level. Honor the doubled period flag. mode is unused. */
void voice_interpolate_frame(VoiceEncoder *state, f32 *frame, s32 center, s16 mode,
                   f32 level, s32 doubled)
{
    /* The caller supplies mode in a3, independently of the flag in t0. */
    f32 samples[264];
    s32 length;
    f32 score;
    f32 *current = frame + 2;
    f32 period = voice_blend_period(state->period, current[0], state->strength, current[1]);

    if (doubled == 1) {
        period += period;
    }
    voice_window_pitch_samples(state->ring, samples, &length, center, period);
    frame[0] = voice_refine_lag(samples, length, period, 0.1f, &score);
    if (doubled == 1) {
        frame[0] *= 0.5f;
    }
    frame[1] = voice_interpolate_strength(state->strength, current[1], level, &state->level, score);
}
/* localdecomp:end voice_interpolate_frame */

/* localdecomp:start voice_interpolate_strength */
/* voice_interpolate_strength: Blend left and right voicing strengths using score, level and
 * previous level. Update previous and return a value from zero to one. */
f32 voice_interpolate_strength(f32 left, f32 right, f32 level, f32 *previous, f32 score)
{
    f32 result;

    if (*previous < 0.1f) {
        *previous = 0.1f;
    }
    if (level < 0.1f) {
        level = 0.1f;
    }
    if (__builtin_fabsf(right - left) < 0.15f) {
        result = (right + left) * 0.5f;
    } else if (score < 0.35f) {
        if (left < right) {
            result = left * score / *previous;
        } else {
            result = right * score / level;
        }
    } else if (left < right) {
        result = right * score / level;
    } else {
        result = left * score / *previous;
    }
    if (result < 0.0f) {
        result = 0.0f;
    }
    if (result > 1.0f) {
        result = 1.0f;
    }
    *previous = level;
    return result;
}
/* localdecomp:end voice_interpolate_strength */

extern s32 voice_window_length(f32);
extern void voice_read_window(void *, s32, s32, f32 *);
extern void voice_hamming_window(f32 *, s32);

/* localdecomp:start voice_window_pitch_samples */
/* voice_window_pitch_samples: Choose length from period, copy samples around center from ring to
 * dst and apply the normalized window. */
void voice_window_pitch_samples(SampleRing *ring, f32 *dst, s32 *length, s32 center, f32 period)
{
    *length = voice_window_length(period);
    voice_read_window(ring, center, *length, dst);
    voice_hamming_window(dst, *length);
}
/* localdecomp:end voice_window_pitch_samples */

/* localdecomp:start voice_blend_period */
/* voice_blend_period: Average similar periods first and second. Otherwise return the stronger
 * candidate by strength1 and strength2, avoiding a weak short period. */
f32 voice_blend_period(f32 first, f32 second, f32 strength1, f32 strength2)
{
    f32 period;
    f32 strength;

    if (second <= first * 1.25f && second >= first * 0.8f) {
        period = (first + second) * 0.5f;
    } else {
        if (strength2 < strength1) {
            period = first;
            strength = strength1;
        } else {
            period = second;
            strength = strength2;
        }
        if (period < 30.0f && strength * period * 0.5f < 1.0f) {
            period = first < second ? second : first;
        }
    }
    return period;
}
/* localdecomp:end voice_blend_period */

extern const f32 voice_lag_score_floor __attribute__((section(".lit")));
extern f32 func_00185480(const f32 *, const f32 *, s32);
extern f32 voice_parabolic_peak(f32, f32, f32, f32 *);
extern f32 sqrtf(f32);

/* localdecomp:start voice_refine_lag */
/* voice_refine_lag: Search samples of the given length near period within fraction, capped at
 * four samples. Return the interpolated lag and write normalized correlation to score. */
f32 voice_refine_lag(f32 *samples, s32 length, f32 period, f32 fraction, f32 *score)
{
    f32 values[3];
    f32 best = voice_lag_score_floor;
    s32 width;
    s32 low;
    s32 high;
    s32 trialLag;
    s32 trialIndex = 0;
    s32 bestIndex = 0;
    s32 lag;
    f32 result;
    f32 energy;

    values[0] = values[1] = values[2] = 0.0f;
    fraction *= period;
    width = (s32)(fraction + 0.5f);
    if (width > 4) {
        width = 4;
    }
    fraction = period - width;
    low = (s32)(fraction + 0.5f);
    fraction = period + width;
    high = (s32)(fraction + 0.5f);
    /* Constrain the search to 8 through 160 samples. */
    if (low < 8) {
        low = 8;
    }
    if (high > 160) {
        high = 160;
    }
    trialLag = low;
    do {
        f32 value = func_00185480(samples, samples + trialLag, length - trialLag);

        if (value > best) {
            best = value;
            bestIndex = trialIndex;
            values[0] = values[1];
        } else if (bestIndex == trialIndex - 1) {
            values[2] = value;
        }
        values[1] = value;
        trialIndex++;
        trialLag++;
    } while (trialLag <= high);
    lag = bestIndex + low;
    if (lag > low && lag < high) {
        result = lag + voice_parabolic_peak(values[0], best, values[2], score);
    } else {
        result = lag;
        *score = best;
    }
    energy = func_00185480(samples, samples, length - lag);
    energy *= func_00185480(samples + lag, samples + lag, length - lag);
    /* SN emits sqrt.s and the library fallback when the result is unordered. */
    *score /= sqrtf(energy + 1.0e-6f);
    return result;
}
/* localdecomp:end voice_refine_lag */
