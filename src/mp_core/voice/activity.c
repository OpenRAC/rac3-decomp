#include "structs/mp_voice_encoder.h"
#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 voice_create_gate(VoiceGate **, f32, s16);
extern s32 voice_create_histogram(VoiceHistogram **);
extern s32 voice_free_gate(void **);
extern s32 voice_free_histogram(VoiceHistogram **);
/* --- end of declarations from other files --- */

extern f32 voice_histogram_mean(f32 *);
extern f32 voice_energy_level(f32);
extern void voice_gate_threshold(VoiceGate *, f32);
extern void voice_gate_attack(s16, VoiceGate *, f32, f32);
extern void voice_track_noise(VoiceGate *, f32);
extern s32 voice_gate_release(s16, u16, VoiceGate *, f32);
extern s32 voice_can_measure_gain(VoiceGate *, s16, f32);
extern void voice_add_level(u8, VoiceHistogram *);
extern s16 voice_gain_correction(VoiceHistogram *, s16);
extern void voice_age_histogram(VoiceHistogram *);

/* localdecomp:start voice_update_activity */
/* voice_update_activity: Update activity from energy and confidence. Run the speech gate and
 * collect levels for gain control when eligible. Return 0. */
s32 voice_update_activity(VoiceActivity *activity, f32 energy, f32 confidence)
{
    f32 mean;
    f32 level;
    u8 bin;
    s16 enabled;

    activity->energy = energy;
    activity->confidence = confidence;
    mean = voice_histogram_mean((f32 *)activity->histogram);
    enabled = activity->target >= 0;
    if (!activity->sensitivity) {
        activity->sensitivity = 1;
    }
    if (!activity->hold) {
        activity->hold = 90;
    }

    level = voice_energy_level(energy);
    bin = (u8)(level + 0.5f);
    voice_gate_threshold(activity->gate, energy);
    voice_gate_attack(activity->sensitivity, activity->gate, level, mean);
    voice_track_noise(activity->gate, energy);
    activity->active = voice_gate_release(activity->sensitivity, activity->hold, activity->gate, level);

    if (voice_can_measure_gain(activity->gate, enabled, confidence)) {
        voice_add_level(bin, activity->histogram);
        if (activity->adjust) {
            activity->gain = voice_gain_correction(activity->histogram, activity->target);
        }
    } else {
        voice_age_histogram(activity->histogram);
    }
    return 0;
}
/* localdecomp:end voice_update_activity */

extern f32 func_00136D28(f32, f32);

/* localdecomp:start voice_gain_correction */
/* voice_gain_correction: Return a bounded gain change from the mean of hist and target,
 * defaulting to 176. Ignore differences within 16. */
s16 voice_gain_correction(VoiceHistogram *hist, s16 target)
{
    s32 positive = target > 0;
    s32 desired = positive ? target : 176;
    f32 delta = desired - hist->mean;
    f32 gain;
    f32 adjustment;

    if (delta <= 16.0f && delta >= -16.0f) {
        adjustment = 0.0f;
    } else if (delta < -16.0f) {
        adjustment = delta + 16.0f;
    } else {
        adjustment = delta - 16.0f;
    }
    if (adjustment == 0.0f) {
        return 0;
    }
    if (adjustment < 0.0f) {
        gain = -func_00136D28(10.0f, -adjustment * 0.01764706f);
        if (gain < -1.0592537f) {
            gain = -1.0592537f;
        }
        return (s16)((gain + 1.0f) * 4000.0f);
    } else {
        gain = func_00136D28(10.0f, adjustment * 0.01764706f);
        if (gain > 1.0592537f) {
            gain = 1.0592537f;
        }
        return (s16)((gain - 1.0f) * 4000.0f);
    }
}
/* localdecomp:end voice_gain_correction */

/* localdecomp:start voice_add_level */
/* voice_add_level: Decay the bins of hist and add level in eight-unit steps. Recompute the mean
 * and reset the age. */
void voice_add_level(u8 level, VoiceHistogram *hist)
{
    s32 bin = level >> 3;
    f32 total;
    s32 i;

    total = hist->bins[bin] = (hist->bins[bin] - 1.0f) * 0.96875f + 1.0f;
    for (i = 0; i < bin; i++) {
        hist->bins[i] *= 0.96875f;
        total += hist->bins[i];
    }
    for (i = bin + 1; i < 33; i++) {
        hist->bins[i] *= 0.96875f;
        total += hist->bins[i];
    }
    hist->mean = 0.0f;
    for (i = 0; i < 33; i++) {
        hist->mean += i * hist->bins[i] / total;
    }
    hist->age = 0;
    hist->mean *= 8.0f;
}
/* localdecomp:end voice_add_level */

/* localdecomp:start voice_histogram_mean */
/* voice_histogram_mean: Return the mean level stored in histogram. */
f32 voice_histogram_mean(f32 *histogram) {
    return histogram[1];
}
/* localdecomp:end voice_histogram_mean */

/* localdecomp:start voice_age_histogram */
/* voice_age_histogram: Decay all 33 bins of hist while the last sample is at most 84 frames old. */
void voice_age_histogram(VoiceHistogram *hist)
{
    s16 bin;

    if (hist->age <= 84) {
        for (bin = 0; bin < 33; bin++) {
            hist->bins[bin] *= 0.992f;
        }
    } else {
        hist->age = 84;
    }
    hist->age++;
}
/* localdecomp:end voice_age_histogram */

extern void *(*voice_allocate)(s32, s32);

/* localdecomp:start voice_create_histogram */
/* voice_create_histogram: Allocate the level histogram and its 33 bins in out. Return 0 or 1 for
 * invalid output or allocation failure. */
s32 voice_create_histogram(VoiceHistogram **out)
{
    VoiceHistogram *hist;

    if (!out) {
        return 1;
    }
    *out = 0;
    hist = voice_allocate(1, sizeof(*hist));
    if (!hist) {
        return 1;
    }
    *out = hist;
    hist->bins = voice_allocate(33, sizeof(f32));
    if (!hist->bins) {
        return 1;
    }
    hist->mean = 0.0f;
    hist->age = 0;
    return 0;
}
/* localdecomp:end voice_create_histogram */

extern void (*voice_release)(void *);

/* localdecomp:start voice_free_histogram */
/* voice_free_histogram: Free bins and owner at out and clear it. Return 0 or 1 if already empty. */
s32 voice_free_histogram(VoiceHistogram **out)
{
    VoiceHistogram *hist = *out;

    if (hist) {
        if (hist->bins) {
            voice_release(hist->bins);
            hist->bins = 0;
        }
        if (*out) {
            voice_release(*out);
            *out = 0;
        }
        return 0;
    }
    return 1;
}
/* localdecomp:end voice_free_histogram */

/* localdecomp:start voice_gate_threshold */
/* voice_gate_threshold: Choose a quadratic threshold from the noise estimate and mark whether
 * energy exceeds it in gate. */
void voice_gate_threshold(VoiceGate *gate, f32 energy)
{
    f32 noise = gate->noise;
    f32 threshold;

    if (noise > 160000.0f) {
        threshold = (noise * -9.043945e-8f + 3.535748f) * noise + 62071.0f;
    } else {
        threshold = (noise * -5.544613e-6f + 4.047152f) * noise + 362.0f;
    }
    gate->threshold = threshold;
    gate->above = threshold < energy;
}
/* localdecomp:end voice_gate_threshold */

/* localdecomp:start voice_gate_attack */
/* voice_gate_attack: Compare level with sensitivity and the running mean. Require two qualifying
 * frames before gate reports speech. */
void voice_gate_attack(s16 sensitivity, VoiceGate *gate, f32 level, f32 mean)
{
    if (gate->above) {
        f32 threshold;

        mean -= 56.666668f;
        threshold = sensitivity - 42.5f;
        if (threshold <= mean) {
            threshold = mean;
        }
        if (threshold <= level) {
            gate->attack++;
            if (gate->attack >= 2) {
                gate->speech = 1;
                gate->attack = 1;
            } else {
                gate->speech = 0;
            }
        } else {
            gate->attack = 0;
            gate->speech = 0;
        }
    } else {
        gate->attack = 0;
        gate->speech = 0;
    }
}
/* localdecomp:end voice_gate_attack */

/* localdecomp:start voice_track_noise */
/* voice_track_noise: Update the noise floor in gate from energy. Follow quiet frames quickly and
 * limit the rise during speech. */
void voice_track_noise(VoiceGate *gate, f32 energy)
{
    f32 old = gate->noise;
    f32 noise = old;
    f32 sample;

    if (old < 160000.0f) {
        f32 scaled = old * 1.00547f;
        f32 raised = old + 1.125f;

        noise = raised <= scaled ? scaled : raised;
    } else if (old < 500000.0f) {
        noise = old * 1.001367f;
    } else {
        noise = old * 1.000684f;
    }

    if (energy < old) {
        if (gate->startup <= 0) {
            f32 startup = old * 0.1f + (energy + 1.0f) * 0.9f;

            noise = startup <= noise ? startup : noise;
        }
        if (energy <= old * 0.001f) {
            if (energy < 1.0f) {
                sample = old * 0.65f + (energy + 1.0f) * 0.35f;
                noise = sample <= noise ? sample : noise;
            } else {
                sample = old * 0.4f + energy * 0.6f;
                noise = sample <= noise ? sample : noise;
            }
        } else if (energy <= old * 0.01f) {
            sample = old * 0.3f + energy * 0.7f;
            noise = sample <= noise ? sample : noise;
        } else {
            sample = old * 0.2f + energy * 0.8f;
            noise = sample <= noise ? sample : noise;
        }
    } else if (!gate->above) {
        sample = old * 0.75f + energy * 0.25f;
        noise = noise <= sample ? sample : noise;
    }

    if (noise > 5059644.0f) {
        noise = 5059644.0f;
    }
    if (gate->startup <= 0) {
        gate->startup++;
    }
    gate->noise = noise;
}
/* localdecomp:end voice_track_noise */

/* localdecomp:start voice_gate_release */
/* voice_gate_release: Open gate when speech reaches sensitivity and keep it open for hold
 * milliseconds after speech ends. Return the active flag. */
s32 voice_gate_release(s16 sensitivity, u16 hold, VoiceGate *gate, f32 level)
{
    s32 belowMaximum = sensitivity < 255;
    s32 threshold = belowMaximum ? sensitivity : 255;

    if (gate->speech == 1) {
        gate->release = 0;
        if (!gate->active && threshold <= level) {
            gate->active = 1;
        }
    } else {
        s16 frames = (s16)(hold * gate->framesPerMs + 0.5f);

        gate->release++;
        if (gate->release > frames) {
            gate->active = 0;
            /* Saturate before the signed release counter wraps. */
            if (gate->release > 32700) {
                gate->release = 32700;
            }
        }
    }
    return gate->active;
}
/* localdecomp:end voice_gate_release */

/* localdecomp:start voice_can_measure_gain */
/* voice_can_measure_gain: Return 1 only for enabled gain measurement during active speech with
 * confidence at least 0.45, otherwise 0. */
s32 voice_can_measure_gain(VoiceGate *gate, s16 enabled, f32 confidence)
{
    s32 update = 0;

    if (gate->speech == 1 && enabled == 1 && gate->active == 1 && confidence >= 0.45f) {
        update = 1;
    }
    return update;
}
/* localdecomp:end voice_can_measure_gain */

/* localdecomp:start voice_create_gate */
/* voice_create_gate: Allocate a speech gate in out. Derive frames per millisecond from rate and
 * samples per frame. Return 0 or 1 on failure. */
s32 voice_create_gate(VoiceGate **out, f32 rate, s16 samples)
{
    VoiceGate *gate;

    if (!out) {
        return 1;
    }
    *out = 0;
    gate = voice_allocate(1, sizeof(*gate));
    if (!gate) {
        return 1;
    }
    *out = gate;
    gate->noise = 5059644.0f;
    gate->threshold = 15636450.0f;
    gate->framesPerMs = rate * 0.001f / samples;
    gate->startup = -2;
    gate->release = 0;
    gate->above = 0;
    gate->speech = 0;
    gate->active = 0;
    gate->attack = 0;
    return 0;
}
/* localdecomp:end voice_create_gate */

extern void (*voice_release)(void *);

/* localdecomp:start voice_free_gate */
/* voice_free_gate: Free the gate at data and clear it. Return 0. */
s32 voice_free_gate(void **data) {
    if (*data) {
        voice_release(*data);
        *data = 0;
    }
    return 0;
}
/* localdecomp:end voice_free_gate */
