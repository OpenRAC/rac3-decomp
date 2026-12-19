#include "structs/mp_voice_encoder.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0018DBF0(VoiceSynth *, s32 *, f32 *, f32 *);
/* --- end of declarations from other files --- */

/* Ps2EeAs needs the compiler-reported small-data sizes before first use. */
__asm__(".extern D_00240B30, 32");

extern const f32 D_00240B30[8];
extern const f32 D_001C1C30[];
extern f32 func_00184C80(f32);
extern void func_0018C698(s32 *, f32 *, s32, f32 *, f32);

/* localdecomp:start func_0018DBF0 */
void func_0018DBF0(VoiceSynth *state, s32 *codes, f32 *work, f32 *frame)
{
    f32 *current = frame + 2;
    f32 previous = state->lastPeriod;
    f32 strength = state->lastStrength;
    s32 select = codes[1] & 8;
    s32 index = codes[1] - select;
    f32 frequency;
    f32 period;
    f32 weight;
    f32 value;

    if (index >= 8) {
        index = 0;
    }
    current[1] = D_00240B30[index];
    if (!select) {
        frame[1] = strength;
    } else {
        frame[1] = current[1];
    }
    current[0] = func_00184C80(5.075174f - codes[2] * 0.01174797f);
    frequency = 8000.0f / current[0];
    frequency = frequency * state->pitchScale * state->rate + state->pitchBias;
    current[0] = 8000.0f / frequency;
    if (current[0] < 8.0f) {
        current[0] = 8.0f;
    }
    if (current[0] > 160.0f) {
        current[0] = 160.0f;
    }
    value = current[0];
    weight = current[1];
    if (value <= previous * 1.25f && value >= previous * 0.8f) {
        period = (previous + value) * 0.5f;
    } else {
        if (weight < strength) {
            period = previous;
            weight = strength;
        } else {
            period = value;
        }
        if (period < 30.0f && weight * period * 0.5f < 1.0f) {
            period = previous < value ? value : previous;
        }
    }
    frame[0] = period;
    index = codes[0];
    if (index >= 64) {
        index = 0;
    }
    frame[4] = D_001C1C30[index];
    func_0018C698(codes + 3, frame + 5, 12, work, current[1]);
    current[1] *= state->voicing;
}
/* localdecomp:end func_0018DBF0 */
