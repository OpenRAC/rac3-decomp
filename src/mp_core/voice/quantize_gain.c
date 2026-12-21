#include "common.h"
#include "structs/mp_voice_encoder.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* ADDA.S and MADDA.S accumulate in ACC and MADD.S $f5,$f5,$f5 reads it back with $f5 = 0;
 * a nop follows the 3-operand MULT, the only one in mp_core. */
/* voice_score_period_candidate: Return a score for a trial pitch period from peak indices, their
 * count, spectral energy, bin count and scale. */
ASM_FUNC("asm/mp_core/handwritten", func_00185320);
/* The dot product uses MULA.S, MADDA.S and a final MADD.S in the return delay slot. */
/* voice_dot_product: Return the sum of pairwise products of two sample arrays over the requested
 * count. Equal arrays yield energy. */
ASM_FUNC("asm/mp_core/handwritten", func_00185480);

extern f32 voice_gain_levels[];

/* localdecomp:start voice_quantize_gain */
/* voice_quantize_gain: Return the index of the nearest of 64 gain levels to value. */
s32 voice_quantize_gain(f32 value)
{
    s32 i;
    s32 best = 0;
    f32 delta;
    f32 error = value - voice_gain_levels[0];

    error *= error;

    for (i = 1; i < 64; i++) {
        delta = value - voice_gain_levels[i];
        if (delta * delta < error) {
            error = delta * delta;
            best = i;
        }
    }
    return best;
}
/* localdecomp:end voice_quantize_gain */

extern f32 voice_strength_levels[8];
/* The loop uses a separate, absolute relocation at the second entry. */
extern f32 voice_strength_levels_tail[] __attribute__((section(".sdata")));

/* localdecomp:start voice_quantize_strength */
/* voice_quantize_strength: Return the closest strength code for second. Set bit 3 when first is
 * closer to that level than to previous. */
s32 voice_quantize_strength(f32 previous, f32 first, f32 second)
{
    s32 i;
    s32 useCurrent = 0;
    s32 best = 0;
    f32 delta;
    f32 error = second - voice_strength_levels[0];

    error *= error;

    for (i = 1; i < 8; i++) {
        delta = second - voice_strength_levels_tail[i - 1];
        if (delta * delta < error) {
            error = delta * delta;
            best = i;
        }
    }
    if ((voice_strength_levels[best] - first) * (voice_strength_levels[best] - first) <
        (previous - first) * (previous - first)) {
        useCurrent = 1;
    }
    return best + useCurrent * 8;
}
/* localdecomp:end voice_quantize_strength */

extern f32 voice_level_at(f32 *, s32, s32);

/* localdecomp:start voice_decode_strength */
/* voice_decode_strength: Use code to reconstruct second and choose previous or the new level for
 * first. */
void voice_decode_strength(s32 code, f32 previous, f32 *first, f32 *second)
{
    s32 useCurrent = code & 8;
    f32 value = voice_level_at(voice_strength_levels, 8, code - useCurrent);

    *second = value;
    if (!useCurrent) {
        *first = previous;
    } else {
        *first = value;
    }
}
/* localdecomp:end voice_decode_strength */


extern s32 voice_quantize_strength(f32, f32, f32);
extern void voice_decode_strength(s32, f32, f32 *, f32 *);
extern s32 voice_quantize_period(f32);
extern f32 voice_decode_period(s32);
extern s32 voice_quantize_gain(f32);
extern void voice_quantize_spectrum(f32 *, s32 *, s32, f32);

/* localdecomp:start voice_quantize_frame */
/* voice_quantize_frame: Quantize strength, period, gain and six spectral pairs from data into
 * codes. Update data and the prediction state with reconstructed values. */
void voice_quantize_frame(s32 *codes, QuantizerState *state, f32 *data)
{
    f32 *current = data + 2;

    codes[1] = voice_quantize_strength(state->previous, data[1], current[1]);
    voice_decode_strength(codes[1], state->previous, &data[1], &current[1]);
    codes[2] = voice_quantize_period(current[0]);
    current[0] = voice_decode_period(codes[2]);
    codes[0] = voice_quantize_gain(data[4]);
    voice_quantize_spectrum(&current[3], &codes[3], 12, current[1]);
    state->previous = current[1];
    state->gain = current[0];
}
/* localdecomp:end voice_quantize_frame */
