#include "structs/mp_voice_encoder.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0018AC98(VoiceGate **, f32, s16);
extern s32 func_0018A6B8(VoiceHistogram **);
extern s32 func_0018A738(VoiceHistogram **);
extern void func_0018A7A0(VoiceGate *, f32);
extern void func_0018A838(s16, VoiceGate *, f32, f32);
extern void func_0018A8D8(VoiceGate *, f32);
extern s32 func_0018AB80(s16, u16, VoiceGate *, f32);
extern s32 func_0018AC40(VoiceGate *, s16, f32);
extern void func_0018A640(VoiceHistogram *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0018A640 */
void func_0018A640(VoiceHistogram *hist)
{
    s16 i;

    if (hist->age <= 84) {
        for (i = 0; i < 33; i++) {
            hist->bins[i] *= 0.992f;
        }
    } else {
        hist->age = 84;
    }
    hist->age++;
}
/* localdecomp:end func_0018A640 */

extern void *(*D_00240780)(s32, s32);

/* localdecomp:start func_0018A6B8 */
s32 func_0018A6B8(VoiceHistogram **out)
{
    VoiceHistogram *hist;

    if (!out) {
        return 1;
    }
    *out = 0;
    hist = D_00240780(1, sizeof(*hist));
    if (!hist) {
        return 1;
    }
    *out = hist;
    hist->bins = D_00240780(33, sizeof(f32));
    if (!hist->bins) {
        return 1;
    }
    hist->mean = 0.0f;
    hist->age = 0;
    return 0;
}
/* localdecomp:end func_0018A6B8 */

extern void (*D_00240784)(void *);

/* localdecomp:start func_0018A738 */
s32 func_0018A738(VoiceHistogram **out)
{
    VoiceHistogram *hist = *out;

    if (hist) {
        if (hist->bins) {
            D_00240784(hist->bins);
            hist->bins = 0;
        }
        if (*out) {
            D_00240784(*out);
            *out = 0;
        }
        return 0;
    }
    return 1;
}
/* localdecomp:end func_0018A738 */

/* localdecomp:start func_0018A7A0 */
void func_0018A7A0(VoiceGate *gate, f32 energy)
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
/* localdecomp:end func_0018A7A0 */

/* localdecomp:start func_0018A838 */
void func_0018A838(s16 sensitivity, VoiceGate *gate, f32 level, f32 mean)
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
/* localdecomp:end func_0018A838 */

/* localdecomp:start func_0018A8D8 */
void func_0018A8D8(VoiceGate *gate, f32 energy)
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
/* localdecomp:end func_0018A8D8 */

/* localdecomp:start func_0018AB80 */
s32 func_0018AB80(s16 sensitivity, u16 hold, VoiceGate *gate, f32 level)
{
    s32 smaller = sensitivity < 255;
    s32 threshold = smaller ? sensitivity : 255;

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
            if (gate->release > 32700) {
                gate->release = 32700;
            }
        }
    }
    return gate->active;
}
/* localdecomp:end func_0018AB80 */

/* localdecomp:start func_0018AC40 */
s32 func_0018AC40(VoiceGate *gate, s16 enabled, f32 confidence)
{
    s32 update = 0;

    if (gate->speech == 1 && enabled == 1 && gate->active == 1 && confidence >= 0.45f) {
        update = 1;
    }
    return update;
}
/* localdecomp:end func_0018AC40 */

/* localdecomp:start func_0018AC98 */
s32 func_0018AC98(VoiceGate **out, f32 rate, s16 samples)
{
    VoiceGate *gate;

    if (!out) {
        return 1;
    }
    *out = 0;
    gate = D_00240780(1, sizeof(*gate));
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
/* localdecomp:end func_0018AC98 */
