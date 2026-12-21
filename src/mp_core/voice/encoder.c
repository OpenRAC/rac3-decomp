#include "structs/mp_voice_encoder.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 voice_vu_mode;
extern s32 voice_begin_mode_three(void *);
extern s32 voice_end_mode_three(void *);
extern s32 voice_analyze_frame(const s16 *, VoiceEncoder *, f32 *);
extern void voice_quantize_frame(s32 *, QuantizerState *, f32 *);
extern void voice_pack_frame(s32 *, u8 *, u16 *, u8 *, s32, u16);

/* localdecomp:start voice_encode_frame */
/* voice_encode_frame: Validate encoder handle and buffer cursors, analyze a frame and pack its
 * codes. Return 0 or a codec argument error. */
s32 voice_encode_frame(VoiceHandle *handle, VoiceBuffer *buffer)
{
    f32 frame[17];
    s32 codes[17];

    if (!buffer) {
        return 6170;
    }
    if (!buffer->packet) {
        return 6130;
    }
    if (!buffer->samples) {
        return 6125;
    }
    if (buffer->used >= buffer->capacity) {
        return 6145;
    }
    if (buffer->field12 >= buffer->capacity) {
        return 6150;
    }
    if (buffer->field10 >= 8) {
        return 6135;
    }
    if (buffer->field14 >= 8) {
        return 6140;
    }
    /* All codec handles carry this signature. Type 10 selects the encoder. */
    if (!handle || handle->magic != 0xFACE) {
        return 6100;
    }
    if (handle->type != 10) {
        return 6110;
    }
    if (voice_vu_mode == 3) {
        voice_begin_mode_three(handle);
    }
    voice_analyze_frame(buffer->samples, handle->channel, frame);
    voice_quantize_frame(codes, (QuantizerState *)handle->channel, frame);
    voice_pack_frame(codes, buffer->packet, &buffer->field12, &buffer->field14, buffer->capacity, 0);
    if (voice_vu_mode == 3) {
        voice_end_mode_three(handle);
    }
    return 0;
}
/* localdecomp:end voice_encode_frame */

extern s32 voice_report_failure(s32);
extern s32 func_0011E718(const char *, ...);
extern const char voice_setup_error_text[];
extern const char voice_setup_failure_text[];
extern void *(*voice_allocate)(s32, s32);
extern u16 voice_handle_count;

extern s32 voice_create_analysis(VoiceEncoder **, void *);
extern s32 voice_close_encoder(VoiceHandle **);

/* localdecomp:start voice_open_encoder */
/* voice_open_encoder: Allocate the type 10 encoder in out and initialize its analysis channel.
 * Return 0 or an argument, setup or memory error. */
s32 voice_open_encoder(VoiceHandle **out)
{
    VoiceHandle *handle;
    s32 status;

    if (!out) {
        return 6170;
    }
    *out = 0;
    status = voice_report_failure(0);
    if (status == 1) {
        func_0011E718(voice_setup_error_text);
        return 6501;
    }
    if (status == -1) {
        func_0011E718(voice_setup_failure_text);
        return 6501;
    }
    handle = voice_allocate(1, sizeof(*handle));
    if (!handle) {
        return 6000;
    }
    *out = handle;
    handle->type = 10;
    handle->magic = 0xFACE;
    handle->version = 100;
    handle->flags = 3000;
    if (voice_vu_mode == 3) {
        handle->work = voice_allocate(4096, 1);
        if (!handle->work) {
            return 6000;
        }
        handle->scratch = voice_allocate(4096, 1);
        if (!handle->scratch) {
            return 6000;
        }
    }
    if (voice_create_analysis(&handle->channel, handle->context)) {
        voice_close_encoder(out);
        return 6000;
    }
    voice_handle_count++;
    return 0;
}
/* localdecomp:end voice_open_encoder */

extern void (*voice_release)(void *);
extern s32 voice_free_analysis(VoiceEncoder **);

/* localdecomp:start voice_close_encoder */
/* voice_close_encoder: Invalidate and free the handle in out and clear it. Return 0 or an output,
 * signature or type error. */
s32 voice_close_encoder(VoiceHandle **out)
{
    VoiceHandle *handle;

    if (!out) {
        return 6170;
    }
    if (!*out || (*out)->magic != 0xFACE) {
        return 6100;
    }
    if ((*out)->type != 10) {
        return 6115;
    }
    voice_handle_count--;
    handle = *out;
    handle->magic = 0;
    voice_free_analysis(&handle->channel);
    if (handle->work) {
        voice_release(handle->work);
        handle->work = 0;
    }
    if (handle->scratch) {
        voice_release(handle->scratch);
        handle->scratch = 0;
    }
    if (handle) {
        voice_release(handle);
    }
    *out = 0;
    return 0;
}
/* localdecomp:end voice_close_encoder */
