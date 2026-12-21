#include "structs/mp_voice_encoder.h"
#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 voice_harmonic_limit(f32, s32);
extern f32 voice_harmonic_fit(f32 *, f32 *, s32, f32);
extern void voice_warp_spectrum(f32 *, f32 *);
extern s32 voice_window_length(f32);
/* --- end of declarations from other files --- */

extern void voice_period_candidates(const u8 **, s32 *);
extern void voice_search_cosine_peak(f32 *, f32, f32, f32, s32, const f32 *, f32, const s32 *, f32 *);

/* localdecomp:start voice_refine_pitch */
/* voice_refine_pitch: Search near period twice using count weights and distances. Write total
 * weight, refined period and confidence. Return 0. */
s32 voice_refine_pitch(f32 period, f32 *weights, f32 *distances, s32 count,
                  f32 *total, f32 *refined, f32 *confidence)
{
    s32 indices[100];
    const u8 *raw;
    s32 length;
    f32 maximum;
    f32 peak;
    s32 i;
    s32 j;
    u32 nearest;
    f32 sum;
    f32 delta;
    f32 error;
    f32 low;
    f32 high;
    f32 step;
    f32 scale = 2048.0f;

    for (i = 0; i < count; i++) {
        indices[i] = (s32)(distances[i] * scale + 0.001f + 0.5f);
    }
    /* The lookup API returns the period table as bytes. */
    voice_period_candidates(&raw, &length);
    peak = period;
    nearest = 0;
    error = period - ((const f32 *)raw)[0];
    error *= error;
    for (j = 1; j < length; j++) {
        delta = peak - ((const f32 *)raw)[j];
        if (delta * delta < error) {
            error = delta * delta;
            nearest = j;
        }
    }
    if (nearest) {
        period = ((const f32 *)raw)[nearest] - ((const f32 *)raw)[nearest - 1];
        if (nearest < (u32)(length - 1)) {
            period = (((const f32 *)raw)[nearest + 1] - ((const f32 *)raw)[nearest - 1]) * 0.5f;
        }
    } else {
        period = ((const f32 *)raw)[1] - ((const f32 *)raw)[0];
    }
    sum = 1.0e-10f;
    for (i = 0; i < count; i++) {
        sum += weights[i];
    }

    /* Refine the peak twice, retaining the strongest result. */
    maximum = 0.0f;
    step = period * 0.375f;
    low = peak - period * 0.75f;
    if (low < 8.0f) {
        low = 8.0f;
    }
    high = peak + period * 0.75f;
    if (high > 160.0f) {
        high = 160.0f;
    }
    voice_search_cosine_peak(&maximum, step, low, high, count, weights, sum, indices, &peak);

    /* Refine the coarse maximum at one third the original step. */
    step = period * 0.125f;
    low = peak - period * 0.25f;
    if (low < 8.0f) {
        low = 8.0f;
    }
    high = peak + period * 0.25f;
    if (high > 160.0f) {
        high = 160.0f;
    }
    voice_search_cosine_peak(&maximum, step, low, high, count, weights, sum, indices, &peak);

    *total = sum;
    maximum *= 0.5f;
    *confidence = maximum / sum;
    *refined = peak;
    return 0;
}
/* localdecomp:end voice_refine_pitch */

/* localdecomp:start voice_fourth_root */
/* voice_fourth_root: Approximate the fourth root of input with a quadratic after rescaling small
 * values by decades. */
f32 voice_fourth_root(f32 input)
{
    f32 x = input + 1.0e-7f;
    f32 scale = 1.0f;

    /* Each decade of rescaling contributes a fourth-root factor. */
    while (x < 0.1f) {
        x *= 10.0f;
        scale *= 0.56234133f;
    }
    input = x * -0.48015624f + 1.00009716f;
    input = x * input + 0.46449155f;
    return input * scale;
}
/* localdecomp:end voice_fourth_root */

extern f32 voice_fourth_root(f32);

/* localdecomp:start voice_compress_spectrum */
/* voice_compress_spectrum: Scale count values of src by factor and write compressed levels to
 * dst. Reuse the last result for equal neighbors. */
void voice_compress_spectrum(f32 *src, s32 count, f32 factor, f32 *dst)
{
    f32 previous = *src++ * factor;

    *dst++ = voice_fourth_root(previous);
    count--;
    while (count-- > 0) {
        f32 value = *src++ * factor;
        f32 result;

        if (value != previous) {
            result = voice_fourth_root(value);
        } else {
            result = dst[-1];
        }
        *dst = result;
        previous = value;
        dst++;
    }
}
/* localdecomp:end voice_compress_spectrum */

extern s32 voice_vu_mode;
extern void voice_find_peak(f32 *, s32, s32 *, f32 *);
extern void voice_scale_vector(const f32 *, s32, f32, f32 *);
extern void voice_compress_spectrum(f32 *, s32, f32, f32 *);
extern void voice_peak_distances(f32 *, f32 *, s32, f32 *, f32 *, s32 *, s32, f32);
extern s32 voice_refine_pitch(f32, f32 *, f32 *, s32, f32 *, f32 *, f32 *);
extern f32 voice_correlation_strength(f32, f32, f32);

/* localdecomp:start voice_measure_voicing */
/* voice_measure_voicing: Normalize spectrum and count peaks at bins, using up to limit distances.
 * Refine period and update strength and its history in state. */
void voice_measure_voicing(f32 *state, f32 *spectrum, f32 *period, f32 *strength,
                   f32 *peaks, f32 *bins, s32 count, s32 limit)
{
    f32 scaled[256];
    f32 weights[100];
    f32 distances[100];
    s32 index;
    f32 maximum;
    f32 value;
    s32 distanceCount;
    f32 total;
    f32 refined;
    f32 confidence;
    f32 current = *period;
    f32 step = 512.0f / current;
    f32 span;
    f32 blocks = current * 0.16796875f;
    s32 harmonics = blocks >= 0.0f ? (s32)blocks : (s32)(blocks - 1.0f);
    s32 length;
    s32 i;
    f32 factor;
    f32 result;

    if (harmonics < 5) {
        harmonics = 5;
    }
    /* Limit the peak search to the low-frequency end of the spectrum. */
    blocks = (harmonics + 0.125f) * step;
    span = blocks;
    if (blocks > 160.0f) {
        span = 160.0f;
    }
    length = (s32)(span + 0.5f);
    length++;
    for (index = 0; index < count; index++) {
        if (span < bins[index]) {
            break;
        }
    }
    harmonics = index;
    if (harmonics > 0) {
        voice_find_peak(peaks, harmonics, &index, &maximum);
        voice_find_peak(spectrum, length, &index, &value);
        maximum = value < maximum ? maximum : value;
        if (maximum == 0.0f) {
            factor = 1.0f;
        } else {
            factor = 1.0f / maximum;
        }

        if (voice_vu_mode > 0) {
            voice_scale_vector(peaks, harmonics, factor, peaks);
        } else {
            voice_compress_spectrum(peaks, harmonics, factor, peaks);
        }
        if (voice_vu_mode > 0) {
            voice_scale_vector(spectrum, length, factor, scaled);
        } else {
            voice_compress_spectrum(spectrum, length, factor, scaled);
        }

        for (i = 0; i < harmonics; i++) {
            f32 reference;

            value = bins[i];
            reference = scaled[(s32)(value + 0.5f)];
            if (peaks[i] < reference) {
                value = peaks[i] / reference;
                value *= value;
                peaks[i] *= value * value;
            }
        }

        voice_peak_distances(peaks, bins, harmonics, weights, distances, &distanceCount, limit, 54.4f);
        voice_refine_pitch(current, weights, distances, distanceCount, &total, &refined, &confidence);
    } else {
        refined = current;
        confidence = 0.0f;
    }

    result = voice_correlation_strength(*state * -0.5f + 4.5f, 13.0f, confidence);
    *state = result;
    *period = refined;
    *strength = result;
}
/* localdecomp:end voice_measure_voicing */

extern f32 func_00136D10(f32);

/* localdecomp:start voice_correlation_strength */
/* voice_correlation_strength: Convert correlation to a logarithmic level and return its position
 * between low and high, clamped to zero through one. */
f32 voice_correlation_strength(f32 low, f32 high, f32 correlation)
{
    f32 level;

    if (correlation <= 0.0f) {
        correlation = 1.0e-6f;
    }
    if (correlation >= 1.0f) {
        correlation = 0.999999f;
    }
    level = func_00136D10(1.0f - correlation) * -10.0f;
    if (level < low) {
        level = 0.0f;
    } else if (high < level) {
        level = 1.0f;
    } else {
        level = (level - low) / (high - low);
    }
    return level;
}
/* localdecomp:end voice_correlation_strength */

/* localdecomp:start voice_smooth_strength */
/* voice_smooth_strength: Adjust strength using score. Blend a drop with previous strength when
 * period is near lastPeriod. Return the adjusted strength. */
f32 voice_smooth_strength(f32 score, f32 strength, f32 previous, f32 period, f32 lastPeriod)
{
    if (score <= 0.01f) {
        strength = 0.0f;
    }
    if (score >= 0.45f) {
        score -= 0.45f;
        if (score * (period * 0.5f) < 1.0f) {
            score += 0.071428575f;
        }
        if (strength < score) {
            strength = score;
        }
    }
    if (strength < previous && previous >= 0.071428575f) {
        if (period < lastPeriod * 1.25f && period > lastPeriod * 0.8f) {
            strength = strength * 0.7f + previous * 0.3f;
        }
        if (strength < 0.071428575f) {
            strength += 0.071428575f;
        }
    }
    return strength;
}
/* localdecomp:end voice_smooth_strength */

extern const f32 voice_harmonic_window[];

/* localdecomp:start voice_harmonic_fit */
/* voice_harmonic_fit: Compare count real and imag bins to windowed harmonics of period. Return
 * one minus the mean normalized residual. */
f32 voice_harmonic_fit(f32 *real, f32 *imag, s32 count, f32 period)
{
    /* The centered window spans offsets -111 through 111 in units of 1/32 bin. */
    const f32 *window = voice_harmonic_window + 112;
    f32 spacing = 512.0f / period;
    s32 step = (s32)(spacing * 32768.0f + 0.5f);
    s32 harmonics = (s32)(count / spacing);
    f32 sum = 0.0f;
    s32 center = 0;
    s32 edge = step >> 1;
    s32 stop = (edge + 0x4000) >> 15;
    s32 i;

    for (i = 1; i <= harmonics; i++) {
        s32 bin;
        s32 start;
        s32 left;
        s32 offset;
        f32 x;
        f32 y;
        f32 re;
        f32 im;
        f32 energy;
        f32 error;
        f32 dx;
        f32 dy;
        f32 *realBin;
        f32 *imagBin;

        left = stop;
        center += step;
        bin = (center + 0x4000) >> 15;
        realBin = real + bin;
        imagBin = imag + bin;
        re = *realBin;
        im = *imagBin;
        offset = (left << 5) - ((center + 0x200) >> 10);
        stop = (center + edge + 0x4000) >> 15;

        energy = 1.0e-16f;
        start = left;
        realBin = real + start;
        imagBin = imag + start;
        /* Outside the window all measured energy contributes to the error. */
        while (offset < -111) {
            x = *realBin++;
            y = *imagBin++;
            energy += x * x + y * y;
            offset += 32;
            start++;
        }

        error = energy;
        while (offset < 112 && start < stop) {
            f32 weight = window[offset];
            x = *realBin++;
            y = *imagBin++;
            dx = x - re * weight;
            dy = y - im * weight;
            energy += x * x + y * y;
            error += dx * dx + dy * dy;
            offset += 32;
            start++;
        }

        while (start < stop) {
            start++;
            x = *realBin++;
            y = *imagBin++;
            dx = x * x + y * y;
            energy += dx;
            error += dx;
        }
        sum += error / energy;
    }
    return 1.0f - sum / harmonics;
}
/* localdecomp:end voice_harmonic_fit */

/* localdecomp:start voice_harmonic_limit */
/* voice_harmonic_limit: Return the smaller of limit and the bin span of about four harmonics at
 * period. */
s32 voice_harmonic_limit(f32 period, s32 limit)
{
    s32 length = (s32)(512.0f / period * 3.9f + 0.5f);

    return limit < length ? limit : length;
}
/* localdecomp:end voice_harmonic_limit */

/* localdecomp:start voice_warp_spectrum */
/* voice_warp_spectrum: Resample 256 bins from src to dst in reverse order so the spectrum can be
 * warped in place. */
void voice_warp_spectrum(f32 *src, f32 *dst)
{
    u32 position = 162 * 256 + 128;
    u32 i;

    dst += 255;
    for (i = 255; i >= 87; i--) {
        u32 index;

        position -= 162;
        index = ((((position >> 8) + 65) * i + 209) >> 8) + 29;
        *dst-- = src[index];
    }
    position = 87 * 203 + 128;
    for (i = 87; i != 0; i--) {
        position -= 203;
        *dst-- = src[position >> 8];
    }
}
/* localdecomp:end voice_warp_spectrum */

/* localdecomp:start voice_window_length */
/* voice_window_length: Return an odd analysis length of 161 to 261 samples based on period. */
s32 voice_window_length(f32 period)
{
    s32 length;

    /* The shortest intervals all select 161 samples. */
    if (period > 96.0f) {
        length = 261;
    } else if (period > 88.0f) {
        length = 241;
    } else if (period > 80.0f) {
        length = 221;
    } else if (period > 72.0f) {
        length = 201;
    } else if (period > 64.0f) {
        length = 181;
    } else if (period > 56.0f) {
        length = 161;
    } else if (period > 48.0f) {
        length = 161;
    } else if (period > 40.0f) {
        return 161;
    } else {
        length = 161;
    }
    return length;
}
/* localdecomp:end voice_window_length */

/* localdecomp:start voice_energy_level */
/* voice_energy_level: Return a logarithmic level from energy for the speech histogram. */
f32 voice_energy_level(f32 energy)
{
    return func_00136D10(energy + 1.0f) * 28.333334f;
}
/* localdecomp:end voice_energy_level */

extern void *(*voice_allocate)(s32, s32);
extern s32 voice_create_gate(VoiceGate **, f32, s16);
extern s32 voice_create_histogram(VoiceHistogram **);

/* localdecomp:start voice_create_activity */
/* voice_create_activity: Attach a gate and histogram to handle for 160-sample frames at 8 kHz.
 * Return 0, 6100 for an invalid handle or 6000 for allocation failure. */
s32 voice_create_activity(VoiceHandle *handle)
{
    VoiceEncoder *channel;
    VoiceActivity *activity;

    if (!handle || handle->magic != 0xFACE) {
        return 6100;
    }
    channel = handle->channel;
    activity = voice_allocate(1, sizeof(*activity));
    channel->activity = activity;
    if (!activity) {
        return 6000;
    }
    if (voice_create_gate(&activity->gate, 8000.0f, 160)) {
        return 6000;
    }
    if (voice_create_histogram(&activity->histogram)) {
        return 6000;
    }
    activity->owner = handle;
    activity->gain = 0;
    activity->adjust = 0;
    return 0;
}
/* localdecomp:end voice_create_activity */

extern void (*voice_release)(void *);
extern s32 voice_free_gate(void **);
extern s32 voice_free_histogram(VoiceHistogram **);

/* localdecomp:start voice_free_activity */
/* voice_free_activity: Release the gate, histogram and activity state of handle. Return 0 or a
 * handle, type or release error. */
s32 voice_free_activity(VoiceHandle *handle)
{
    VoiceActivity *activity;

    if (!handle || handle->magic != 0xFACE) {
        return 6100;
    }
    if (handle->type != 10) {
        return 6110;
    }
    activity = handle->channel->activity;
    if (voice_free_gate((void **)&activity->gate)) {
        return 6120;
    }
    if (voice_free_histogram(&activity->histogram)) {
        return 6120;
    }
    if (activity) {
        voice_release(activity);
    }
    return 0;
}
/* localdecomp:end voice_free_activity */

/* localdecomp:start voice_set_hold */
/* voice_set_hold: Store hold in the detector on encoder handle. Return 0, 6100 for a bad handle
 * or 6110 for a wrong type. */
s32 voice_set_hold(VoiceHandle *handle, u16 hold)
{
    if (!handle || handle->magic != 0xFACE) {
        return 6100;
    }
    if (handle->type != 10) {
        return 6110;
    }
    handle->channel->activity->hold = hold;
    return 0;
}
/* localdecomp:end voice_set_hold */

/* localdecomp:start voice_set_sensitivity */
/* voice_set_sensitivity: Set the detector sensitivity on handle. Return 0, a handle error or 6504
 * for a value above 255. */
s32 voice_set_sensitivity(VoiceHandle *handle, u16 sensitivity)
{
    VoiceActivity *activity;

    if (!handle || handle->magic != 0xFACE) {
        return 6100;
    }
    if (handle->type != 10) {
        return 6110;
    }
    activity = handle->channel->activity;
    if (sensitivity >= 256) {
        return 6504;
    }
    activity->sensitivity = sensitivity;
    return 0;
}
/* localdecomp:end voice_set_sensitivity */

/* localdecomp:start voice_get_activity */
/* voice_get_activity: Copy the speech flag of handle to active. Return 0, 6170 without output or
 * a handle error. */
s32 voice_get_activity(VoiceHandle *handle, s16 *active)
{
    if (!active) {
        return 6170;
    }
    if (!handle || handle->magic != 0xFACE) {
        return 6100;
    }
    if (handle->type != 10) {
        return 6110;
    }
    *active = handle->channel->activity->active;
    return 0;
}
/* localdecomp:end voice_get_activity */

LINKER_REMNANT("asm/mp_core/remnants", func_0018A210);
