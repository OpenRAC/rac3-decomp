#include "structs/mp_voice_encoder.h"
#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern f32 voice_measure_period(SampleRing *, PeriodState *, f32 *);
extern void voice_transform_pitch_window(PhaseState *, SampleRing *, f32, f32 *, f32 *, s32 *, s32 *);
extern void voice_analyze_harmonics(SampleRing *, f32 *, f32 *, f32 *, VoiceEncoder *, s32, s32, s32 *, f32 *);
extern void voice_apply_pitch_controls(VoicePostFilter *, f32 *, f32 *);
/* --- end of declarations from other files --- */

extern void voice_free_sample_ring(SampleRing **);
extern void voice_free_filter(void **);
extern s32 voice_free_period_state(PeriodState **);
extern s32 voice_free_pitch_history(PitchHistory **);
extern s32 voice_free_phase_state(PhaseState **);
extern void (*voice_release)(void *);

/* localdecomp:start voice_free_analysis */
/* voice_free_analysis: Release the encoder and analysis buffers referenced by out. Return 0. */
s32 voice_free_analysis(VoiceEncoder **out)
{
    VoiceEncoder *encoder = *out;

    if (encoder) {
        voice_free_sample_ring(&encoder->ring);
        voice_free_filter((void **)&encoder->filter);
        voice_free_period_state(&encoder->periodState);
        voice_free_pitch_history(&encoder->history);
        voice_free_phase_state(&encoder->phaseState);
        if (encoder->post) {
            voice_release(encoder->post);
            encoder->post = 0;
        }
        voice_release(encoder);
    }
    return 0;
}
/* localdecomp:end voice_free_analysis */

extern const f32 voice_pitch_window[];
extern s32 voice_vu_mode;
extern void voice_read_window(void *, s32, s32, f32 *);
extern void voice_window_symmetric(const f32 *, const f32 *, f32 *, s32);
extern f32 func_00185480(const f32 *, const f32 *, s32);
extern void voice_vu_window_fft(f32 *, s32, s32, f32 *, f32 *);
extern void voice_prepare_spectrum(f32 *, s32, s32, f32 *, f32 *);
extern f32 voice_estimate_period(f32 *, f32 *, f32 *);

/* localdecomp:start voice_measure_period */
/* voice_measure_period: Window 291 samples from ring and write mean energy. Use state to track
 * pitch in the 512-point spectrum and return the period. */
f32 voice_measure_period(SampleRing *ring, PeriodState *state, f32 *energy)
{
    f32 samples[291];
    f32 real[257];
    f32 imag[257];

    voice_read_window(ring, 145, 291, samples);
    voice_window_symmetric(samples, voice_pitch_window, samples, 291);
    *energy = func_00185480(samples, samples, 291) * 0.00343642617f;
    if (voice_vu_mode > 0) {
        voice_vu_window_fft(samples, 291, 9, real, imag);
    } else {
        voice_prepare_spectrum(samples, 291, 9, real, imag);
    }
    return voice_estimate_period(real, imag, (f32 *)state);
}
/* localdecomp:end voice_measure_period */

extern s32 voice_window_length(f32);
extern s32 voice_find_window_shift(PhaseState *, void *, s32, s32, f32 *);

extern void voice_scale_vector(const f32 *, s32, f32, f32 *);
extern void voice_hamming_window(f32 *, s32);

/* localdecomp:start voice_transform_pitch_window */
/* voice_transform_pitch_window: Use state and period to select length and shift in ring. Write
 * the windowed spectrum to real and imag. */
void voice_transform_pitch_window(PhaseState *state, SampleRing *ring, f32 period, f32 *real, f32 *imag,
                   s32 *length, s32 *shift)
{
    f32 samples[264];
    s32 windowLength = voice_window_length(period);

    *shift = voice_find_window_shift(state, ring, 145, windowLength, samples);
    voice_read_window(ring, *shift + 145, windowLength, samples);
    voice_scale_vector(samples, windowLength, 2.0f, samples);
    voice_hamming_window(samples, windowLength);
    if (voice_vu_mode > 0) {
        voice_vu_window_fft(samples, windowLength, 9, real, imag);
    } else {
        voice_prepare_spectrum(samples, windowLength, 9, real, imag);
    }
    *length = windowLength;
}
/* localdecomp:end voice_transform_pitch_window */

extern f32 func_00184C40(f32);

/* localdecomp:start voice_interpolate_log_spectrum */
/* voice_interpolate_log_spectrum: Sample up to 80 points in spectrum at intervals of step.
 * Interpolate logarithmic levels over size bins. */
void voice_interpolate_log_spectrum(f32 *spectrum, s32 size, f32 step)
{
    f32 scratch[328];
    f32 *levels = scratch;
    f32 *points;
    s32 *bins;
    f32 position = 0.0f;
    s32 count = (s32)((size - 1) / step);
    s32 pointIndex;
    s32 outputBin;

    count++;
    if (count > 80) {
        count = 80;
    }
    points = levels + count + 4;
    bins = (s32 *)(levels + (count + 4) * 2);
    for (pointIndex = 0; pointIndex < count; pointIndex++) {
        s32 bin = (s32)(position + 0.5f);
        levels[pointIndex] = func_00184C40(spectrum[bin]);
        bins[pointIndex] = bin;
        points[pointIndex] = position;
        position += step;
    }
    levels[count] = func_00184C40(spectrum[size - 1]);
    bins[count] = size;
    points[count] = size - 1;
    for (pointIndex = 1; pointIndex < count + 1; pointIndex++) {
        for (outputBin = bins[pointIndex - 1]; outputBin < bins[pointIndex]; outputBin++) {
            spectrum[outputBin] = levels[pointIndex - 1] + (levels[pointIndex] - levels[pointIndex - 1]) *
                          (outputBin - points[pointIndex - 1]) / (points[pointIndex] - points[pointIndex - 1]);
        }
    }
}
/* localdecomp:end voice_interpolate_log_spectrum */

extern void voice_measure_peaks(f32 *, f32 *, f32 *, f32 *, f32 *, s32 *, s32);
extern void voice_build_envelope(f32 *, f32 *, f32 *, s32, f32, f32 *, s32);
extern void voice_measure_voicing(f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, s32, s32);
extern void voice_interpolate_log_spectrum(f32 *, s32, f32);
extern void *func_00184FF8(void *, const void *, s32);
extern void voice_analyze_predictor(f32 *, s32, f32 *, f32 *, f32 *);
extern void voice_reflection_angles(s32, const f32 *, f32 *);

extern f32 voice_refine_lag(f32 *, s32, f32, f32, f32 *);
extern f32 voice_smooth_strength(f32, f32, f32, f32, f32);

/* localdecomp:start voice_analyze_harmonics */
/* voice_analyze_harmonics: Use the real and imag spectrum and a ring window at shift of the given
 * length to refine frame pitch, voicing and predictor coefficients for encoder. Write the
 * correlation to level. doubled is unused. */
void voice_analyze_harmonics(SampleRing *ring, f32 *real, f32 *imag, f32 *frame, VoiceEncoder *encoder,
                   s32 length, s32 shift, s32 *doubled, f32 *level)
{
    f32 peaks[100];
    f32 positions[100];
    f32 energy[256];
    f32 samples[291];
    f32 adjusted[256];
    s32 count;
    s32 fast = voice_vu_mode > 0;
    s32 limit = fast ? 28 : 100;
    VoicePostFilter *post = encoder->post;
    f32 *current = frame + 2;
    f32 step;
    f32 *reflection = positions;
    f32 *coeff = peaks;
    f32 *spectrum = energy;

    voice_measure_peaks(real, imag, energy, peaks, positions, &count, limit);
    step = 512.0f / current[0];
    voice_build_envelope(energy, peaks, positions, count, step, spectrum, limit);
    voice_measure_voicing(&encoder->confidence, spectrum, current, &current[1], peaks, positions, count, limit);
    voice_interpolate_log_spectrum(spectrum, 256, step);
    /* Preserve the average level when remapping bins. */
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
    voice_analyze_predictor(spectrum, 12, &frame[4], coeff, reflection);
    if (encoder->postProcess) {
        post->gain = 1.0f;
    }
    voice_reflection_angles(12, reflection, frame + 5);
    voice_read_window(ring, shift + 145, length, samples);
    voice_scale_vector(samples, length, 2.0f, samples);
    voice_hamming_window(samples, length);
    voice_refine_lag(samples, length, current[0], 0.0f, level);
    current[1] = voice_smooth_strength(*level, current[1], encoder->strength, current[0], encoder->period);
}
/* localdecomp:end voice_analyze_harmonics */

/* localdecomp:start voice_apply_pitch_controls */
/* voice_apply_pitch_controls: Apply post scaling to strength and adjust period in frequency
 * space, clamped to 50 through 1000 Hz. */
void voice_apply_pitch_controls(VoicePostFilter *post, f32 *strength, f32 *period)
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
/* localdecomp:end voice_apply_pitch_controls */

LINKER_REMNANT("asm/mp_core/remnants", func_0018B8D8);
