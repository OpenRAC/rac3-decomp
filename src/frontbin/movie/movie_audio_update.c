#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/movie/movie_audio_update.h"
#include "structs/frontbin_records.h"
#include "structs/movie_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void audio_decoder_start();
extern void movie_audio_update(void);
extern s32 audio_decoder_is_preloaded();
extern s32 audio_decoder_destroy();
/* --- end of declarations from other files --- */

extern void audio_decoder_reset(struct AudioDecoderResetRecord2 *);

/* localdecomp:start func_003B0048 */
extern void audio_decoder_send(s32 *);
extern s32 movie_audio_decoder[];

/* Feeds the movie's audio decoder (`audio_decoder_send`). */
void movie_audio_update(void) {
    audio_decoder_send((s32 *)movie_audio_decoder[0]);
}
/* localdecomp:end func_003B0048 */

/* localdecomp:start func_003B0070 */
extern s32 snd_send_sync_command_3b();
/* Initializes an audio decoder over the ring buffer `buffer` of `buffer_size` bytes with stream
   type `stream_type`, which picks the size of the playback buffer it allocates. Returns 0 when
   the allocation fails. */
s32 audio_decoder_init(AudioDec *decoder, s32 buffer, s32 buffer_size, s32 stream_type) {
    s32 remote_buffer;
    decoder->unk_34 = buffer;
    decoder->buffer_size = buffer_size;
    decoder->unk_00 = 0;
    decoder->unk_04 = stream_type;
    decoder->unk_30 = 0;
    decoder->unk_38 = 0;
    decoder->unk_3C = 0;
    decoder->unk_44 = 0;
    decoder->unk_50 = 0;
    decoder->unk_58 = 0;
    decoder->unk_5C = 0;
    if (stream_type == 2) decoder->unk_4C = 0x6000;
    else if (stream_type == 3) decoder->unk_4C = 0x400;
    else decoder->unk_4C = 0xC000;
    remote_buffer = snd_send_sync_command_3b(decoder->unk_4C, 0x1000, 0x400, 0, 2, decoder->unk_04);
    decoder->unk_48 = remote_buffer;
    if (remote_buffer < 0) return 0;
    return 1;
}
/* localdecomp:end func_003B0070 */

/* localdecomp:start func_003B0108 */
extern s32 snd_send_sync_command_3c();
 
/* Releases the audio decoder's resources (`snd_send_sync_command_3c`) and returns 1. */
s32 audio_decoder_destroy(void) {
    snd_send_sync_command_3c();
    return 1;
}
/* localdecomp:end func_003B0108 */

LINKER_REMNANT("asm/remnants", func_003B0128);

/* localdecomp:start func_003B0130 */
extern s32 snd_send_sync_command_3e(s32, s32, s32, s32, s32);
/*
 * Starts playback of the decoder's playback buffer from its current write offset and marks the
 * decoder as playing (state 2). Stream type 3 also passes the two words.
 */
void audio_decoder_start(Type1 *decoder) {
    if (decoder->unk_04 != 3) {
        snd_send_sync_command_3e(decoder->unk_48, (decoder->unk_4C / 1024) * 1024, decoder->unk_48 + decoder->unk_5C, 0, 0);
    } else {
        snd_send_sync_command_3e(decoder->unk_48, (decoder->unk_4C / 1024) * 1024, decoder->unk_5C, decoder->format_arg_a, decoder->format_arg_b);
    }
    decoder->unk_00 = 2;
}
/* localdecomp:end func_003B0130 */

/* localdecomp:start func_003B01D0 */
extern s32 snd_send_sync_command_3d(struct AudioDecoderResetRecord2 *);
/* Stops the audio decoder (`snd_send_sync_command_3d`) and clears its state and counters. */
void audio_decoder_reset(struct AudioDecoderResetRecord2 *decoder) {
    snd_send_sync_command_3d(decoder);
    decoder->unk_00 = 0;
    decoder->unk_30 = 0;
    decoder->unk_38 = 0;
    decoder->unk_3C = 0;
    decoder->unk_44 = 0;
    decoder->unk_50 = 0;
    decoder->unk_58 = 0;
    decoder->unk_5C = 0;
}
/* localdecomp:end func_003B01D0 */

/* localdecomp:start func_003B0218 */
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad8[0x28];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 write_pos;
    /* 0x3C */ s32 buffered;
    /* 0x40 */ s32 capacity;
} AudioDecPutView;
/* Returns where the next audio data can be written, as up to two (address, length) spans. Until
   the 0x28-byte stream header is complete the first span is what is left of the header; after
   that the spans are the free part of the ring buffer. */
void audio_dec_begin_put(AudioDecPutView *decoder, s32 *out_ptr0, s32 *out_size0, s32 *out_ptr1, s32 *out_size1) {
    s32 buffered, write_pos, capacity, free_size;
    if (decoder->unk_00 == 0) {
        if (decoder->unk_04 != 4) {
            *out_ptr0 = (s32)((u8 *)decoder + 8 + decoder->unk_30);
            *out_size0 = 0x28 - decoder->unk_30;
            *out_ptr1 = decoder->unk_34;
            *out_size1 = decoder->capacity;
        } else {
            *out_ptr0 = decoder->unk_34;
            *out_size0 = decoder->capacity;
            *out_ptr1 = 0;
            *out_size1 = 0;
        }
    } else {
        capacity = decoder->capacity;
        buffered = decoder->buffered;
        write_pos = decoder->write_pos;
        free_size = capacity - buffered;
        if (capacity - write_pos >= free_size) {
            *out_ptr0 = decoder->unk_34 + write_pos;
            *out_size0 = free_size;
            *out_ptr1 = 0;
            *out_size1 = 0;
        } else {
            *out_ptr0 = decoder->unk_34 + write_pos;
            *out_size0 = decoder->capacity - decoder->write_pos;
            *out_ptr1 = decoder->unk_34;
            *out_size1 = free_size - (decoder->capacity - decoder->write_pos);
        }
    }
}
/* localdecomp:end func_003B0218 */

/* localdecomp:start func_003B02E8 */
/* Commits `size` bytes written to the spans from `audio_dec_begin_put`: they first complete the
   0x28-byte header, and the rest advances the ring buffer counters. Stream type 3 rounds the
   capacity down to a multiple of 256. */
void audio_decoder_end_put(struct AudioDecoderEndRecord2 *decoder, s32 size) {
    s32 header_left;
    s32 header_bytes;
    s32 header_size;
    s32 new_header_size;
    s32 remaining;

    remaining = size;
    if ((decoder->unk_00) == 0) {
        if ((decoder->unk_04) != 4) {
            header_size = (decoder->header_size);
            header_left = 0x28 - header_size;
            header_bytes = (header_left >= remaining) ? remaining : header_left;
            new_header_size = header_size + header_bytes;
            (decoder->header_size) = new_header_size;
            if (new_header_size >= 0x28) {
                (decoder->unk_00) = 1;
            }
            remaining -= header_bytes;
        } else {
            (decoder->unk_00) = 1;
        }
    }
    if ((decoder->unk_04) == 3) {
        (decoder->unk_40) = ((decoder->unk_40) / 256) * 256;
    }
    (decoder->unk_3C) = (decoder->unk_3C) + remaining;
    (decoder->unk_44) = (decoder->unk_44) + remaining;
    (decoder->unk_38) = ((decoder->unk_38) + remaining) % (decoder->unk_40);
}
/* localdecomp:end func_003B02E8 */

/* localdecomp:start func_003B03A8 */
/* Returns nonzero when the decoder has sent enough data to start playing: a full playback buffer
   for types 2 and 4, 0x1000 bytes for type 3, and always for other types. */
s32 audio_decoder_is_preloaded(struct AudioDecoderIsRecord2 *decoder) {
    switch (decoder->state) {
    case 4:
    case 2:
        return decoder->unk_50 >= decoder->unk_4C;
    case 3:
        return decoder->unk_50 >= 0x1000;
    default:
        return 1;
    }
}
/* localdecomp:end func_003B03A8 */

/* localdecomp:start func_003B0408 */
extern s32 front_movie_audio_send_mode4_empty(void);
extern void audio_decoder_send_pcm(s32 *);
extern void audio_decoder_send_interleaved(s32 *);
/* Sends buffered audio on to playback with the routine for the decoder's stream type; does
   nothing in state 0. */
void audio_decoder_send(s32 *decoder) {
    if (decoder[0] != 0) {
        s32 stream_type = decoder[1];
        if (stream_type == 4) front_movie_audio_send_mode4_empty();
        else if (stream_type == 2) audio_decoder_send_pcm(decoder);
        else if (stream_type == 3) audio_decoder_send_interleaved(decoder);
    }
}
/* localdecomp:end func_003B0408 */

/* localdecomp:start func_003B0470 */
/* Computes where in the decoder's playback buffer new data may go, as up to two (address,
   length) spans, given the play position `play_pos`. Keeps 0x400 bytes clear before the play
   position and rounds the total down to 1024. */
void audio_decoder_free_spans(s32 *out_ptr0, s32 *out_size0, s32 *out_ptr1, s32 *out_size1, struct AudioDecoderFreeRecord2 *decoder, s32 play_pos) {
    s32 buffer_size;
    s32 write_offset;
    s32 free_size;

    buffer_size = (decoder->buffer_size);
    write_offset = (decoder->write_offset);
    free_size = (((play_pos + buffer_size) - write_offset) - 0x400) % buffer_size;
    if ((u32)(play_pos - write_offset) < 0x400U) {
        *out_ptr0 = (decoder->unk_48);
        *out_size0 = 0;
        *out_ptr1 = (decoder->unk_48);
        *out_size1 = 0;
        return;
    }
    free_size = ((free_size / 1024) * 1024);
    if ((buffer_size - write_offset) >= free_size) {
        *out_ptr0 = (decoder->unk_48) + write_offset;
        *out_size0 = free_size;
        *out_ptr1 = 0;
        *out_size1 = 0;
        return;
    }
    *out_ptr0 = (decoder->unk_48) + write_offset;
    *out_size0 = (decoder->buffer_size) - (decoder->write_offset);
    *out_ptr1 = (decoder->unk_48);
    *out_size1 = free_size - ((decoder->buffer_size) - (decoder->write_offset));
}
/* localdecomp:end func_003B0470 */
