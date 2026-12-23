#include "structs/mp_voice_encoder.h"
#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 voice_vu_mode;
__asm__(".extern voice_vu_mode, 16");
extern s32 voice_program_cached;
extern s32 voice_aux_table_dest;
__asm__(".extern voice_aux_table_dest, 16");
extern s32 voice_scratch_table_bytes;
__asm__(".extern voice_scratch_table_bytes, 16");
extern s32 voice_aux_table_bytes;
__asm__(".extern voice_aux_table_bytes, 16");
extern u8 voice_scratch_table[];
extern u8 voice_aux_table[];
extern void voice_load_vu_program(s32);
extern void voice_load_second_vu_program(s32);

typedef struct {
    u8 pad00[4];
    void *source;
    void *dest;
} VoiceDecoderStorage;

typedef struct {
    u8 pad00[0x1C];
    VoiceDecoderStorage *buffer;
} VoiceDecoderStorageOwner;
extern void voice_dma_to_scratch(void *source, u32 address, s32 size);
extern void *func_00184FF8(void *, const void *, s32);
extern void voice_wait_scratch(void);

/* localdecomp:start voice_prepare_encoder_memory */
/* voice_prepare_encoder_memory: In mode 4, upload the first VU program and stage its scratchpad
 * tables. Return 0. */
s32 voice_prepare_encoder_memory(void) {
    if (voice_vu_mode == 4) {
        voice_load_vu_program(voice_program_cached);
        voice_dma_to_scratch(voice_scratch_table, 0x70003210, voice_scratch_table_bytes);
        func_00184FF8((void *)voice_aux_table_dest, voice_aux_table, voice_aux_table_bytes);
        voice_wait_scratch();
        voice_program_cached = 1;
    }
    return 0;
}
/* localdecomp:end voice_prepare_encoder_memory */
/* localdecomp:start voice_prepare_decoder_memory */
/* voice_prepare_decoder_memory: Stage the second VU program in mode 4 and copy the saved state
 * into the work area of voice. Return 0. */
s32 voice_prepare_decoder_memory(VoiceDecoderStorageOwner *voice) {
    if (voice_vu_mode == 4) {
        voice_load_second_vu_program(voice_program_cached);
        voice_dma_to_scratch(voice_scratch_table, 0x70003210, voice_scratch_table_bytes);
        func_00184FF8((void *)voice_aux_table_dest, voice_aux_table, voice_aux_table_bytes);
        voice_wait_scratch();
        voice_program_cached = 1;
    }
    func_00184FF8(voice->buffer->dest, voice->buffer->source, 0x3210);
    return 0;
}
/* localdecomp:end voice_prepare_decoder_memory */

extern void *func_00184FF8(void *, const void *, s32);

/* localdecomp:start voice_save_decoder_state */
/* voice_save_decoder_state: Save all three decoders after mixing. Copy 0x3210 bytes from the
 * shared work area back to the allocation held by left. center and right are unused. */
void voice_save_decoder_state(DecoderHandle *left, DecoderHandle *center, DecoderHandle *right) {
    func_00184FF8(left->state->allocation, left->state->base, 0x3210);
}
/* localdecomp:end voice_save_decoder_state */

/* localdecomp:start voice_complex_energy */
/* voice_complex_energy: Write count squared magnitudes to energy from the real and imaginary
 * components. */
void voice_complex_energy(const f32 *real, const f32 *imag, s32 count, f32 *energy) {
    while (count > 0) {
        *energy++ = *real * *real + *imag * *imag;
        ++real;
        ++imag;
        --count;
    }
}
/* localdecomp:end voice_complex_energy */

/* localdecomp:start voice_scale_vector */
/* voice_scale_vector: Multiply count values from src by scale and write them to dst. */
void voice_scale_vector(const f32 *src, s32 count, f32 scale, f32 *dst) {
    while (count-- > 0) {
        *dst++ = *src++ * scale;
    }
}
/* localdecomp:end voice_scale_vector */

/* localdecomp:start voice_find_peak */
/* voice_find_peak: Write the index and value of the first maximum in count samples of data. */
void voice_find_peak(f32 *data, s32 count, s32 *index, f32 *value) {
    f32 best = *data++;
    s32 position = 0;
    s32 i;

    for (i = 1; i < count; i++) {
        f32 current = *data++;

        if (best < current) {
            best = current;
            position = i;
        }
    }
    *index = position;
    *value = best;
}
/* localdecomp:end voice_find_peak */
