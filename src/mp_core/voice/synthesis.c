#include "structs/mp_voice_encoder.h"
#include "structs/mp_voice_vu0.h"
#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern const f32 voice_angle_scale;
extern const f32 *voice_reflection_table;
extern const u8 D_00000000[];
extern const u8 D_000007B0[];
extern void *func_00184F30(void *, s32, s32);
extern void voice_reflection_to_predictor(f32 *, f32 *);
extern void voice_build_cepstrum(const f32 *, f32, f32 *);
extern void *func_00184FF8(void *, const void *, s32);
extern void func_00185108(void *, const void *, s32);
extern void voice_unpack_real_spectrum(f32 *, f32 *, s32);
extern void voice_adjust_spectrum(f32 *, f32 *, f32);
extern void voice_shift_spectrum(f32 *, s16, s16, f32 *, f32);

/* localdecomp:start voice_rebuild_spectrum */
/* voice_rebuild_spectrum: Reconstruct 65 levels and phases in work from gain and the angles in
 * src. Remap frequencies using scale and offset from start onward. reserved0 and reserved1 are
 * unused. */
void voice_rebuild_spectrum(f32 gain, f32 *src, f32 *work, f32 scale, s16 offset, s16 start,
                   s32 reserved0, s32 reserved1)
{
    f32 *levels;
    f32 *phases;
    f32 *reflection;
    f32 *coeff;
    f32 *real = (f32 *)0x700037D0;
    f32 *imag = (f32 *)0x700038E0;
    s32 remaining;

    func_00184F30(work, 0, 0x90C);
    /* The level and phase arrays follow the synthesis workspace. */
    levels = work + 514;
    phases = work + 579;
    reflection = work;
    remaining = 12;
    do {
        u8 index = (u8)(*src++ * voice_angle_scale + 0.5f);
        *reflection++ = voice_reflection_table[index];
    } while (--remaining);
    reflection = work;
    coeff = reflection + 56;
    voice_reflection_to_predictor(reflection, coeff);
    work = reflection + 12;
    voice_build_cepstrum(coeff, gain, work);
    func_00184FF8((void *)0x11004000, work, 44 * sizeof(f32));
    runVoiceMicroprogram(((s32)D_000007B0 - (s32)D_00000000) >> 3);
    func_00185108(real, (void *)0x11004000, 256);
    func_00185108(imag, (void *)0x11004400, 256);
    voice_unpack_real_spectrum(real, imag, 64);
    voice_adjust_spectrum(real, reflection, gain);
    voice_shift_spectrum(real, offset, start, reflection, scale);
    func_00184FF8(levels, real, 65 * sizeof(f32));
    func_00184FF8(phases, imag, 65 * sizeof(f32));
}
/* localdecomp:end voice_rebuild_spectrum */

/* Ps2EeAs needs the compiler-reported small-data sizes before first use. */
__asm__(".extern voice_decode_strong_predictors, 24");
__asm__(".extern voice_decode_weak_predictors, 24");
__asm__(".extern voice_decode_strong_book, 32");
__asm__(".extern voice_decode_weak_book, 32");
__asm__(".extern voice_decode_second_book, 32");
__asm__(".extern voice_decode_third_book, 32");
__asm__(".extern voice_decode_fourth_book, 32");
__asm__(".extern voice_decode_simple_books, 8");

/* localdecomp:start voice_reflection_to_predictor */
/* voice_reflection_to_predictor: Expand 12 reflection factors into the order-12 predictor in
 * coeff. */
void voice_reflection_to_predictor(f32 *reflection, f32 *coeff)
{
    f32 scratch[13];
    f32 *other = scratch;
    f32 *previous;
    s32 i;
    s32 j;

    coeff[0] = 1.0f;
    for (i = 0; i < 12; i++) {
        f32 factor = reflection[i];
        s32 mirror;

        previous = coeff;
        coeff = other;
        other = previous;
        coeff[i + 1] = -factor;
        for (j = 1, mirror = i; j <= i; j++, mirror--) {
            coeff[j] = other[j] - factor * other[mirror];
        }
    }
}
/* localdecomp:end voice_reflection_to_predictor */

extern const f32 *voice_aux_table_dest;

/* localdecomp:start voice_build_cepstrum */
/* voice_build_cepstrum: Generate 44 weighted cepstral terms in out from predictor coeff and gain. */
void voice_build_cepstrum(const f32 *coeff, f32 gain, f32 *out)
{
    s32 order = 12;
    s32 i;
    s32 j;
    f32 sum;

    out[0] = gain;
    for (i = 1; i <= order; i++) {
        sum = -(f32)i * coeff[i];
        for (j = 1; j < i; j++) {
            sum -= coeff[j] * out[i - j];
        }
        out[i] = sum;
    }
    for (; i < 44; i++) {
        sum = 0.0f;
        for (j = 1; j <= 12; j++) {
            sum -= coeff[j] * out[i - j];
        }
        out[i] = sum;
    }
    for (i = 1; i < 44; i++) {
        out[i] = voice_aux_table_dest[i] * out[i];
    }
}
/* localdecomp:end voice_build_cepstrum */

/* localdecomp:start voice_shift_spectrum */
/* voice_shift_spectrum: Resample bins from start with scale and offset into work. Restore the
 * original mean across all 65 bins. */
void voice_shift_spectrum(f32 *bins, s16 offset, s16 start, f32 *work, f32 scale)
{
    f32 sum = 0.0f;
    f32 shifted = 0.0f;
    f32 correction;
    s32 i;

    if (scale == 1.0f && !offset && !start) {
        return;
    }
    for (i = 0; i < 65; i++) {
        if (i >= start) {
            s32 index = (s32)(i * scale) + offset;
            work[i] = bins[index];
            if (index <= 64) {
                work[i] = bins[index];
            } else {
                work[i] = bins[64];
            }
        } else {
            work[i] = bins[i];
        }
        sum += bins[i];
        shifted += work[i];
    }
    correction = (sum - shifted) / 65.0f;
    for (i = 0; i < 65; i++) {
        bins[i] = work[i] + correction;
    }
}
/* localdecomp:end voice_shift_spectrum */

/* localdecomp:start voice_read_bits */
/* voice_read_bits: Extract width bits into out from the circular stream, updating its byte and
 * bit cursors. */
void voice_read_bits(BitStream *stream, u8 *out, s32 width)
{
    s32 mask = (1 << width) - 1;
    u16 *byteIndex = stream->read;
    u8 *bit = stream->readBit;
    s32 shift = *bit;
    u8 *data = stream->bytes + *byteIndex;
    u16 size = stream->size;

    s32 total = shift + width;
    if (total >> 3) {
        s32 availableBits = 8 - shift;
        *out = *data++ >> shift;
        if (++*byteIndex >= size) {
            *byteIndex = 0;
            data = stream->bytes;
        }
        *out |= (*data & (mask >> availableBits)) << availableBits;
        total -= 8;
    } else {
        *out = (*data >> shift) & mask;
        if (total == 8) {
            total = 0;
            if (++*byteIndex >= size) {
                *byteIndex = 0;
            }
        }
    }
    *bit = total;
}
/* localdecomp:end voice_read_bits */

extern s32 voice_vu_mode;
extern const f32 voice_angle_scale;
extern f32 *voice_cosine_table;
extern f32 *voice_sine_table;
extern void *func_00184F30(void *, s32, s32);
extern void voice_vu_inverse_fft(f32 *, f32 *, s32);
extern void voice_inverse_real_fft(f32 *, f32 *, s32);

/* localdecomp:start voice_mix_harmonics */
/* voice_mix_harmonics: Combine the three synths at their respective steps and harmonic counts.
 * Invert the spectrum and crossfade 80 samples into output using length to set the ramp. */
void voice_mix_harmonics(f32 stepA, s32 countA, f32 stepB, s32 countB, f32 stepC, s32 countC,
                   s32 length, s16 *output, VoiceSynth *synthA, VoiceSynth *synthB, VoiceSynth *synthC)
{
    f32 *real = (f32 *)0x700037D0;
    f32 *imag = (f32 *)0x70003BE0;
    f32 *phaseA = synthA->phases;
    f32 *levelA = synthA->levels;
    f32 *phaseB = synthB->phases;
    f32 *levelB = synthB->levels;
    f32 *phaseC = synthC->phases;
    f32 *levelC = synthC->levels;
    f32 *history;
    f32 volumeA;
    f32 volumeB;
    f32 volumeC;
    f32 frequencyBin = stepA;
    f32 oldWeight;
    f32 newWeight;
    f32 increment;
    f32 *even;
    f32 *odd;
    f32 sample;
    s32 i;
    s32 j;
    s32 bin;
    s32 angle;
    f32 amplitude;

    volumeA = synthA->volume * 0.5f;
    history = synthA->work;
    volumeB = synthB->volume * 0.5f;
    volumeC = synthC->volume * 0.5f;
    length >>= 1;
    func_00184F30(real, 0, 257 * sizeof(f32));
    func_00184F30(imag, 0, 257 * sizeof(f32));
    for (i = 0; i < countA; i++) {
        bin = (s32)(frequencyBin + 0.5f);
        amplitude = levelA[i] * volumeA;
        angle = (s32)(phaseA[i] * voice_angle_scale + 0.5f);
        angle &= 255;

        real[bin] = amplitude * voice_cosine_table[angle];
        imag[bin] = amplitude * voice_sine_table[angle];
        frequencyBin += stepA;
    }
    frequencyBin = stepB;
    for (i = 0; i < countB; i++) {
        bin = (s32)(frequencyBin + 0.5f);
        amplitude = levelB[i] * volumeB;
        angle = (s32)(phaseB[i] * voice_angle_scale + 0.5f);
        angle &= 255;

        real[bin] += amplitude * voice_cosine_table[angle];
        imag[bin] += amplitude * voice_sine_table[angle];
        frequencyBin += stepB;
    }
    frequencyBin = stepC;
    for (i = 0; i < countC; i++) {
        bin = (s32)(frequencyBin + 0.5f);
        amplitude = levelC[i] * volumeC;
        angle = (s32)(phaseC[i] * voice_angle_scale + 0.5f);
        angle &= 255;

        real[bin] += amplitude * voice_cosine_table[angle];
        imag[bin] += amplitude * voice_sine_table[angle];
        frequencyBin += stepC;
    }
    if (voice_vu_mode > 0) {
        voice_vu_inverse_fft(real, imag, 512);
    } else {
        voice_inverse_real_fft(real, imag, 512);
    }

    increment = length > 0 ? 1.0f / length : 0.0f;
    even = (f32 *)0x70003B30;
    odd = (f32 *)0x70003F40;
    newWeight = 0.0f;
    oldWeight = 1.0f;
    /* Each iteration writes an even and an odd sample. */
    j = 40;
    do {
        sample = *output * oldWeight + *even++ * newWeight;
        *output = (s16)(sample + 0.5f);
        output++;
        newWeight += increment;
        oldWeight -= increment;
        sample = *output * oldWeight + *odd++ * newWeight;
        *output = (s16)(sample + 0.5f);
        output++;
        newWeight += increment;
        oldWeight -= increment;
    } while (--j > 0);
    even = (f32 *)0x700037D0;
    odd = (f32 *)0x70003BE0;
    for (j = 0; j < 40; j++) {
        *history++ = *even++;
        *history++ = *odd++;
    }
}
/* localdecomp:end voice_mix_harmonics */

extern const f32 voice_decode_strong_mean[];
extern const f32 voice_decode_weak_mean[];
extern const f32 *voice_decode_strong_predictors[6];
extern const f32 *voice_decode_weak_predictors[6];
extern Codebook voice_decode_strong_book;
extern Codebook voice_decode_weak_book;
extern Codebook voice_decode_second_book;
extern Codebook voice_decode_third_book;
extern Codebook voice_decode_fourth_book;
extern SimpleBook *voice_decode_simple_books[2];
extern void voice_decode_pair(Codebook **, s32, s32 *, f32 *);

/* localdecomp:start voice_decode_spectrum */
/* voice_decode_spectrum: Reconstruct count coefficients in dst from indices using work and the
 * predictors selected by strength. */
void voice_decode_spectrum(s32 *indices, f32 *dst, s32 count, f32 *work, f32 strength)
{
    struct {
        Codebook *books[4];
        s32 base;
    } decoder;
    f32 *values = work + 80;
    f32 *prediction = work + 92;
    const f32 *mean;
    const f32 **matrices;
    s32 i;
    s32 j;
    s32 column;
    s32 *offset;

    if (strength > 0.8f) {
        mean = voice_decode_strong_mean;
        matrices = voice_decode_strong_predictors;
        decoder.books[0] = &voice_decode_strong_book;
    } else {
        decoder.books[0] = &voice_decode_weak_book;
        mean = voice_decode_weak_mean;
        matrices = voice_decode_weak_predictors;
    }
    decoder.books[1] = &voice_decode_second_book;
    decoder.books[2] = &voice_decode_third_book;
    decoder.books[3] = &voice_decode_fourth_book;
    decoder.base = 0;
    i = 0;
    offset = &decoder.base;
    for (; i < 6; i++) {
        if (i < 4) {
            voice_decode_pair(decoder.books, i, indices + decoder.base, values + decoder.base);
        } else {
            const f32 *pair = voice_decode_simple_books[i - 4]->table + 2 * indices[decoder.base];
            values[decoder.base] = pair[0];
            values[decoder.base + 1] = pair[1];
        }
        for (j = 0; j < 2; j++) {
            const f32 *row = matrices[i] + j * (*offset);
            f32 sum = 0.0f;
            for (column = 0; column < (*offset); column++) {
                sum += row[column] * values[column];
            }
            prediction[j] = sum;
        }
        values[(*offset)++] += prediction[0];
        values[(*offset)++] += prediction[1];
    }
    for (i = 0; i < count; i++) {
        dst[i] = values[i] + mean[i];
    }
}
/* localdecomp:end voice_decode_spectrum */

LINKER_REMNANT("asm/mp_core/remnants", func_0018C8E0);

/* localdecomp:start voice_decode_pair */
/* voice_decode_pair: Decode coarse and fine codes with books at index. Undo the fine rotation and
 * write the reconstructed pair to out. */
void voice_decode_pair(Codebook **books, s32 index, s32 *codes, f32 *out)
{
    f32 residual[2];
    const f32 *pair;
    const f32 *table;
    const f32 *fine;
    const f32 *rotation;
    s32 special = 0;
    s32 i;
    f32 scale;

    pair = books[index]->coarse;
    pair += 2 * codes[0];
    out[0] = pair[0];
    out[1] = pair[1];
    for (i = 0; i < books[index]->specialCount; i++) {
        if (books[index]->list[i] == codes[0]) {
            special = 1;
            break;
        }
    }
    if (special == 1) {
        table = books[index]->special;
    } else {
        table = books[index]->regular;
    }
    fine = table + 2 * codes[1];
    residual[0] = fine[0];
    residual[1] = fine[1];
    rotation = books[index]->rotation + 2 * codes[0];
    scale = rotation[0] * rotation[0] + rotation[1] * rotation[1];
    scale = 1.0f / scale;
    out[0] += scale * (residual[0] * rotation[0] - residual[1] * rotation[1]);
    out[1] += scale * (residual[1] * rotation[0] + residual[0] * rotation[1]);
}
/* localdecomp:end voice_decode_pair */

LINKER_REMNANT("asm/mp_core/remnants", func_0018CA58);

/* Ps2EeAs needs the compiler-reported small-data sizes before first use. */
__asm__(".extern voice_phase_seeds, 48");
__asm__(".extern voice_noise_gain_bands, 20");
__asm__(".extern voice_noise_gain_offsets, 24");

/* localdecomp:start voice_interpolate_harmonics */
/* voice_interpolate_harmonics: Sample count harmonics at spacing in work. Blend levels and phases
 * with prevLevel and prevPhase by blend and add gain from split onward. step is unused. */
void voice_interpolate_harmonics(s32 count, s32 split, f32 gain, f32 *work, f32 *levels, f32 *prevLevel, f32 *phases,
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
/* localdecomp:end voice_interpolate_harmonics */

extern void voice_make_harmonics(SynthPhase *, s16 *, f32 *, f32 *, f32 *, f32 *, f32 *,
                          s32 *, f32, f32, f32, f32 *, s32 *);

/* localdecomp:start voice_advance_synth */
/* voice_advance_synth: Use frame and state to prepare the next 80 samples for output. Advance
 * position and report harmonic spacing and count. */
void voice_advance_synth(VoiceSynth *state, f32 *frame, s16 *output, s32 *position, f32 *spacing, s32 *count)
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
        voice_make_harmonics(state->phase, output, state->work, state->previousLevel, state->previousPhase,
                      state->phases, state->levels, &state->voice, pair[0], pair[1], time, spacing, count);
        *position += 80;
        state->position += 80.0f;
    }
    if (!state->first && length < state->position) {
        state->position -= length;
    }
}
/* localdecomp:end voice_advance_synth */

extern f32 voice_phase_seeds[3][4];
extern f32 voice_noise_gain(f32, f32);
extern void *func_00184F30(void *, s32, s32);
extern void voice_interpolate_harmonics(s32, s32, f32, f32 *, f32 *, f32 *, f32 *, f32 *, f32, f32, f32);
extern void voice_advance_phase(SynthPhase *, f32 *, s32, f32);
extern void voice_phase_harmonics(s32, f32 *, f32 *, f32, f32);
extern void voice_expand_harmonics(s32, s32, s32, f32 *, f32 *, s32);
extern void func_00185180(f32 *, f32 *, f32 *, f32);
extern void voice_limit_levels(s32, f32 *);

/* localdecomp:start voice_make_harmonics */
/* voice_make_harmonics: Use period, strength and time to blend work with prevLevel and prevPhase.
 * Advance state, fill phases and levels for voice and return spacing and count via frequency and
 * size. output is unused. */
void voice_make_harmonics(SynthPhase *state, s16 *output, f32 *work, f32 *prevLevel, f32 *prevPhase,
                   f32 *phases, f32 *levels, s32 *voice, f32 period, f32 strength, f32 time,
                   f32 *frequency, s32 *size)
{
    f32 angle;
    f32 spacing = 512.0f / period;
    s32 harmonics = (s32)(period * 0.5f);
    s32 factor;
    s32 count;
    s32 split;
    s32 start;
    f32 step;
    f32 gain;

    strength *= 256.0f;
    if ((s32)(spacing * harmonics + 0.5f) >= 256) {
        harmonics--;
    }
    if (harmonics > 100) {
        harmonics = 100;
    }
    if (strength < 256.0f) {
        factor = 100 / harmonics;
    } else {
        factor = 1;
    }
    step = spacing / factor;
    count = harmonics * factor;
    split = (s32)(strength * 0.001953125f * period);
    /* Keep periodic phases below the split and fill the rest with noise phases. */
    start = split * factor;
    gain = voice_noise_gain(period, step);
    func_00184F30(work, 0, 0x808);
    voice_interpolate_harmonics(harmonics, split, gain, work, levels, prevLevel, phases, prevPhase, spacing, step, time);
    voice_advance_phase(state, &angle, 80, spacing);
    voice_phase_harmonics(harmonics, phases, levels, angle, period);
    voice_expand_harmonics(count, harmonics, factor, phases, levels, split);
    func_00185180(phases + start, phases + count, voice_phase_seeds[*voice], 6.28318548f);
    voice_limit_levels(count, levels);
    *frequency = step;
    *size = count;
}
/* localdecomp:end voice_make_harmonics */

extern f32 voice_noise_gain_bands[5];
extern f32 voice_noise_gain_offsets[6];
extern f32 func_00184C40(f32);

/* localdecomp:start voice_noise_gain */
/* voice_noise_gain: Select a band from period and return the noise gain adjusted by harmonic
 * spacing. */
f32 voice_noise_gain(f32 period, f32 spacing)
{
    s32 band;

    for (band = 0; band < 5; band++) {
        if (voice_noise_gain_bands[band] < period) {
            break;
        }
    }
    return voice_noise_gain_offsets[band] + func_00184C40(spacing) * 0.5f + -5.0453186f;
}
/* localdecomp:end voice_noise_gain */

/* localdecomp:start voice_advance_phase */
/* voice_advance_phase: Integrate frequency over length samples using the previous frequency in
 * state. Wrap to the nearest turn and store angle. */
void voice_advance_phase(SynthPhase *state, f32 *angle, s32 length, f32 frequency)
{
    f32 phase = state->angle + (frequency + state->frequency) * 0.00613592332f * length;
    f32 turns = phase * 0.159154937f;
    s32 cycles = (s32)(turns > 0.0f ? turns + 0.5f : turns - 0.5f);

    phase -= cycles * 6.28318548f;
    *angle = phase;
    state->angle = phase;
    state->frequency = frequency;
}
/* localdecomp:end voice_advance_phase */

extern void *(*voice_allocate)(s32, s32);

/* localdecomp:start voice_create_synth_phase */
/* voice_create_synth_phase: Allocate phase history in out with frequency 5. Return 0 or 1 on
 * failure. */
s32 voice_create_synth_phase(SynthPhase **out)
{
    SynthPhase *state;
    s32 result = 0;

    if (!out) {
        return 1;
    }
    *out = 0;
    state = voice_allocate(1, sizeof(*state));
    if (!state) {
        result = 1;
    } else {
        *out = state;
        state->frequency = 5.0f;
    }
    return result;
}
/* localdecomp:end voice_create_synth_phase */

extern void (*voice_release)(void *);

/* localdecomp:start voice_free_synth_phase */
/* voice_free_synth_phase: Release the phase tracker at data and clear the pointer. */
void voice_free_synth_phase(void **data) {
    if (*data) {
        voice_release(*data);
        *data = 0;
    }
}
/* localdecomp:end voice_free_synth_phase */

LINKER_REMNANT("asm/mp_core/remnants", func_0018D118);

extern f32 func_00184C60(f32);

/* localdecomp:start voice_phase_harmonics */
/* voice_phase_harmonics: Advance count phases by multiples of step with a period-dependent offset
 * and expand logarithmic levels. */
void voice_phase_harmonics(s32 count, f32 *phases, f32 *levels, f32 step, f32 period)
{
    s32 start = (s32)(period * 0.1875f);
    f32 phase = step;
    f32 offset = 0.318309873f;
    s32 i;

    for (i = 0; i < count; i++) {
        phases[i] += phase;
        phase += step;
        if (i >= start) {
            offset += 0.0159154944f;
        }
        if (!(i & 1)) {
            phases[i] += offset;
        }
        levels[i] = func_00184C60(levels[i]);
    }
}
/* localdecomp:end voice_phase_harmonics */

/* localdecomp:start voice_expand_harmonics */
/* voice_expand_harmonics: Expand count levels and phases backward by factor to outputCount.
 * Repeat noisy bins at and above split and insert zeros below it. */
void voice_expand_harmonics(s32 outputCount, s32 count, s32 factor, f32 *phases, f32 *levels, s32 split)
{
    s32 writeIndex = outputCount - 1;
    s32 i;

    count--;
    for (; count >= split; count--) {
        for (i = 0; i < factor; i++, writeIndex--) {
            levels[writeIndex] = levels[count];
            phases[writeIndex] = phases[count];
        }
    }
    for (; count >= 0; count--) {
        levels[writeIndex] = levels[count];
        phases[writeIndex] = phases[count];
        writeIndex--;
        for (i = 1; i < factor; i++, writeIndex--) {
            levels[writeIndex] = 0.0f;
            phases[writeIndex] = 0.0f;
        }
    }
}
/* localdecomp:end voice_expand_harmonics */

/* localdecomp:start voice_limit_levels */
/* voice_limit_levels: Scale count levels together if their sum would exceed the signed sample
 * maximum. */
void voice_limit_levels(s32 count, f32 *levels)
{
    f32 factor = 1.0f;
    f32 sum = 0.0f;
    s32 i;

    for (i = 0; i < count; i++) {
        sum += levels[i];
    }
    if (sum > 32767.0f) {
        factor = 32767.0f / sum;
    }
    while (count-- > 0) {
        *levels++ *= factor;
    }
}
/* localdecomp:end voice_limit_levels */

LINKER_REMNANT("asm/mp_core/remnants", func_0018D3A8);
