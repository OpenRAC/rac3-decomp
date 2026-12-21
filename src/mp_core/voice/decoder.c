#include "structs/mp_voice_encoder.h"
#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern const CodecName voice_codec_name;
extern f32 func_001369D0(f32);

/* localdecomp:start voice_describe_codec */
/* voice_describe_codec: Fill info for the 3200 bit/s mono codec. A 160-sample frame at 8 kHz
 * takes 64 bits. Return 0 or 6170 for a null pointer. */
s32 voice_describe_codec(CodecInfo *info)
{
    if (!info) {
        return 6170;
    }
    info->type = 4;
    info->name = voice_codec_name;
    info->version = 100;
    info->flags = 3000;
    info->sampleRate = 8000;
    info->sampleBits = 16;
    info->samples = 160;
    info->bitRate = 3200;
    info->field50 = 64;
    info->field58 = 64;
    info->bits = 64;
    info->frames = (u16)func_001369D0(145.0f / 160.0f);
    info->padding = info->frames * 160 - 145;
    info->inputChannels = 1;
    info->outputChannels = 1;
    return 0;
}
/* localdecomp:end voice_describe_codec */

extern s32 voice_decode_mix_checked(DecoderHandle *, DecoderHandle *, DecoderHandle *, VoiceBuffer *, VoiceBuffer *, VoiceBuffer *, s32, s32, s32);

/* localdecomp:start voice_decode_mix */
/* voice_decode_mix: Decode left, center and right with their respective buffers and zero reserved
 * arguments. Return the mixer status. */
s32 voice_decode_mix(DecoderHandle *left, DecoderHandle *center, DecoderHandle *right,
                  VoiceBuffer *leftBuffer, VoiceBuffer *centerBuffer, VoiceBuffer *rightBuffer) {
    return voice_decode_mix_checked(left, center, right, leftBuffer, centerBuffer, rightBuffer, 0, 0, 0);
}
/* localdecomp:end voice_decode_mix */

extern s32 voice_vu_mode;
extern s32 voice_begin_mode_three(void *);
extern s32 voice_end_mode_three(void *);
extern s32 voice_prepare_vu(void);
extern void voice_decode_three_frames(DecoderHandle *, DecoderHandle *, DecoderHandle *,
                          f32 *, s32 *, s32, s32, s32, f32 *, s32 *, s32, s32, s32,
                          f32 *, s32 *, s32, s32, s32);
extern void voice_mix_harmonics(f32, s32, f32, s32, f32, s32, s32, s16 *,
                          VoiceSynth *, VoiceSynth *, VoiceSynth *);

/* 0018DF38 passes the three decoders first, then their buffers and three zero slots. */
/* localdecomp:start voice_decode_mix_checked */
/* voice_decode_mix_checked: Check each decoder and its matching packet and sample buffer. Mix 160
 * samples into the left buffer. Return 0 or the first validation error. reservedA, reservedB and
 * reservedC are unused. */
s32 voice_decode_mix_checked(DecoderHandle *leftDecoder, DecoderHandle *centerDecoder, DecoderHandle *rightDecoder,
                  VoiceBuffer *left, VoiceBuffer *center, VoiceBuffer *right,
                  s32 reservedA, s32 reservedB, s32 reservedC)
{
    f32 leftStep;
    s32 leftCount;
    f32 centerStep;
    s32 centerCount;
    f32 rightStep;
    s32 rightCount;

    if (!leftDecoder || leftDecoder->magic != 0xFACE) {
        return 6100;
    }
    if (leftDecoder->type != 11) {
        return 6115;
    }
    if (!centerDecoder || centerDecoder->magic != 0xFACE) {
        return 6100;
    }
    if (centerDecoder->type != 11) {
        return 6115;
    }
    if (!rightDecoder || rightDecoder->magic != 0xFACE) {
        return 6100;
    }
    if (rightDecoder->type != 11) {
        return 6115;
    }

    if (!left) {
        return 6170;
    }
    if (!left->packet) {
        return 6130;
    }
    if (!left->samples) {
        return 6125;
    }
    if (left->used >= left->capacity) {
        return 6145;
    }
    if (left->field12 >= left->capacity) {
        return 6150;
    }
    /* Packet bit offsets must fit in one byte. */
    if (left->field10 >= 8) {
        return 6135;
    }
    if (left->field14 >= 8) {
        return 6140;
    }

    if (!center) {
        return 6170;
    }
    if (!center->packet) {
        return 6130;
    }
    if (!center->samples) {
        return 6125;
    }
    if (center->used >= center->capacity) {
        return 6145;
    }
    if (center->field12 >= center->capacity) {
        return 6150;
    }
    if (center->field10 >= 8) {
        return 6135;
    }
    if (center->field14 >= 8) {
        return 6140;
    }

    if (!right) {
        return 6170;
    }
    if (!right->packet) {
        return 6130;
    }
    if (!right->samples) {
        return 6125;
    }
    if (right->used >= right->capacity) {
        return 6145;
    }
    if (right->field12 >= right->capacity) {
        return 6150;
    }
    if (right->field10 >= 8) {
        return 6135;
    }
    if (right->field14 >= 8) {
        return 6140;
    }

    leftDecoder->buffer = left;
    centerDecoder->buffer = center;
    rightDecoder->buffer = right;
    if (voice_vu_mode == 3) {
        voice_begin_mode_three(rightDecoder);
        voice_begin_mode_three(centerDecoder);
        voice_begin_mode_three(leftDecoder);
    }

    voice_prepare_vu();
    voice_decode_three_frames(leftDecoder, centerDecoder, rightDecoder,
                  &leftStep, &leftCount, 0, 0, 0,
                  &centerStep, &centerCount, 0, 0, 0,
                  &rightStep, &rightCount, 0, 0, 0);
    voice_mix_harmonics(leftStep, leftCount, centerStep, centerCount, rightStep, rightCount, 160, left->samples,
                  leftDecoder->state, centerDecoder->state, rightDecoder->state);
    if (voice_vu_mode == 3) {
        voice_end_mode_three(rightDecoder);
        voice_end_mode_three(centerDecoder);
        voice_end_mode_three(leftDecoder);
    }
    return 0;
}
/* localdecomp:end voice_decode_mix_checked */

LINKER_REMNANT("asm/mp_core/remnants", func_0018E250);

extern void *(*voice_allocate)(s32, s32);
extern u16 voice_handle_count;
extern s32 voice_vu_mode;
extern s32 voice_create_synths(VoiceSynth **, VoiceSynth **, VoiceSynth **);
extern s32 voice_destroy_decoders(DecoderHandle **, DecoderHandle **, DecoderHandle **);

/* localdecomp:start voice_create_decoders */
/* voice_create_decoders: Allocate handles in first, second and third for the three-way mixer.
 * Return 0, 6170 for missing outputs or 6000 for allocation failure. */
s32 voice_create_decoders(DecoderHandle **first, DecoderHandle **second, DecoderHandle **third)
{
    DecoderHandle *firstHandle;
    DecoderHandle *secondHandle;
    DecoderHandle *thirdHandle;

    if (!first || !second || !third) {
        return 6170;
    }
    *first = 0;
    *second = 0;
    *third = 0;
    firstHandle = voice_allocate(1, sizeof(*firstHandle));
    if (!firstHandle) {
        return 6000;
    }
    *first = firstHandle;
    firstHandle->type = 11;
    firstHandle->magic = 0xFACE;
    secondHandle = voice_allocate(1, sizeof(*secondHandle));
    if (!secondHandle) {
        return 6000;
    }
    *second = secondHandle;
    secondHandle->type = 11;
    secondHandle->magic = 0xFACE;
    thirdHandle = voice_allocate(1, sizeof(*thirdHandle));
    if (!thirdHandle) {
        return 6000;
    }
    *third = thirdHandle;
    thirdHandle->type = 11;
    thirdHandle->magic = 0xFACE;
    if (voice_vu_mode == 3) {
        /* Mode 3 needs two extra 4 KiB areas per decoder. */
        firstHandle->work = voice_allocate(4096, 1);
        if (!firstHandle->work) {
            return 6000;
        }
        firstHandle->scratch = voice_allocate(4096, 1);
        if (!firstHandle->scratch) {
            return 6000;
        }
        secondHandle->work = voice_allocate(4096, 1);
        if (!secondHandle->work) {
            return 6000;
        }
        secondHandle->scratch = voice_allocate(4096, 1);
        if (!secondHandle->scratch) {
            return 6000;
        }
        thirdHandle->work = voice_allocate(4096, 1);
        if (!thirdHandle->work) {
            return 6000;
        }
        thirdHandle->scratch = voice_allocate(4096, 1);
        if (!thirdHandle->scratch) {
            return 6000;
        }
    }
    if (voice_create_synths(&firstHandle->state, &secondHandle->state, &thirdHandle->state)) {
        voice_destroy_decoders(first, second, third);
        return 6000;
    }
    voice_handle_count++;
    return 0;
}
/* localdecomp:end voice_create_decoders */

extern void (*voice_release)(void *);

extern s32 voice_release_synths(VoiceSynth **, VoiceSynth **, VoiceSynth **);

/* localdecomp:start voice_destroy_decoders */
/* voice_destroy_decoders: Validate first, second and third and release their synthesizers and
 * buffers. Return 0 or a handle error. The slots retain their old addresses. */
s32 voice_destroy_decoders(DecoderHandle **first, DecoderHandle **second, DecoderHandle **third)
{
    DecoderHandle *firstHandle;
    DecoderHandle *secondHandle;
    DecoderHandle *thirdHandle;

    if (!first || !second || !third) {
        return 6170;
    }
    if (!*first || (*first)->magic != 0xFACE) {
        return 6100;
    }
    if ((*first)->type != 11) {
        return 6115;
    }
    if (!*second || (*second)->magic != 0xFACE) {
        return 6100;
    }
    /* PAL checks the third type here, before testing that handle for null. */
    if ((*third)->type != 11) {
        return 6115;
    }
    if (!*third || (*third)->magic != 0xFACE) {
        return 6100;
    }
    voice_handle_count--;
    firstHandle = *first;
    secondHandle = *second;
    thirdHandle = *third;
    firstHandle->magic = 0;
    secondHandle->magic = 0;
    thirdHandle->magic = 0;
    voice_release_synths(&firstHandle->state, &secondHandle->state, &thirdHandle->state);
    if (firstHandle->work) {
        voice_release(firstHandle->work);
        firstHandle->work = 0;
    }
    if (firstHandle->scratch) {
        voice_release(firstHandle->scratch);
        firstHandle->scratch = 0;
    }
    if (secondHandle->work) {
        voice_release(secondHandle->work);
        secondHandle->work = 0;
    }
    if (secondHandle->scratch) {
        voice_release(secondHandle->scratch);
        secondHandle->scratch = 0;
    }
    if (thirdHandle->work) {
        voice_release(thirdHandle->work);
        thirdHandle->work = 0;
    }
    if (thirdHandle->scratch) {
        voice_release(thirdHandle->scratch);
        thirdHandle->scratch = 0;
    }
    if (firstHandle) {
        voice_release(firstHandle);
    }
    if (secondHandle) {
        voice_release(secondHandle);
    }
    if (thirdHandle) {
        voice_release(thirdHandle);
    }
    return 0;
}
/* localdecomp:end voice_destroy_decoders */

/* localdecomp:start voice_get_synth_byte */
/* voice_get_synth_byte: Copy the byte at offset 0x5C in handle's synthesis state to out for the
 * mixer. Return 0. */
s32 voice_get_synth_byte(DecoderHandle *handle, u8 *out) {
    *out = ((u8 *)handle->state)[0x5C];
    return 0;
}
/* localdecomp:end voice_get_synth_byte */

LINKER_REMNANT("asm/mp_core/remnants", func_0018E620);
