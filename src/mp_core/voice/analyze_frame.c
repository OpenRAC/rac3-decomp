#include "structs/mp_voice_encoder.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 voice_prepare_vu(void);
extern void voice_append_samples(SampleRing *, s32, s32, const f32 *);
extern f32 voice_measure_period(SampleRing *, PeriodState *, f32 *);
extern void voice_transform_pitch_window(PhaseState *, SampleRing *, f32, f32 *, f32 *, s32 *, s32 *);
extern void voice_analyze_harmonics(SampleRing *, f32 *, f32 *, f32 *, VoiceEncoder *, s32, s32, s32 *, f32 *);
extern void voice_interpolate_frame(VoiceEncoder *, f32 *, s32, s16, f32, s32);
extern s32 voice_update_activity(VoiceActivity *, f32, f32);
extern void voice_apply_pitch_controls(VoicePostFilter *, f32 *, f32 *);

/* localdecomp:start voice_analyze_frame */
/* voice_analyze_frame: Analyze 160 input samples into frame using encoder history and update
 * speech activity. Return 1 if disabled or 0 after analysis. */
s32 voice_analyze_frame(const s16 *input, VoiceEncoder *encoder, f32 *frame)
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
    s32 remaining;
    f32 *dst;
    s32 shift;
    s32 length;

    analysis.doubled = 0;
    analysis.shift = 0;
    voice_prepare_vu();
    if (!(encoder->mode & encoder->enabled)) {
        return 1;
    }
    dst = samples;
    remaining = 159;
    do {
        *dst++ = *input++;
    } while (remaining-- > 0);

    voice_append_samples(ring, 0, 160, samples);
    current[0] = voice_measure_period(ring, encoder->periodState, &encoder->energy);
    voice_transform_pitch_window(encoder->phaseState, ring, current[0], real, imag,
                  &analysis.length, &analysis.shift);
    length = analysis.length;
    shift = analysis.shift;
    voice_analyze_harmonics(ring, real, imag, frame, encoder, length, shift,
                  &analysis.doubled, &analysis.level);
    voice_interpolate_frame(encoder, frame, 225, encoder->mode, analysis.level, analysis.doubled);

    encoder->period = current[0];
    encoder->strength = current[1];
    encoder->lastMode = encoder->mode;
    if (encoder->activity) {
        voice_update_activity(encoder->activity, encoder->energy, current[1]);
    }
    if (encoder->postProcess) {
        strength = current[1];
        period = current[0];
        voice_apply_pitch_controls(post, &strength, &period);
        current[0] = period;
        current[1] = strength;
    }
    return 0;
}
/* localdecomp:end voice_analyze_frame */

extern void *(*voice_allocate)(s32, s32);
extern s32 voice_create_sample_ring(s32, SampleRing **);
extern s32 voice_create_filter(FilterMemory **, f32);
extern s32 voice_create_period_state(PeriodState **);
extern s32 voice_create_pitch_history(PitchHistory **);
extern s32 voice_create_phase_state(PhaseState **);

/* localdecomp:start voice_create_analysis */
/* voice_create_analysis: Allocate encoder state in out for context, including the 371-sample ring
 * and pitch trackers. Return 0 or 1 on failure. */
s32 voice_create_analysis(VoiceEncoder **out, void *context)
{
    VoiceEncoder *encoder;
    VoicePostFilter *post;

    if (!out) {
        return 1;
    }
    *out = 0;
    encoder = voice_allocate(1, sizeof(*encoder));
    if (!encoder) {
        return 1;
    }
    *out = encoder;
    encoder->context = context;
    encoder->postProcess = 1;

    post = voice_allocate(1, sizeof(*post));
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

    if (voice_create_sample_ring(371, &encoder->ring)) {
        return 1;
    }
    if (voice_create_filter(&encoder->filter, 0.99f)) {
        return 1;
    }
    encoder->confidence = 0.0f;
    if (voice_create_period_state(&encoder->periodState)) {
        return 1;
    }
    if (voice_create_pitch_history(&encoder->history)) {
        return 1;
    }
    if (voice_create_phase_state(&encoder->phaseState)) {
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
/* localdecomp:end voice_create_analysis */
