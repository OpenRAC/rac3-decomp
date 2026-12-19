#include "structs/mp_voice_encoder.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 func_001844F0(void);
extern void func_001872F8(SampleRing *, s32, s32, const f32 *);
extern f32 func_0018B158(SampleRing *, PeriodState *, f32 *);
extern void func_0018B240(PhaseState *, SampleRing *, f32, f32 *, f32 *, s32 *, s32 *);
extern void func_0018B578(SampleRing *, f32 *, f32 *, f32 *, VoiceEncoder *, s32, s32, s32 *, f32 *);
extern void func_00188068(VoiceEncoder *, f32 *, s32, s16, f32, s32);
extern s32 func_0018A220(VoiceActivity *, f32, f32);
extern void func_0018B848(VoicePostFilter *, f32 *, f32 *);

/* localdecomp:start func_0018ADB0 */
s32 func_0018ADB0(const s16 *input, VoiceEncoder *encoder, f32 *frame)
{
    f32 samples[160];
    f32 real[514];
    f32 imag[257];
    struct {
        s32 length;
        s32 shift;
        s32 doubled;
        f32 level;
    } analysis;
    f32 strength;
    f32 period;
    SampleRing *ring = encoder->ring;
    VoicePostFilter *post = encoder->post;
    f32 *current = frame + 2;
    s32 i;
    f32 *dst;
    s32 shift;
    s32 length;

    analysis.doubled = 0;
    analysis.shift = 0;
    func_001844F0();
    if (!(encoder->mode & encoder->enabled)) {
        return 1;
    }
    dst = samples;
    i = 159;
    do {
        *dst++ = *input++;
    } while (i-- > 0);

    func_001872F8(ring, 0, 160, samples);
    current[0] = func_0018B158(ring, encoder->periodState, &encoder->energy);
    func_0018B240(encoder->phaseState, ring, current[0], real, imag,
                  &analysis.length, &analysis.shift);
    length = analysis.length;
    shift = analysis.shift;
    func_0018B578(ring, real, imag, frame, encoder, length, shift,
                  &analysis.doubled, &analysis.level);
    func_00188068(encoder, frame, 225, encoder->mode, analysis.level, analysis.doubled);

    encoder->period = current[0];
    encoder->strength = current[1];
    encoder->lastMode = encoder->mode;
    if (encoder->activity) {
        func_0018A220(encoder->activity, encoder->energy, current[1]);
    }
    if (encoder->postProcess) {
        strength = current[1];
        period = current[0];
        func_0018B848(post, &strength, &period);
        current[0] = period;
        current[1] = strength;
    }
    return 0;
}
/* localdecomp:end func_0018ADB0 */

extern void *(*D_00240780)(s32, s32);
extern s32 func_00187218(s32, SampleRing **);
extern s32 func_00188678(FilterMemory **, f32);
extern s32 func_00185F80(PeriodState **);
extern s32 func_001857A8(PitchHistory **);
extern s32 func_00185B30(PhaseState **);

/* localdecomp:start func_0018AF98 */
s32 func_0018AF98(VoiceEncoder **out, void *context)
{
    VoiceEncoder *encoder;
    VoicePostFilter *post;

    if (!out) {
        return 1;
    }
    *out = 0;
    encoder = D_00240780(1, sizeof(*encoder));
    if (!encoder) {
        return 1;
    }
    *out = encoder;
    encoder->context = context;
    encoder->postProcess = 1;

    post = D_00240780(1, sizeof(*post));
    encoder->post = post;
    if (!post) {
        return 1;
    }
    post->bias = 0.0f;
    post->scale = 1.0f;
    post->first = 0;
    post->factor = 1.0f;
    post->second = 0;
    post->strength = 1.0f;
    post->period = 1.0f;

    if (func_00187218(371, &encoder->ring)) {
        return 1;
    }
    if (func_00188678(&encoder->filter, 0.99f)) {
        return 1;
    }
    encoder->confidence = 0.0f;
    if (func_00185F80(&encoder->periodState)) {
        return 1;
    }
    if (func_001857A8(&encoder->history)) {
        return 1;
    }
    if (func_00185B30(&encoder->phaseState)) {
        return 1;
    }

    encoder->enabled = 1;
    encoder->mode = 1;
    encoder->level = 0.0f;
    encoder->strength = 0.0f;
    encoder->period = 100.0f;
    encoder->previousStrength = 0.0f;
    encoder->previousPeriod = 100.0f;
    encoder->activity = 0;
    return 0;
}
/* localdecomp:end func_0018AF98 */
