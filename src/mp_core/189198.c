#include "structs/mp_voice_encoder.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00189DE8(f32, s32);
extern f32 func_00189BD0(f32 *, f32 *, s32, f32);
extern void func_00189E30(f32 *, f32 *);
extern s32 func_00189EB8(f32);
/* --- end of declarations from other files --- */

extern void func_00185F68(const u8 **, s32 *);
extern void func_001856E0(f32 *, f32, f32, f32, s32, const f32 *, f32, const s32 *, f32 *);

/* localdecomp:start func_00189198 */
s32 func_00189198(f32 period, f32 *weights, f32 *distances, s32 count,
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
    func_00185F68(&raw, &length);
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
    func_001856E0(&maximum, step, low, high, count, weights, sum, indices, &peak);

    step = period * 0.125f;
    low = peak - period * 0.25f;
    if (low < 8.0f) {
        low = 8.0f;
    }
    high = peak + period * 0.25f;
    if (high > 160.0f) {
        high = 160.0f;
    }
    func_001856E0(&maximum, step, low, high, count, weights, sum, indices, &peak);

    *total = sum;
    maximum *= 0.5f;
    *confidence = maximum / sum;
    *refined = peak;
    return 0;
}
/* localdecomp:end func_00189198 */

/* localdecomp:start func_00189490 */
f32 func_00189490(f32 input)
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
/* localdecomp:end func_00189490 */

extern f32 func_00189490(f32);

/* localdecomp:start func_00189530 */
void func_00189530(f32 *src, s32 count, f32 factor, f32 *dst)
{
    f32 previous = *src++ * factor;

    *dst++ = func_00189490(previous);
    count--;
    while (count-- > 0) {
        f32 value = *src++ * factor;
        f32 result;

        if (value != previous) {
            result = func_00189490(value);
        } else {
            result = dst[-1];
        }
        *dst = result;
        previous = value;
        dst++;
    }
}
/* localdecomp:end func_00189530 */

extern s32 D_0024078C;
extern void func_00184BE8(f32 *, s32, s32 *, f32 *);
extern void func_00184BB0(const f32 *, s32, f32, f32 *);
extern void func_00189530(f32 *, s32, f32, f32 *);
extern void func_00187C08(f32 *, f32 *, s32, f32 *, f32 *, s32 *, s32, f32);
extern s32 func_00189198(f32, f32 *, f32 *, s32, f32 *, f32 *, f32 *);
extern f32 func_001899A8(f32, f32, f32);

/* localdecomp:start func_001895F0 */
void func_001895F0(f32 *state, f32 *spectrum, f32 *period, f32 *strength,
                   f32 *peaks, f32 *bins, s32 count, s32 limit)
{
    f32 scaled[256];
    f32 weights[100];
    f32 distances[100];
    s32 index;
    f32 maximum;
    f32 value;
    s32 n;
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
        func_00184BE8(peaks, harmonics, &index, &maximum);
        func_00184BE8(spectrum, length, &index, &value);
        maximum = value < maximum ? maximum : value;
        if (maximum == 0.0f) {
            factor = 1.0f;
        } else {
            factor = 1.0f / maximum;
        }

        if (D_0024078C > 0) {
            func_00184BB0(peaks, harmonics, factor, peaks);
        } else {
            func_00189530(peaks, harmonics, factor, peaks);
        }
        if (D_0024078C > 0) {
            func_00184BB0(spectrum, length, factor, scaled);
        } else {
            func_00189530(spectrum, length, factor, scaled);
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

        func_00187C08(peaks, bins, harmonics, weights, distances, &n, limit, 54.4f);
        func_00189198(current, weights, distances, n, &total, &refined, &confidence);
    } else {
        refined = current;
        confidence = 0.0f;
    }

    result = func_001899A8(*state * -0.5f + 4.5f, 13.0f, confidence);
    *state = result;
    *period = refined;
    *strength = result;
}
/* localdecomp:end func_001895F0 */

extern f32 func_00136D10(f32);

/* localdecomp:start func_001899A8 */
f32 func_001899A8(f32 low, f32 high, f32 correlation)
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
/* localdecomp:end func_001899A8 */

/* localdecomp:start func_00189A78 */
f32 func_00189A78(f32 score, f32 value, f32 previous, f32 period, f32 lastPeriod)
{
    if (score <= 0.01f) {
        value = 0.0f;
    }
    if (score >= 0.45f) {
        score -= 0.45f;
        if (score * (period * 0.5f) < 1.0f) {
            score += 0.071428575f;
        }
        if (value < score) {
            value = score;
        }
    }
    if (value < previous && previous >= 0.071428575f) {
        if (period < lastPeriod * 1.25f && period > lastPeriod * 0.8f) {
            value = value * 0.7f + previous * 0.3f;
        }
        if (value < 0.071428575f) {
            value += 0.071428575f;
        }
    }
    return value;
}
/* localdecomp:end func_00189A78 */

extern const f32 D_001BFD18[];

/* localdecomp:start func_00189BD0 */
f32 func_00189BD0(f32 *real, f32 *imag, s32 count, f32 period)
{
    /* The centered window spans offsets -111 through 111 in units of 1/32 bin. */
    const f32 *window = D_001BFD18 + 112;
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
        f32 *r;
        f32 *p;

        left = stop;
        center += step;
        bin = (center + 0x4000) >> 15;
        r = real + bin;
        p = imag + bin;
        re = *r;
        im = *p;
        offset = (left << 5) - ((center + 0x200) >> 10);
        stop = (center + edge + 0x4000) >> 15;

        energy = 1.0e-16f;
        start = left;
        r = real + start;
        p = imag + start;
        /* Outside the window all measured energy contributes to the error. */
        while (offset < -111) {
            x = *r++;
            y = *p++;
            energy += x * x + y * y;
            offset += 32;
            start++;
        }

        error = energy;
        while (offset < 112 && start < stop) {
            f32 w = window[offset];
            x = *r++;
            y = *p++;
            dx = x - re * w;
            dy = y - im * w;
            energy += x * x + y * y;
            error += dx * dx + dy * dy;
            offset += 32;
            start++;
        }

        while (start < stop) {
            start++;
            x = *r++;
            y = *p++;
            dx = x * x + y * y;
            energy += dx;
            error += dx;
        }
        sum += error / energy;
    }
    return 1.0f - sum / harmonics;
}
/* localdecomp:end func_00189BD0 */

/* localdecomp:start func_00189DE8 */
s32 func_00189DE8(f32 period, s32 limit)
{
    s32 length = (s32)(512.0f / period * 3.9f + 0.5f);

    return limit < length ? limit : length;
}
/* localdecomp:end func_00189DE8 */

/* localdecomp:start func_00189E30 */
void func_00189E30(f32 *src, f32 *dst)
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
/* localdecomp:end func_00189E30 */

/* localdecomp:start func_00189EB8 */
s32 func_00189EB8(f32 period)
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
/* localdecomp:end func_00189EB8 */

/* localdecomp:start func_00189FB0 */
f32 func_00189FB0(f32 energy)
{
    return func_00136D10(energy + 1.0f) * 28.333334f;
}
/* localdecomp:end func_00189FB0 */

extern void *(*D_00240780)(s32, s32);
extern s32 func_0018AC98(VoiceGate **, f32, s16);
extern s32 func_0018A6B8(VoiceHistogram **);

/* localdecomp:start func_00189FE8 */
s32 func_00189FE8(VoiceHandle *handle)
{
    VoiceEncoder *channel;
    VoiceActivity *activity;

    if (!handle || handle->magic != 0xFACE) {
        return 6100;
    }
    channel = handle->channel;
    activity = D_00240780(1, sizeof(*activity));
    channel->activity = activity;
    if (!activity) {
        return 6000;
    }
    if (func_0018AC98(&activity->gate, 8000.0f, 160)) {
        return 6000;
    }
    if (func_0018A6B8(&activity->histogram)) {
        return 6000;
    }
    activity->owner = handle;
    activity->gain = 0;
    activity->adjust = 0;
    return 0;
}
/* localdecomp:end func_00189FE8 */

extern void (*D_00240784)(void *);
extern s32 func_0018AD70(void **);
extern s32 func_0018A738(VoiceHistogram **);

/* localdecomp:start func_0018A098 */
s32 func_0018A098(VoiceHandle *handle)
{
    VoiceActivity *activity;

    if (!handle || handle->magic != 0xFACE) {
        return 6100;
    }
    if (handle->type != 10) {
        return 6110;
    }
    activity = handle->channel->activity;
    if (func_0018AD70((void **)&activity->gate)) {
        return 6120;
    }
    if (func_0018A738(&activity->histogram)) {
        return 6120;
    }
    if (activity) {
        D_00240784(activity);
    }
    return 0;
}
/* localdecomp:end func_0018A098 */

/* localdecomp:start func_0018A118 */
s32 func_0018A118(VoiceHandle *handle, u16 hold)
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
/* localdecomp:end func_0018A118 */

/* localdecomp:start func_0018A160 */
s32 func_0018A160(VoiceHandle *handle, u16 sensitivity)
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
/* localdecomp:end func_0018A160 */

/* localdecomp:start func_0018A1B8 */
s32 func_0018A1B8(VoiceHandle *handle, s16 *active)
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
/* localdecomp:end func_0018A1B8 */
