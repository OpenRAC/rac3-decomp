#include "structs/mp_voice_encoder.h"
#include "common.h"
#include "structs/mp_core_records.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void voice_decode_parameters(VoiceSynth *, struct VoiceDecodeParametersCodes *, f32 *, struct VoiceDecodeParametersFrame *);

extern void (*voice_release)(void *);
extern void voice_free_synth_phase(void **);

/* localdecomp:start voice_release_synths */
/*
 * Release synthesis resources for the three slots and return 0. The third slot controls the first
 * release of the first synth.
 */
s32 voice_release_synths(VoiceSynth **first, VoiceSynth **second, VoiceSynth **third)
{
    VoiceSynth *synthA = *first;
    VoiceSynth *synthB = *second;
    VoiceSynth *synthC = *third;

    /* PAL tests the third slot here, then releases the first. */
    if (synthC) {
        voice_free_synth_phase((void **)&synthA->phase);
        if (synthA) {
            voice_release(synthA);
            synthA = 0;
        }
    }
    if (synthB) {
        voice_free_synth_phase((void **)&synthB->phase);
        voice_release(synthB);
    }
    if (synthA) {
        voice_free_synth_phase((void **)&synthA->phase);
        if (synthA->allocation) {
            voice_release(synthA->allocation);
            synthA->allocation = 0;
        }
        voice_release(synthA);
    }
    return 0;
}
/* localdecomp:end voice_release_synths */

LINKER_REMNANT("asm/mp_core/remnants", func_0018DBE8);

/* Ps2EeAs needs the compiler-reported small-data sizes before first use. */
__asm__(".extern voice_decode_strengths, 32");

extern const f32 voice_decode_strengths[8];
extern const f32 voice_decode_gains[];
extern f32 func_00184C80(f32);
extern void voice_decode_spectrum(s32 *, f32 *, s32, f32 *, f32);

/* localdecomp:start voice_decode_parameters */
/*
 * Decode pitch, strength, gain and spectrum from codes into frame using work. Use state to smooth
 * the change from the previous pitch.
 */
void voice_decode_parameters(VoiceSynth *state, struct VoiceDecodeParametersCodes *codes, f32 *work, struct VoiceDecodeParametersFrame *frame)
{
    f32 *current = frame->unk_08;
    f32 previous = state->lastPeriod;
    f32 strength = state->lastStrength;
    s32 useCurrentStrength = codes->unk_04 & 8;
    s32 tableIndex = codes->unk_04 - useCurrentStrength;
    f32 frequency;
    f32 period;
    f32 currentStrength;
    f32 currentPeriod;

    if (tableIndex >= 8) {
        tableIndex = 0;
    }
    current[1] = voice_decode_strengths[tableIndex];
    if (!useCurrentStrength) {
        frame->strength = strength;
    } else {
        frame->strength = current[1];
    }
    current[0] = func_00184C80(5.075174f - codes->unk_08 * 0.01174797f);
    frequency = 8000.0f / current[0];
    frequency = frequency * state->pitchScale * state->rate + state->pitchBias;
    current[0] = 8000.0f / frequency;
    if (current[0] < 8.0f) {
        current[0] = 8.0f;
    }
    if (current[0] > 160.0f) {
        current[0] = 160.0f;
    }
    currentPeriod = current[0];
    currentStrength = current[1];
    /* Average similar periods. For a larger jump prefer the stronger frame. */
    if (currentPeriod <= previous * 1.25f && currentPeriod >= previous * 0.8f) {
        period = (previous + currentPeriod) * 0.5f;
    } else {
        if (currentStrength < strength) {
            period = previous;
            currentStrength = strength;
        } else {
            period = currentPeriod;
        }
        if (period < 30.0f && currentStrength * period * 0.5f < 1.0f) {
            period = previous < currentPeriod ? currentPeriod : previous;
        }
    }
    frame->period = period;
    tableIndex = codes->table_index;
    if (tableIndex >= 64) {
        tableIndex = 0;
    }
    frame->unk_10 = voice_decode_gains[tableIndex];
    voice_decode_spectrum((s32 *)codes + 3, (f32 *)frame + 5, 12, work, current[1]);
    current[1] *= state->voicing;
}
/* localdecomp:end voice_decode_parameters */
