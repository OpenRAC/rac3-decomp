#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 voice_quantize_period(f32);
extern f32 voice_decode_period(s32);
extern s32 voice_rank_periods(f32 *, s32, s32 *, s32, f32, f32, f32 *, f32 *, s32 *);
/* --- end of declarations from other files --- */

extern const f32 voice_period_table[];
extern f32 func_00185480(const f32 *, const f32 *, s32);
extern f32 func_00185320(f32, s32 *, s32, f32 *, s32, f32);
extern s32 voice_track_period(f32 *, f32, f32, f32 *);
extern s32 voice_shortlist_periods(f32 *, s32 *, s32 *);
extern void voice_reject_short_period(f32 *, s32 *, s32 *, s32 *);
extern void voice_insert_tracked_period(f32 *, s32, s32 *, s32 *, s32 *);
extern f32 voice_refine_period_index(s32, s32 *, s32, f32 *, s32, f32, f32 *);

/* localdecomp:start voice_rank_periods */
/* voice_rank_periods: Score pitch periods from count energy bins and peakCount indices. Bias
 * toward previous using strength and return the number of periods and strengths retained. Write
 * the chosen index. */
s32 voice_rank_periods(f32 *energy, s32 count, s32 *indices, s32 peakCount, f32 previous, f32 strength,
                  f32 *periods, f32 *strengths, s32 *chosen)
{
    s32 choices[8];
    f32 scores[74];
    f32 tracked;
    s32 best;
    s32 size;
    f32 value;
    f32 scale = func_00185480(energy, energy, count) + 1.0e-6f;
    f32 savedScore;
    s32 i;
    s32 prior;
    s32 keep;
    s32 last;

    scale = 10.0f / scale;
    /* Evaluate alternate periods first and reuse each score for its neighbor. */
    for (i = 0; i < 74; i += 2) {
        scores[i] = func_00185320(voice_period_table[i], indices, peakCount, energy, count, scale);
    }
    for (i = 1; i < 74; i += 2) {
        scores[i] = scores[i - 1];
    }
    prior = voice_track_period(scores, previous, strength, &tracked);
    savedScore = tracked;
    tracked = scores[prior];
    scores[prior] = savedScore;
    size = voice_shortlist_periods(scores, choices, &best);
    voice_reject_short_period(scores, choices, &size, &best);
    voice_insert_tracked_period(scores, prior, choices, &size, &best);
    savedScore = tracked;
    tracked = scores[prior];
    scores[prior] = savedScore;
    last = size - 1;
    keep = 0;
    for (i = 0; i < size; i++) {
        if (i == 0 || i == last || i == best) {
            s32 index;

            if (i == best) {
                *chosen = keep;
            }
            index = choices[i];
            value = scores[index];
            periods[keep] = voice_refine_period_index(index, indices, peakCount, energy, count, scale, &value);
            if (index == prior) {
                value = value < strength ? (strength + value) * 0.5f : value;
            }
            strengths[keep] = value;
            keep++;
        }
    }
    size = keep;
    return size;
}
/* localdecomp:end voice_rank_periods */

/* localdecomp:start voice_track_period */
/* voice_track_period: Find the strongest of scores near period. Return its index and blend the
 * score with prior strength in output. */
s32 voice_track_period(f32 *scores, f32 period, f32 strength, f32 *output)
{
    f32 low = period * 0.75f;
    f32 high = period * 1.333f;
    f32 best;
    s32 i = 0;
    s32 index;

    while (voice_period_table[i] < low) {
        i++;
    }
    best = scores[i];
    index = i;
    do {
        if (scores[i] > best) {
            best = scores[i];
            index = i;
        }
        i++;
    } while (i < 74 && voice_period_table[i] <= high);
    *output = best < strength ? (strength + best) * 0.5f : best;
    return index;
}
/* localdecomp:end voice_track_period */

extern void voice_find_peak(f32 *, s32, s32 *, f32 *);

/* localdecomp:start voice_shortlist_periods */
/* voice_shortlist_periods: Select up to five separated maxima from scores. Write indices and the
 * chosen rank and return the number retained. */
s32 voice_shortlist_periods(f32 *scores, s32 *indices, s32 *chosen)
{
    s32 index;
    f32 value;
    s32 end = 73;
    s32 found = 0;
    s32 best = 0;
    f32 previous = -1.0f;

    while (found < 5) {
        f32 cutoff;

        voice_find_peak(scores, end + 1, &index, &value);
        if (value < previous * 0.78f) {
            break;
        }
        indices[found] = index;
        if (value >= previous * 0.84f) {
            best = found;
        }
        end = index;
        previous = value;
        found++;
        cutoff = voice_period_table[end] * 0.83333333f;
        if (cutoff < voice_period_table[0]) {
            break;
        }
        while (cutoff < voice_period_table[end]) {
            end--;
        }
        while (end >= 0 && scores[end] < scores[end + 1]) {
            end--;
        }
        if (end < 0) {
            break;
        }
    }
    *chosen = best;
    return found;
}
/* localdecomp:end voice_shortlist_periods */

/* localdecomp:start voice_reject_short_period */
/* voice_reject_short_period: Test the last of size candidate indices against scores at twice and
 * three times its period. Remove or replace a weak candidate and adjust chosen. */
void voice_reject_short_period(f32 *scores, s32 *indices, s32 *size, s32 *chosen)
{
    s32 best = *chosen;
    s32 count = *size;
    s32 index = indices[count - 1];
    f32 period = voice_period_table[index];
    s32 offset;
    f32 value;

    if (period <= 30.0f) {
        f32 threshold = scores[index] * 0.2f;
        s32 weak = 0;
        f32 target;

        target = period + period;
        do {
            index++;
        } while (voice_period_table[index] < target);
        if (scores[index - 1] < threshold && scores[index] < threshold) {
            weak = 1;
        }
        target = period * 3.0f;
        do {
            index++;
        } while (voice_period_table[index] < target);
        if (scores[index - 1] < threshold && scores[index] < threshold) {
            weak = 1;
        }
        if (weak == 1) {
            if (count == 1) {
                voice_find_peak(scores + index, 74 - index, &offset, &value);
                indices[0] = offset + index;
            } else {
                count--;
                if (best == count) {
                    best = 0;
                }
            }
        }
    }
    *chosen = best;
    *size = count;
}
/* localdecomp:end voice_reject_short_period */

/* localdecomp:start voice_insert_tracked_period */
/* voice_insert_tracked_period: Insert candidate among indices when its relative scores justify
 * keeping it. Update size and chosen. */
void voice_insert_tracked_period(f32 *scores, s32 candidate, s32 *indices, s32 *size, s32 *chosen)
{
    s32 count = *size;
    s32 best = *chosen;
    s32 found = 0;
    s32 i;
    s32 pos;

    for (i = 0; i < count; i++) {
        if (candidate == indices[i]) {
            found = 1;
        }
        if (indices[i] < candidate) {
            break;
        }
    }
    pos = i;
    if (!found) {
        f32 threshold;
        f32 value = scores[candidate];
        f32 minimum = scores[indices[0]] * 0.72f;
        threshold = scores[indices[best]] * 0.84f;

        if ((pos == count && minimum <= value) || (best < pos && threshold <= value)) {
            for (i = count; i > pos; i--) {
                indices[i] = indices[i - 1];
            }
            indices[pos] = candidate;
            if (threshold <= value) {
                best = pos;
            }
            count++;
        }
    }
    *chosen = best;
    *size = count;
}
/* localdecomp:end voice_insert_tracked_period */

/* localdecomp:start voice_refine_period_index */
/* voice_refine_period_index: Test midpoints beside index using peakCount indices, count energy
 * bins and scale. Update score and return the best period. */
f32 voice_refine_period_index(s32 index, s32 *indices, s32 peakCount, f32 *energy, s32 count, f32 scale, f32 *score)
{
    f32 candidates[2];
    f32 period = voice_period_table[index];
    s32 length = 0;
    s32 i;

    if (index > 0) {
        candidates[length++] = (period + voice_period_table[index - 1]) * 0.5f;
    }
    index++;
    if (index < 74) {
        candidates[length++] = (period + voice_period_table[index]) * 0.5f;
    }
    for (i = 0; i < length; i++) {
        f32 candidate = candidates[i];
        f32 value = func_00185320(candidate, indices, peakCount, energy, count, scale);
        if (*score < value) {
            *score = value;
            period = candidate;
        }
    }
    return period;
}
/* localdecomp:end voice_refine_period_index */

extern f32 func_00136CF8(f32);

/* localdecomp:start voice_quantize_period */
/* voice_quantize_period: Clamp period to 8 through 160 samples and return the rounded log pitch
 * code. */
s32 voice_quantize_period(f32 period)
{
    f32 code;

    period = period > 8.0f ? period : 8.0f;
    period = period > 160.0f ? 160.0f : period;
    code = (5.075174f - func_00136CF8(period)) * 85.12109375f;
    return (s32)(code > 0.0f ? code + 0.5f : code - 0.5f);
}
/* localdecomp:end voice_quantize_period */

extern f32 func_00136CE0(f32);

/* localdecomp:start voice_decode_period */
/* voice_decode_period: Return the pitch period in samples for the logarithmic code. */
f32 voice_decode_period(s32 code)
{
    return func_00136CE0(5.075174f - code * 0.01174797f);
}
/* localdecomp:end voice_decode_period */

LINKER_REMNANT("asm/mp_core/remnants", func_00189190);
