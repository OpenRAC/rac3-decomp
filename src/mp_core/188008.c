#include "structs/mp_voice_encoder.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern f32 func_00136CC8(f32);

/* localdecomp:start func_00188008 */
void func_00188008(s32 count, const f32 *src, f32 *dst)
{
    while (count) {
        count--;
        *dst++ = func_00136CC8(*src++);
    }
}
/* localdecomp:end func_00188008 */

extern f32 func_001882F0(f32, f32, f32, f32);
extern void func_00188280(SampleRing *, f32 *, s32 *, s32, f32);
extern f32 func_001883C8(f32 *, s32, f32, f32, f32 *);
extern f32 func_00188170(f32, f32, f32, f32 *, f32);

/* localdecomp:start func_00188068 */
void func_00188068(VoiceEncoder *state, f32 *frame, s32 center, s16 mode,
                   f32 level, s32 doubled)
{
    /* The caller supplies mode in a3, independently of the flag in t0. */
    f32 samples[264];
    s32 length;
    f32 score;
    f32 *current = frame + 2;
    f32 period = func_001882F0(state->period, current[0], state->strength, current[1]);

    if (doubled == 1) {
        period += period;
    }
    func_00188280(state->ring, samples, &length, center, period);
    frame[0] = func_001883C8(samples, length, period, 0.1f, &score);
    if (doubled == 1) {
        frame[0] *= 0.5f;
    }
    frame[1] = func_00188170(state->strength, current[1], level, &state->level, score);
}
/* localdecomp:end func_00188068 */

/* localdecomp:start func_00188170 */
f32 func_00188170(f32 left, f32 right, f32 level, f32 *previous, f32 score)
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
/* localdecomp:end func_00188170 */

extern s32 func_00189EB8(f32);
extern void func_001873E0(SampleRing *, s32, s32, f32 *);
extern void func_00186FE0(f32 *, s32);

/* localdecomp:start func_00188280 */
void func_00188280(SampleRing *ring, f32 *dst, s32 *length, s32 center, f32 period)
{
    *length = func_00189EB8(period);
    func_001873E0(ring, center, *length, dst);
    func_00186FE0(dst, *length);
}
/* localdecomp:end func_00188280 */

/* localdecomp:start func_001882F0 */
f32 func_001882F0(f32 first, f32 second, f32 strength1, f32 strength2)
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
/* localdecomp:end func_001882F0 */

extern const f32 D_00240970 __attribute__((section(".lit")));
extern f32 func_00185480(const f32 *, const f32 *, s32);
extern f32 func_00187DA0(f32, f32, f32, f32 *);
extern f32 sqrtf(f32);

/* localdecomp:start func_001883C8 */
f32 func_001883C8(f32 *samples, s32 length, f32 period, f32 fraction, f32 *score)
{
    f32 values[3];
    f32 best = D_00240970;
    s32 width;
    s32 low;
    s32 high;
    s32 i;
    s32 n = 0;
    s32 chosen = 0;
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
    if (low < 8) {
        low = 8;
    }
    if (high > 160) {
        high = 160;
    }
    i = low;
    do {
        f32 value = func_00185480(samples, samples + i, length - i);

        if (value > best) {
            best = value;
            chosen = n;
            values[0] = values[1];
        } else if (chosen == n - 1) {
            values[2] = value;
        }
        values[1] = value;
        n++;
        i++;
    } while (i <= high);
    lag = chosen + low;
    if (lag > low && lag < high) {
        result = lag + func_00187DA0(values[0], best, values[2], score);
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
/* localdecomp:end func_001883C8 */
