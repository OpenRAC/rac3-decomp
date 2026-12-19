#include "structs/mp_voice_encoder.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern f32 func_0018B158(SampleRing *, PeriodState *, f32 *);
extern void func_0018B240(PhaseState *, SampleRing *, f32, f32 *, f32 *, s32 *, s32 *);
extern void func_0018B578(SampleRing *, f32 *, f32 *, f32 *, VoiceEncoder *, s32, s32, s32 *, f32 *);
extern void func_0018B848(VoicePostFilter *, f32 *, f32 *);
/* --- end of declarations from other files --- */

extern void func_00187298(SampleRing **);
extern void func_001886E0(void **);
extern s32 func_00185FE0(PeriodState **);
extern s32 func_00185840(PitchHistory **);
extern s32 func_00185BB8(PhaseState **);
extern void (*D_00240784)(void *);

/* localdecomp:start func_0018B0D8 */
s32 func_0018B0D8(VoiceEncoder **out)
{
    VoiceEncoder *encoder = *out;

    if (encoder) {
        func_00187298(&encoder->ring);
        func_001886E0((void **)&encoder->filter);
        func_00185FE0(&encoder->periodState);
        func_00185840(&encoder->history);
        func_00185BB8(&encoder->phaseState);
        if (encoder->post) {
            D_00240784(encoder->post);
            encoder->post = 0;
        }
        D_00240784(encoder);
    }
    return 0;
}
/* localdecomp:end func_0018B0D8 */

extern const f32 D_001C0498[];
extern s32 D_0024078C;
extern void func_001873E0(void *, s32, s32, f32 *);
extern void func_00186F58(const f32 *, const f32 *, f32 *, s32);
extern f32 func_00185480(const f32 *, const f32 *, s32);
extern void func_00184780(f32 *, s32, s32, f32 *, f32 *);
extern void func_00183D20(f32 *, s32, s32, f32 *, f32 *);
extern f32 func_00185D38(f32 *, f32 *, f32 *);

/* localdecomp:start func_0018B158 */
f32 func_0018B158(SampleRing *ring, PeriodState *state, f32 *energy)
{
    f32 samples[291];
    f32 real[257];
    f32 imag[257];

    func_001873E0(ring, 145, 291, samples);
    func_00186F58(samples, D_001C0498, samples, 291);
    *energy = func_00185480(samples, samples, 291) * 0.00343642617f;
    if (D_0024078C > 0) {
        func_00184780(samples, 291, 9, real, imag);
    } else {
        func_00183D20(samples, 291, 9, real, imag);
    }
    return func_00185D38(real, imag, (f32 *)state);
}
/* localdecomp:end func_0018B158 */

extern s32 func_00189EB8(f32);
extern s32 func_00185898(PhaseState *, void *, s32, s32, f32 *);

extern void func_00184BB0(const f32 *, s32, f32, f32 *);
extern void func_00186FE0(f32 *, s32);

/* localdecomp:start func_0018B240 */
void func_0018B240(PhaseState *state, SampleRing *ring, f32 period, f32 *real, f32 *imag,
                   s32 *length, s32 *shift)
{
    f32 samples[264];
    s32 n = func_00189EB8(period);

    *shift = func_00185898(state, ring, 145, n, samples);
    func_001873E0(ring, *shift + 145, n, samples);
    func_00184BB0(samples, n, 2.0f, samples);
    func_00186FE0(samples, n);
    if (D_0024078C > 0) {
        func_00184780(samples, n, 9, real, imag);
    } else {
        func_00183D20(samples, n, 9, real, imag);
    }
    *length = n;
}
/* localdecomp:end func_0018B240 */

extern f32 func_00184C40(f32);

/* localdecomp:start func_0018B348 */
void func_0018B348(f32 *spectrum, s32 size, f32 step)
{
    f32 scratch[328];
    f32 *levels = scratch;
    f32 *points;
    s32 *bins;
    f32 position = 0.0f;
    s32 count = (s32)((size - 1) / step);
    s32 i;
    s32 j;

    count++;
    if (count > 80) {
        count = 80;
    }
    points = levels + count + 4;
    bins = (s32 *)(levels + (count + 4) * 2);
    for (i = 0; i < count; i++) {
        s32 bin = (s32)(position + 0.5f);
        levels[i] = func_00184C40(spectrum[bin]);
        bins[i] = bin;
        points[i] = position;
        position += step;
    }
    levels[count] = func_00184C40(spectrum[size - 1]);
    bins[count] = size;
    points[count] = size - 1;
    for (i = 1; i < count + 1; i++) {
        for (j = bins[i - 1]; j < bins[i]; j++) {
            spectrum[j] = levels[i - 1] + (levels[i] - levels[i - 1]) *
                          (j - points[i - 1]) / (points[i] - points[i - 1]);
        }
    }
}
/* localdecomp:end func_0018B348 */

extern void func_00187A70(f32 *, f32 *, f32 *, f32 *, f32 *, s32 *, s32);
extern void func_001876C0(f32 *, f32 *, f32 *, s32, f32, f32 *, s32);
extern void func_001895F0(f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, s32, s32);
extern void func_0018B348(f32 *, s32, f32);
extern void *func_00184FF8(void *, const void *, s32);
extern void func_00187E00(f32 *, s32, f32 *, f32 *, f32 *);
extern void func_00188008(s32, const f32 *, f32 *);

extern f32 func_001883C8(f32 *, s32, f32, f32, f32 *);
extern f32 func_00189A78(f32, f32, f32, f32, f32);

/* localdecomp:start func_0018B578 */
void func_0018B578(SampleRing *ring, f32 *real, f32 *imag, f32 *frame, VoiceEncoder *encoder,
                   s32 length, s32 shift, s32 *doubled, f32 *level)
{
    f32 peaks[100];
    f32 positions[100];
    f32 energy[256];
    f32 samples[291];
    f32 adjusted[256];
    s32 count;
    s32 fast = D_0024078C > 0;
    s32 limit = fast ? 28 : 100;
    VoicePostFilter *post = encoder->post;
    f32 *current = frame + 2;
    f32 step;
    f32 *reflection = positions;
    f32 *coeff = peaks;
    f32 *spectrum = energy;

    func_00187A70(real, imag, energy, peaks, positions, &count, limit);
    step = 512.0f / current[0];
    func_001876C0(energy, peaks, positions, count, step, spectrum, limit);
    func_001895F0(&encoder->confidence, spectrum, current, &current[1], peaks, positions, count, limit);
    func_0018B348(spectrum, 256, step);
    if (encoder->postProcess) {
        f32 sum = 0.0f;
        f32 shifted = 0.0f;
        f32 correction;
        s32 i;

        for (i = 0; i < 256; i++) {
            s32 bin = (s32)(i * post->factor) + post->first;
            if (i < post->second) {
                adjusted[i] = spectrum[i];
            } else if ((u32)bin < 256) {
                adjusted[i] = spectrum[bin];
            } else if (bin >= 256) {
                adjusted[i] = spectrum[255];
            } else {
                adjusted[i] = spectrum[i];
            }
            sum += spectrum[i];
            shifted += adjusted[i];
        }
        correction = (sum - shifted) * 0.00390625f;
        for (i = 0; i < 256; i++) {
            adjusted[i] += correction;
        }
        func_00184FF8(spectrum, adjusted, 256);
    }
    func_00187E00(spectrum, 12, &frame[4], coeff, reflection);
    if (encoder->postProcess) {
        post->gain = 1.0f;
    }
    func_00188008(12, reflection, frame + 5);
    func_001873E0(ring, shift + 145, length, samples);
    func_00184BB0(samples, length, 2.0f, samples);
    func_00186FE0(samples, length);
    func_001883C8(samples, length, current[0], 0.0f, level);
    current[1] = func_00189A78(*level, current[1], encoder->strength, current[0], encoder->period);
}
/* localdecomp:end func_0018B578 */

/* localdecomp:start func_0018B848 */
void func_0018B848(VoicePostFilter *post, f32 *strength, f32 *period)
{
    f32 low = 50.0f;
    f32 high = 1000.0f;

    *strength *= post->period;
    *period = 8000.0f / *period;
    *period = *period * post->scale * post->strength + post->bias;
    if (*period < low) {
        *period = low;
    }
    if (*period > high) {
        *period = high;
    }
    *period = 8000.0f / *period;
}
/* localdecomp:end func_0018B848 */
