#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00189098(f32);
extern f32 func_00189148(s32);
extern s32 func_00188718(f32 *, s32, s32 *, s32, f32, f32, f32 *, f32 *, s32 *);
/* --- end of declarations from other files --- */

extern const f32 D_001BE660[];
extern f32 func_00185480(const f32 *, const f32 *, s32);
extern f32 func_00185320(f32, s32 *, s32, f32 *, s32, f32);
extern s32 func_001889C0(f32 *, f32, f32, f32 *);
extern s32 func_00188AA8(f32 *, s32 *, s32 *);
extern void func_00188C50(f32 *, s32 *, s32 *, s32 *);
extern void func_00188E08(f32 *, s32, s32 *, s32 *, s32 *);
extern f32 func_00188F48(s32, s32 *, s32, f32 *, s32, f32, f32 *);

/* localdecomp:start func_00188718 */
s32 func_00188718(f32 *energy, s32 count, s32 *indices, s32 n, f32 previous, f32 strength,
                  f32 *periods, f32 *strengths, s32 *chosen)
{
    s32 choices[8];
    f32 scores[74];
    f32 tracked;
    s32 best;
    s32 size;
    f32 value;
    f32 scale = func_00185480(energy, energy, count) + 1.0e-6f;
    f32 temp;
    s32 i;
    s32 prior;
    s32 keep;
    s32 last;

    scale = 10.0f / scale;
    for (i = 0; i < 74; i += 2) {
        scores[i] = func_00185320(D_001BE660[i], indices, n, energy, count, scale);
    }
    for (i = 1; i < 74; i += 2) {
        scores[i] = scores[i - 1];
    }
    prior = func_001889C0(scores, previous, strength, &tracked);
    temp = tracked;
    tracked = scores[prior];
    scores[prior] = temp;
    size = func_00188AA8(scores, choices, &best);
    func_00188C50(scores, choices, &size, &best);
    func_00188E08(scores, prior, choices, &size, &best);
    temp = tracked;
    tracked = scores[prior];
    scores[prior] = temp;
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
            periods[keep] = func_00188F48(index, indices, n, energy, count, scale, &value);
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
/* localdecomp:end func_00188718 */

/* localdecomp:start func_001889C0 */
s32 func_001889C0(f32 *scores, f32 period, f32 strength, f32 *output)
{
    f32 low = period * 0.75f;
    f32 high = period * 1.333f;
    f32 best;
    s32 i = 0;
    s32 index;

    while (D_001BE660[i] < low) {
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
    } while (i < 74 && D_001BE660[i] <= high);
    *output = best < strength ? (strength + best) * 0.5f : best;
    return index;
}
/* localdecomp:end func_001889C0 */

extern void func_00184BE8(f32 *, s32, s32 *, f32 *);

/* localdecomp:start func_00188AA8 */
s32 func_00188AA8(f32 *scores, s32 *indices, s32 *chosen)
{
    s32 index;
    f32 value;
    s32 end = 73;
    s32 n = 0;
    s32 best = 0;
    f32 previous = -1.0f;

    while (n < 5) {
        f32 cutoff;

        func_00184BE8(scores, end + 1, &index, &value);
        if (value < previous * 0.78f) {
            break;
        }
        indices[n] = index;
        if (value >= previous * 0.84f) {
            best = n;
        }
        end = index;
        previous = value;
        n++;
        cutoff = D_001BE660[end] * 0.83333333f;
        if (cutoff < D_001BE660[0]) {
            break;
        }
        while (cutoff < D_001BE660[end]) {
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
    return n;
}
/* localdecomp:end func_00188AA8 */

/* localdecomp:start func_00188C50 */
void func_00188C50(f32 *scores, s32 *indices, s32 *size, s32 *chosen)
{
    s32 best = *chosen;
    s32 count = *size;
    s32 index = indices[count - 1];
    f32 period = D_001BE660[index];
    s32 offset;
    f32 value;

    if (period <= 30.0f) {
        f32 threshold = scores[index] * 0.2f;
        s32 weak = 0;
        f32 target;

        target = period + period;
        do {
            index++;
        } while (D_001BE660[index] < target);
        if (scores[index - 1] < threshold && scores[index] < threshold) {
            weak = 1;
        }
        target = period * 3.0f;
        do {
            index++;
        } while (D_001BE660[index] < target);
        if (scores[index - 1] < threshold && scores[index] < threshold) {
            weak = 1;
        }
        if (weak == 1) {
            if (count == 1) {
                func_00184BE8(scores + index, 74 - index, &offset, &value);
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
/* localdecomp:end func_00188C50 */

/* localdecomp:start func_00188E08 */
void func_00188E08(f32 *scores, s32 candidate, s32 *indices, s32 *size, s32 *chosen)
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
/* localdecomp:end func_00188E08 */

/* localdecomp:start func_00188F48 */
f32 func_00188F48(s32 index, s32 *indices, s32 n, f32 *energy, s32 count, f32 scale, f32 *score)
{
    f32 candidates[2];
    f32 period = D_001BE660[index];
    s32 length = 0;
    s32 i;

    if (index > 0) {
        candidates[length++] = (period + D_001BE660[index - 1]) * 0.5f;
    }
    index++;
    if (index < 74) {
        candidates[length++] = (period + D_001BE660[index]) * 0.5f;
    }
    for (i = 0; i < length; i++) {
        f32 candidate = candidates[i];
        f32 value = func_00185320(candidate, indices, n, energy, count, scale);
        if (*score < value) {
            *score = value;
            period = candidate;
        }
    }
    return period;
}
/* localdecomp:end func_00188F48 */

extern f32 func_00136CF8(f32);

/* localdecomp:start func_00189098 */
s32 func_00189098(f32 value)
{
    f32 code;

    value = value > 8.0f ? value : 8.0f;
    value = value > 160.0f ? 160.0f : value;
    code = (5.075174f - func_00136CF8(value)) * 85.12109375f;
    return (s32)(code > 0.0f ? code + 0.5f : code - 0.5f);
}
/* localdecomp:end func_00189098 */

extern f32 func_00136CE0(f32);

/* localdecomp:start func_00189148 */
f32 func_00189148(s32 code)
{
    return func_00136CE0(5.075174f - code * 0.01174797f);
}
/* localdecomp:end func_00189148 */
