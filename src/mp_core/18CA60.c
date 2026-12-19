#include "structs/mp_voice_encoder.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* Ps2EeAs needs the compiler-reported small-data sizes before first use. */
__asm__(".extern D_00240B00, 48");
__asm__(".extern D_00240AE0, 20");
__asm__(".extern D_00240AC8, 24");

/* localdecomp:start func_0018CA60 */
void func_0018CA60(s32 count, s32 split, f32 gain, f32 *work, f32 *levels, f32 *prevLevel, f32 *phases,
                   f32 *prevPhase, f32 spacing, f32 step, f32 blend)
{
    f32 *level = work + 514;
    f32 *phase = work + 579;
    f32 bin = spacing;
    s32 i;

    level[64] = level[63];
    phase[64] = phase[63];
    for (i = 0; i < count; i++) {
        f32 position;
        f32 mapped;
        f32 first;
        f32 second;
        f32 old;
        f32 newer;
        s32 index;

        if (bin > 97.0f) {
            mapped = bin * (bin * -0.00160217285f + 1.40234375f) + 1.7890625f;
        } else {
            mapped = bin * 1.26953125f;
        }
        position = mapped * 0.25f;
        bin += spacing;
        index = (s32)position;
        position -= index;
        first = prevLevel[index] + position * (prevLevel[index + 1] - prevLevel[index]);
        second = level[index] + position * (level[index + 1] - level[index]);
        levels[i] = first + blend * (second - first);
        old = prevPhase[index] + position * (prevPhase[index + 1] - prevPhase[index]);
        newer = phase[index] + position * (phase[index + 1] - phase[index]);
        *phases++ = old + blend * (newer - old);
    }
    for (i = split; i < count; i++) {
        levels[i] += gain;
    }
}
/* localdecomp:end func_0018CA60 */

extern void func_0018CCD8(SynthPhase *, s16 *, f32 *, f32 *, f32 *, f32 *, f32 *,
                          s32 *, f32, f32, f32, f32 *, s32 *);

/* localdecomp:start func_0018CBD8 */
void func_0018CBD8(VoiceSynth *state, f32 *frame, s16 *output, s32 *position, f32 *spacing, s32 *count)
{
    f32 length = state->duration * 160.0f;
    f32 time = state->position;
    f32 *pair;

    if (time <= length) {
        time /= length;
        if (time < 0.75f) {
            pair = frame;
        } else {
            pair = frame + 2;
        }
        func_0018CCD8(state->phase, output, state->work, state->previousLevel, state->previousPhase,
                      state->phases, state->levels, &state->voice, pair[0], pair[1], time, spacing, count);
        *position += 80;
        state->position += 80.0f;
    }
    if (!state->first && length < state->position) {
        state->position -= length;
    }
}
/* localdecomp:end func_0018CBD8 */

extern f32 D_00240B00[3][4];
extern f32 func_0018CF28(f32, f32);
extern void *func_00184F30(void *, s32, s32);
extern void func_0018CA60(s32, s32, f32, f32 *, f32 *, f32 *, f32 *, f32 *, f32, f32, f32);
extern void func_0018CFB8(SynthPhase *, f32 *, s32, f32);
extern void func_0018D120(s32, f32 *, f32 *, f32, f32);
extern void func_0018D218(s32, s32, s32, f32 *, f32 *, s32);
extern void func_00185180(f32 *, f32 *, f32 *, f32);
extern void func_0018D318(s32, f32 *);

/* localdecomp:start func_0018CCD8 */
void func_0018CCD8(SynthPhase *state, s16 *output, f32 *work, f32 *prevLevel, f32 *prevPhase,
                   f32 *phases, f32 *levels, s32 *voice, f32 period, f32 strength, f32 time,
                   f32 *frequency, s32 *size)
{
    f32 angle;
    f32 spacing = 512.0f / period;
    s32 n = (s32)(period * 0.5f);
    s32 factor;
    s32 count;
    s32 split;
    s32 start;
    f32 step;
    f32 gain;

    strength *= 256.0f;
    if ((s32)(spacing * n + 0.5f) >= 256) {
        n--;
    }
    if (n > 100) {
        n = 100;
    }
    if (strength < 256.0f) {
        factor = 100 / n;
    } else {
        factor = 1;
    }
    step = spacing / factor;
    count = n * factor;
    split = (s32)(strength * 0.001953125f * period);
    start = split * factor;
    gain = func_0018CF28(period, step);
    func_00184F30(work, 0, 0x808);
    func_0018CA60(n, split, gain, work, levels, prevLevel, phases, prevPhase, spacing, step, time);
    func_0018CFB8(state, &angle, 80, spacing);
    func_0018D120(n, phases, levels, angle, period);
    func_0018D218(count, n, factor, phases, levels, split);
    func_00185180(phases + start, phases + count, D_00240B00[*voice], 6.28318548f);
    func_0018D318(count, levels);
    *frequency = step;
    *size = count;
}
/* localdecomp:end func_0018CCD8 */

extern f32 D_00240AE0[5];
extern f32 D_00240AC8[6];
extern f32 func_00184C40(f32);

/* localdecomp:start func_0018CF28 */
f32 func_0018CF28(f32 frequency, f32 energy)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        if (D_00240AE0[i] < frequency) {
            break;
        }
    }
    return D_00240AC8[i] + func_00184C40(energy) * 0.5f + -5.0453186f;
}
/* localdecomp:end func_0018CF28 */

/* localdecomp:start func_0018CFB8 */
void func_0018CFB8(SynthPhase *state, f32 *angle, s32 length, f32 frequency)
{
    f32 phase = state->angle + (frequency + state->frequency) * 0.00613592332f * length;
    f32 turns = phase * 0.159154937f;
    s32 cycles = (s32)(turns > 0.0f ? turns + 0.5f : turns - 0.5f);

    phase -= cycles * 6.28318548f;
    *angle = phase;
    state->angle = phase;
    state->frequency = frequency;
}
/* localdecomp:end func_0018CFB8 */

extern void *(*D_00240780)(s32, s32);

/* localdecomp:start func_0018D068 */
s32 func_0018D068(SynthPhase **out)
{
    SynthPhase *state;
    s32 result = 0;

    if (!out) {
        return 1;
    }
    *out = 0;
    state = D_00240780(1, sizeof(*state));
    if (!state) {
        result = 1;
    } else {
        *out = state;
        state->frequency = 5.0f;
    }
    return result;
}
/* localdecomp:end func_0018D068 */
