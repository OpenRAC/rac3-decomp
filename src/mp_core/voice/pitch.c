#include "structs/mp_voice_encoder.h"
#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* These objects use the small-data area. Ps2EeAs needs their sizes before first use. */
__asm__(".extern voice_energy_band_edges, 28");
__asm__(".extern voice_energy_band_scales, 24");

extern f32 *voice_cosine_table;

/* localdecomp:start voice_search_cosine_peak */
/* voice_search_cosine_peak: Test positions from start to end by step. Add count weighted cosine
 * terms to initial using indices and weights. Update maximum and peak when the score improves. */
void voice_search_cosine_peak(f32 *maximum, f32 step, f32 start, f32 end, s32 count,
                   const f32 *weights, f32 initial, const s32 *indices, f32 *peak)
{
    f32 factor = 4096.0f;
    f32 position;
    s32 i;

    for (position = start; position <= end; position += step) {
        s32 phase = (s32)(position * factor + 0.5f);
        f32 sum = initial;
        for (i = 0; i < count; i++) {
            sum += weights[i] * voice_cosine_table[((u32)phase * indices[i] + 0x800000) >> 24];
        }
        if (*maximum < sum) {
            *maximum = sum;
            *peak = position;
        }
    }
}
/* localdecomp:end voice_search_cosine_peak */

extern void *(*voice_allocate)(s32, s32);
extern void *func_00184F30(void *, s32, s32);

/* localdecomp:start voice_create_pitch_history */
/* voice_create_pitch_history: Allocate a 13-sample history in out. Return 0 on success or 1 on
 * bad output or allocation failure. */
s32 voice_create_pitch_history(PitchHistory **out)
{
    PitchHistory *state;

    if (!out) {
        return 1;
    }
    *out = 0;
    state = voice_allocate(1, sizeof(*state));
    if (!state) {
        return 1;
    }
    *out = state;
    state->history = voice_allocate(13, sizeof(f32));
    if (!state->history) {
        return 1;
    }
    state->period = 1000.0f;
    state->index = 0;
    func_00184F30(state->history, 0, 13 * sizeof(f32));
    return 0;
}
/* localdecomp:end voice_create_pitch_history */

extern void (*voice_release)(void *);

/* localdecomp:start voice_free_pitch_history */
/* voice_free_pitch_history: Free the history array and its owner in out. Return 0 without
 * clearing the caller's pointer. */
s32 voice_free_pitch_history(PitchHistory **out)
{
    PitchHistory *state = *out;

    if (state) {
        if (state->history) {
            voice_release(state->history);
            state->history = 0;
        }
        voice_release(state);
    }
    return 0;
}
/* localdecomp:end voice_free_pitch_history */

extern void voice_read_window(void *, s32, s32, f32 *);

/* localdecomp:start voice_find_window_shift */
/* voice_find_window_shift: Read source around center into work and update the four phases of
 * state. Return a shift limited to 40 samples either way using span. */
s32 voice_find_window_shift(PhaseState *state, void *source, s32 center, s32 span, f32 *work)
{
    f32 *powers = state->power;
    f32 *products = state->product;
    s32 phase = state->phase;
    f32 power = powers[phase];
    f32 product = products[phase];
    f32 totalPower = state->totalPower;
    f32 totalProduct = state->totalProduct;
    s32 start = state->offset - 150;
    s32 peakOffset = 0;
    s32 i;
    s32 shift;
    f32 scaled;
    f32 denominator = 1.0f;
    f32 numerator = 0.16f;

    voice_read_window(source, center, 161, work);
    for (i = 0; i < 160; i += 2) {
        f32 x = work[0] * 0.031005859375f;
        f32 oldPower;
        f32 oldProduct;
        f32 norm;

        power = x * work[0] + power * 0.968994140625f;
        product = x * work[1] + product * 0.968994140625f;
        /* Compare each phase with the running power and adjacent-sample product. */
        phase = (phase + 1) % 4;
        oldPower = powers[phase];
        oldProduct = products[phase];
        powers[phase] = power;
        products[phase] = product;

        /* Compare this phase with the totals before replacing its old contribution. */
        x = __builtin_fabsf(product * totalPower - power * totalProduct);
        norm = totalPower * power;
        totalPower = totalPower + power - oldPower;
        totalProduct = totalProduct + product - oldProduct;
        if (i >= start && x * denominator > norm * numerator) {
            denominator = norm;
            numerator = x;
            peakOffset = i;
        }
        work += 2;
    }
    state->phase = phase;
    state->totalPower = totalPower;
    state->totalProduct = totalProduct;
    state->offset = peakOffset;
    if (peakOffset > 80) {
        scaled = (160 - peakOffset) * (f32)(center - (span >> 1)) * 0.0125f;
        shift = (s32)(scaled + 0.5f);
        if (shift > 40) {
            shift = 40;
        }
    } else {
        scaled = peakOffset * (center - (span >> 1)) * 0.0125f;
        shift = (s32)(scaled + 0.5f);
        shift = -shift;
        if (shift < -40) {
            shift = -40;
        }
    }
    return shift;
}
/* localdecomp:end voice_find_window_shift */

/* localdecomp:start voice_create_phase_state */
/* voice_create_phase_state: Allocate and clear the phase tracker in out. Return 0 or 1 on
 * allocation failure. */
s32 voice_create_phase_state(PhaseState **out)
{
    PhaseState *state = voice_allocate(1, sizeof(*state));

    *out = state;
    if (!state) {
        return 1;
    }
    state->offset = 0;
    state->totalPower = 0.0f;
    state->totalProduct = 0.0f;
    state->phase = 0;
    func_00184F30(state->power, 0, sizeof(state->power));
    func_00184F30(state->product, 0, sizeof(state->product));
    return 0;
}
/* localdecomp:end voice_create_phase_state */

/* localdecomp:start voice_free_phase_state */
/* voice_free_phase_state: Release the tracker in out, clear the pointer and return 0. */
s32 voice_free_phase_state(PhaseState **out)
{
    if (*out) {
        voice_release(*out);
        *out = 0;
    }
    return 0;
}
/* localdecomp:end voice_free_phase_state */

extern f32 voice_energy_band_edges[7];
extern f32 voice_energy_band_scales[6];
extern const f32 voice_energy_polynomials[][6];

typedef union {
    u32 bits;
    f32 sample;
} FloatWord;

/* localdecomp:start voice_map_bin_energy */
/* voice_map_bin_energy: Clamp input to the lowest edge and return the selected band's
 * fifth-degree polynomial response. */
f32 voice_map_bin_energy(f32 input)
{
    const f32 *edge = voice_energy_band_edges;
    const f32 *coeff;
    s32 band;
    f32 result;
    FloatWord scaled;

    scaled.sample = input;
    if (scaled.sample <= edge[6]) {
        scaled.sample = edge[6];
    }
    if (scaled.sample > edge[3]) {
        if (scaled.sample > edge[2]) {
            band = scaled.sample > edge[1] ? 0 : 1;
        } else {
            band = 2;
        }
    } else if (scaled.sample <= edge[4]) {
        band = scaled.sample <= edge[5] ? 5 : 4;
    } else {
        band = 3;
    }

    coeff = voice_energy_polynomials[band];
    scaled.sample *= voice_energy_band_scales[band];
    /* Evaluate the six coefficients in descending order. */
    result = *coeff++;
    result *= scaled.sample;
    result += *coeff++;
    result *= scaled.sample;
    result += *coeff++;
    result *= scaled.sample;
    result += *coeff++;
    result *= scaled.sample;
    result += *coeff++;
    result *= scaled.sample;
    result += *coeff;
    return result;
}
/* localdecomp:end voice_map_bin_energy */

extern void voice_complex_energy(const f32 *, const f32 *, s32, f32 *);
extern void voice_find_peak(f32 *, s32, s32 *, f32 *);
extern s32 voice_energy_band_limit(const f32 *, s32);
extern void voice_select_spectral_peaks(f32 *, s32, f32, s32 *, s32 *);
extern f32 voice_map_bin_energy(f32);
extern s32 voice_rank_periods(f32 *, s32, s32 *, s32, f32, f32, f32 *, f32 *, s32 *);
extern s32 voice_harmonic_limit(f32, s32);
extern f32 voice_harmonic_fit(f32 *, f32 *, s32, f32);
extern s32 voice_choose_pitch_candidate(const f32 *, s32, s32);
extern void voice_save_pitch(f32 *, f32, f32);

/* localdecomp:start voice_estimate_period */
/* voice_estimate_period: Derive peak candidates from real and imag, score their spectral fit and
 * save the chosen period and strength in history. Return the period. */
f32 voice_estimate_period(f32 *real, f32 *imag, f32 *history)
{
    f32 energy[92];
    f32 strengths[4];
    f32 periods[4];
    f32 scores[4];
    s32 indices[48];
    s32 i;
    f32 peak;
    s32 peakCount;
    s32 chosen;
    s32 count;
    s32 candidates;
    f32 period;

    voice_complex_energy(real, imag, 92, energy);
    voice_find_peak(energy, 92, &i, &peak);
    count = voice_energy_band_limit(energy, 86);
    voice_select_spectral_peaks(energy, count, peak, indices, &peakCount);
    if (peak > 0.0f) {
        peak = 1.0f / peak;
    }
    for (i = count - 1; i >= 0; i--) {
        energy[i] *= peak;
        energy[i] = voice_map_bin_energy(energy[i]);
    }

    candidates = voice_rank_periods(energy, count, indices, peakCount, history[0], history[1],
                               periods, strengths, &chosen);
    count = voice_harmonic_limit(periods[candidates - 1], count);
    for (i = candidates - 1; i >= 0; i--) {
        scores[i] = voice_harmonic_fit(real, imag, count, periods[i]);
    }

    chosen = voice_choose_pitch_candidate(scores, candidates, chosen);
    period = periods[chosen];
    voice_save_pitch(history, period, strengths[chosen]);
    return period;
}
/* localdecomp:end voice_estimate_period */

extern const u8 voice_period_table[];

/* localdecomp:start voice_period_candidates */
/* voice_period_candidates: Return the pitch search table through data and its 74 entries through
 * size. */
void voice_period_candidates(const u8 **data, s32 *size) {
    *data = voice_period_table;
    *size = 74;
}
/* localdecomp:end voice_period_candidates */

/* These objects use the small-data area. Ps2EeAs needs their sizes before first use. */
__asm__(".extern voice_pitch_preferred_ratio, 4");

extern void *(*voice_allocate)(s32, s32);
extern void (*voice_release)(void *);

/* localdecomp:start voice_create_period_state */
/* voice_create_period_state: Allocate a tracker in out with initial period 100. Return 0 or 1 on
 * allocation failure. */
s32 voice_create_period_state(PeriodState **out)
{
    *out = voice_allocate(1, sizeof(**out));
    if (!*out) {
        return 1;
    }
    (*out)->period = 100.0f;
    (*out)->index = 0;
    return 0;
}
/* localdecomp:end voice_create_period_state */

/* localdecomp:start voice_free_period_state */
/* voice_free_period_state: Release and clear the tracker in out. Return 0. */
s32 voice_free_period_state(PeriodState **out)
{
    if (*out) {
        voice_release(*out);
        *out = 0;
    }
    return 0;
}
/* localdecomp:end voice_free_period_state */

/* localdecomp:start voice_energy_band_limit */
/* voice_energy_band_limit: Scan count energy bins from the high end until reaching five percent
 * of total energy. Return the padded cutoff with a minimum of 76. */
s32 voice_energy_band_limit(const f32 *energy, s32 count)
{
    f32 limit;
    f32 sum;
    s32 i;
    s32 last = count - 1;

    limit = 0.0f;
    for (i = last; i >= 0; i--) {
        limit += energy[i];
    }
    limit *= 0.05f;
    sum = 0.0f;
    for (i = last; i >= 0; i--) {
        sum += energy[i];
        if (sum >= limit) {
            break;
        }
    }
    i += 2;
    return i > 75 ? i : 76;
}
/* localdecomp:end voice_energy_band_limit */

extern f32 voice_pitch_preferred_ratio;
extern f32 voice_pitch_last_ratio;
extern f32 voice_pitch_endpoint_ratio;

/* localdecomp:start voice_choose_pitch_candidate */
/* voice_choose_pitch_candidate: Compare scores in values at zero, index and the last of count
 * entries. Return the index selected by the relative thresholds. */
s32 voice_choose_pitch_candidate(const f32 *values, s32 count, s32 index)
{
    s32 result = 0;
    s32 last = count - 1;

    if (index < last) {
        if (!index || voice_pitch_preferred_ratio * values[0] <= values[index]) {
            if (voice_pitch_last_ratio * values[index] <= values[last]) {
                result = last;
            } else {
                result = index;
            }
        }
    } else {
        f32 first = values[0];
        if (voice_pitch_endpoint_ratio * first <= values[last]) {
            result = last;
        }
    }
    return result;
}
/* localdecomp:end voice_choose_pitch_candidate */

/* localdecomp:start voice_save_pitch */
/* voice_save_pitch: Save period and strength in dst for the next search. */
void voice_save_pitch(f32 *dst, f32 period, f32 strength) {
    dst[0] = period;
    dst[1] = strength;
}
/* localdecomp:end voice_save_pitch */
