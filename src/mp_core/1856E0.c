#include "structs/mp_voice_encoder.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* These objects use the small-data area. Ps2EeAs needs their sizes before first use. */
__asm__(".extern D_00240830, 28");
__asm__(".extern D_00240850, 24");

extern f32 *D_002407A4;

/* localdecomp:start func_001856E0 */
void func_001856E0(f32 *maximum, f32 step, f32 start, f32 end, s32 count,
                   const f32 *weights, f32 initial, const s32 *indices, f32 *peak)
{
    f32 factor = 4096.0f;
    f32 position;
    s32 i;

    for (position = start; position <= end; position += step) {
        s32 scale = (s32)(position * factor + 0.5f);
        f32 sum = initial;
        for (i = 0; i < count; i++) {
            sum += weights[i] * D_002407A4[((u32)scale * indices[i] + 0x800000) >> 24];
        }
        if (*maximum < sum) {
            *maximum = sum;
            *peak = position;
        }
    }
}
/* localdecomp:end func_001856E0 */

extern void *(*D_00240780)(s32, s32);
extern void *func_00184F30(void *, s32, s32);

/* localdecomp:start func_001857A8 */
s32 func_001857A8(PitchHistory **out)
{
    PitchHistory *p;

    if (!out) {
        return 1;
    }
    *out = 0;
    p = D_00240780(1, sizeof(*p));
    if (!p) {
        return 1;
    }
    *out = p;
    p->history = D_00240780(13, sizeof(f32));
    if (!p->history) {
        return 1;
    }
    p->period = 1000.0f;
    p->index = 0;
    func_00184F30(p->history, 0, 13 * sizeof(f32));
    return 0;
}
/* localdecomp:end func_001857A8 */

extern void (*D_00240784)(void *);

/* localdecomp:start func_00185840 */
s32 func_00185840(PitchHistory **out)
{
    PitchHistory *p = *out;

    if (p) {
        if (p->history) {
            D_00240784(p->history);
            p->history = 0;
        }
        D_00240784(p);
    }
    return 0;
}
/* localdecomp:end func_00185840 */

extern void func_001873E0(void *, s32, s32, f32 *);

/* localdecomp:start func_00185898 */
s32 func_00185898(PhaseState *state, void *source, s32 center, s32 span, f32 *work)
{
    f32 *powers = state->power;
    f32 *products = state->product;
    s32 phase = state->phase;
    f32 power = powers[phase];
    f32 product = products[phase];
    f32 totalPower = state->totalPower;
    f32 totalProduct = state->totalProduct;
    s32 start = state->offset - 150;
    s32 best = 0;
    s32 i;
    s32 shift;
    f32 scaled;
    f32 denominator = 1.0f;
    f32 numerator = 0.16f;

    func_001873E0(source, center, 161, work);
    for (i = 0; i < 160; i += 2) {
        f32 x = work[0] * 0.031005859375f;
        f32 oldPower;
        f32 oldProduct;
        f32 norm;

        power = x * work[0] + power * 0.968994140625f;
        product = x * work[1] + product * 0.968994140625f;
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
            best = i;
        }
        work += 2;
    }
    state->phase = phase;
    state->totalPower = totalPower;
    state->totalProduct = totalProduct;
    state->offset = best;
    if (best > 80) {
        scaled = (160 - best) * (f32)(center - (span >> 1)) * 0.0125f;
        shift = (s32)(scaled + 0.5f);
        if (shift > 40) {
            shift = 40;
        }
    } else {
        scaled = best * (center - (span >> 1)) * 0.0125f;
        shift = (s32)(scaled + 0.5f);
        shift = -shift;
        if (shift < -40) {
            shift = -40;
        }
    }
    return shift;
}
/* localdecomp:end func_00185898 */

/* localdecomp:start func_00185B30 */
s32 func_00185B30(PhaseState **out)
{
    PhaseState *state = D_00240780(1, sizeof(*state));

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
/* localdecomp:end func_00185B30 */

/* localdecomp:start func_00185BB8 */
s32 func_00185BB8(PhaseState **out)
{
    if (*out) {
        D_00240784(*out);
        *out = 0;
    }
    return 0;
}
/* localdecomp:end func_00185BB8 */

extern f32 D_00240830[7];
extern f32 D_00240850[6];
extern const f32 D_001BE788[][6];

typedef union {
    u32 bits;
    f32 sample;
} FloatWord;

/* localdecomp:start func_00185BF8 */
f32 func_00185BF8(f32 input)
{
    const f32 *edge = D_00240830;
    const f32 *p;
    s32 band;
    f32 result;
    FloatWord x;

    x.sample = input;
    if (x.sample <= edge[6]) {
        x.sample = edge[6];
    }
    if (x.sample > edge[3]) {
        if (x.sample > edge[2]) {
            band = x.sample > edge[1] ? 0 : 1;
        } else {
            band = 2;
        }
    } else if (x.sample <= edge[4]) {
        band = x.sample <= edge[5] ? 5 : 4;
    } else {
        band = 3;
    }

    p = D_001BE788[band];
    x.sample *= D_00240850[band];
    /* Evaluate the six coefficients in descending order. */
    result = *p++;
    result *= x.sample;
    result += *p++;
    result *= x.sample;
    result += *p++;
    result *= x.sample;
    result += *p++;
    result *= x.sample;
    result += *p++;
    result *= x.sample;
    result += *p;
    return result;
}
/* localdecomp:end func_00185BF8 */

extern void func_00184B70(const f32 *, const f32 *, s32, f32 *);
extern void func_00184BE8(f32 *, s32, s32 *, f32 *);
extern s32 func_00186020(const f32 *, s32);
extern void func_00186180(f32 *, s32, f32, s32 *, s32 *);
extern f32 func_00185BF8(f32);
extern s32 func_00188718(f32 *, s32, s32 *, s32, f32, f32, f32 *, f32 *, s32 *);
extern s32 func_00189DE8(f32, s32);
extern f32 func_00189BD0(f32 *, f32 *, s32, f32);
extern s32 func_001860D0(const f32 *, s32, s32);
extern void func_00186170(f32 *, f32, f32);

/* localdecomp:start func_00185D38 */
f32 func_00185D38(f32 *real, f32 *imag, f32 *history)
{
    f32 energy[92];
    f32 strengths[4];
    f32 periods[4];
    f32 scores[4];
    s32 indices[48];
    s32 i;
    f32 peak;
    s32 n;
    s32 chosen;
    s32 count;
    s32 candidates;
    f32 period;

    func_00184B70(real, imag, 92, energy);
    func_00184BE8(energy, 92, &i, &peak);
    count = func_00186020(energy, 86);
    func_00186180(energy, count, peak, indices, &n);
    if (peak > 0.0f) {
        peak = 1.0f / peak;
    }
    for (i = count - 1; i >= 0; i--) {
        energy[i] *= peak;
        energy[i] = func_00185BF8(energy[i]);
    }

    candidates = func_00188718(energy, count, indices, n, history[0], history[1],
                               periods, strengths, &chosen);
    count = func_00189DE8(periods[candidates - 1], count);
    for (i = candidates - 1; i >= 0; i--) {
        scores[i] = func_00189BD0(real, imag, count, periods[i]);
    }

    chosen = func_001860D0(scores, candidates, chosen);
    period = periods[chosen];
    func_00186170(history, period, strengths[chosen]);
    return period;
}
/* localdecomp:end func_00185D38 */
