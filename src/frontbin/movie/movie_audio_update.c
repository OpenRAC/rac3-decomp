#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/movie/movie_audio_update.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void audio_decoder_start();
extern void movie_audio_update(void);
extern void audio_decoder_reset(s32 *);
extern s32 audio_decoder_is_preloaded();
extern s32 audio_decoder_destroy();
/* --- end of declarations from other files --- */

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
typedef struct { s32 f0; s32 f4; u8 pad8[0x28]; s32 f30; s32 f34; s32 f38; s32 f3C; s32 f40; s32 f44; s32 f48; s32 f4C; s32 f50; u8 pad54[4]; s32 f58; s32 f5C; } AudioDec;
/* Initializes an audio decoder over the ring buffer `buffer` of `buffer_size` bytes with stream
   type `stream_type`, which picks the size of the playback buffer it allocates. Returns 0 when
   the allocation fails. */
s32 audio_decoder_init(AudioDec *decoder, s32 buffer, s32 buffer_size, s32 stream_type) {
    s32 remote_buffer;
    decoder->f34 = buffer;
    decoder->f40 = buffer_size;
    decoder->f0 = 0;
    decoder->f4 = stream_type;
    decoder->f30 = 0;
    decoder->f38 = 0;
    decoder->f3C = 0;
    decoder->f44 = 0;
    decoder->f50 = 0;
    decoder->f58 = 0;
    decoder->f5C = 0;
    if (stream_type == 2) decoder->f4C = 0x6000;
    else if (stream_type == 3) decoder->f4C = 0x400;
    else decoder->f4C = 0xC000;
    remote_buffer = snd_send_sync_command_3b(decoder->f4C, 0x1000, 0x400, 0, 2, decoder->f4);
    decoder->f48 = remote_buffer;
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
typedef struct { s32 f0, f4; s32 f8, fC, f10; s32 f14, f18; u8 p1C[0x2C]; s32 f48, f4C; u8 p50[0xC]; s32 f5C; } T;
/* Starts playback of the decoder's playback buffer from its current write offset and marks the
   decoder as playing (state 2). Stream type 3 also passes the two words at +0x14 and +0x18. */
void audio_decoder_start(T *decoder) {
    if (decoder->f4 != 3) {
        snd_send_sync_command_3e(decoder->f48, (decoder->f4C / 1024) * 1024, decoder->f48 + decoder->f5C, 0, 0);
    } else {
        snd_send_sync_command_3e(decoder->f48, (decoder->f4C / 1024) * 1024, decoder->f5C, decoder->f14, decoder->f18);
    }
    decoder->f0 = 2;
}
/* localdecomp:end func_003B0130 */

/* localdecomp:start func_003B01D0 */
extern s32 snd_send_sync_command_3d(s32 *);
/* Stops the audio decoder (`snd_send_sync_command_3d`) and clears its state and counters. */
void audio_decoder_reset(s32 *decoder) {
    snd_send_sync_command_3d(decoder);
    decoder[0] = 0;
    decoder[0x30 / 4] = 0;
    decoder[0x38 / 4] = 0;
    decoder[0x3C / 4] = 0;
    decoder[0x44 / 4] = 0;
    decoder[0x50 / 4] = 0;
    decoder[0x58 / 4] = 0;
    decoder[0x5C / 4] = 0;
}
/* localdecomp:end func_003B01D0 */

/* localdecomp:start func_003B0218 */
typedef struct { s32 f0; s32 f4; u8 pad8[0x28]; s32 f30; s32 f34; s32 f38; s32 f3C; s32 f40; } AudioDecPutView;
/* Returns where the next audio data can be written, as up to two (address, length) spans. Until
   the 0x28-byte stream header is complete the first span is what is left of the header; after
   that the spans are the free part of the ring buffer. */
void audio_dec_begin_put(AudioDecPutView *decoder, s32 *out_ptr0, s32 *out_size0, s32 *out_ptr1, s32 *out_size1) {
    s32 buffered, write_pos, capacity, free_size;
    if (decoder->f0 == 0) {
        if (decoder->f4 != 4) {
            *out_ptr0 = (s32)((u8 *)decoder + 8 + decoder->f30);
            *out_size0 = 0x28 - decoder->f30;
            *out_ptr1 = decoder->f34;
            *out_size1 = decoder->f40;
        } else {
            *out_ptr0 = decoder->f34;
            *out_size0 = decoder->f40;
            *out_ptr1 = 0;
            *out_size1 = 0;
        }
    } else {
        capacity = decoder->f40;
        buffered = decoder->f3C;
        write_pos = decoder->f38;
        free_size = capacity - buffered;
        if (capacity - write_pos >= free_size) {
            *out_ptr0 = decoder->f34 + write_pos;
            *out_size0 = free_size;
            *out_ptr1 = 0;
            *out_size1 = 0;
        } else {
            *out_ptr0 = decoder->f34 + write_pos;
            *out_size0 = decoder->f40 - decoder->f38;
            *out_ptr1 = decoder->f34;
            *out_size1 = free_size - (decoder->f40 - decoder->f38);
        }
    }
}
/* localdecomp:end func_003B0218 */

/* localdecomp:start func_003B02E8 */
/* Commits `size` bytes written to the spans from `audio_dec_begin_put`: they first complete the
   0x28-byte header, and the rest advances the ring buffer counters. Stream type 3 rounds the
   capacity down to a multiple of 256. */
void audio_decoder_end_put(void *decoder, s32 size) {
    s32 header_left;
    s32 header_bytes;
    s32 header_size;
    s32 new_header_size;
    s32 remaining;

    remaining = size;
    if ((*(s32 *)((u8 *)decoder + 0)) == 0) {
        if ((*(s32 *)((u8 *)decoder + 4)) != 4) {
            header_size = (*(s32 *)((u8 *)decoder + 0x30));
            header_left = 0x28 - header_size;
            header_bytes = (header_left >= remaining) ? remaining : header_left;
            new_header_size = header_size + header_bytes;
            (*(s32 *)((u8 *)decoder + 0x30)) = new_header_size;
            if (new_header_size >= 0x28) {
                (*(s32 *)((u8 *)decoder + 0)) = 1;
            }
            remaining -= header_bytes;
        } else {
            (*(s32 *)((u8 *)decoder + 0)) = 1;
        }
    }
    if ((*(s32 *)((u8 *)decoder + 4)) == 3) {
        (*(s32 *)((u8 *)decoder + 0x40)) = ((*(s32 *)((u8 *)decoder + 0x40)) / 256) * 256;
    }
    (*(s32 *)((u8 *)decoder + 0x3C)) = (*(s32 *)((u8 *)decoder + 0x3C)) + remaining;
    (*(s32 *)((u8 *)decoder + 0x44)) = (*(s32 *)((u8 *)decoder + 0x44)) + remaining;
    (*(s32 *)((u8 *)decoder + 0x38)) = ((*(s32 *)((u8 *)decoder + 0x38)) + remaining) % (*(s32 *)((u8 *)decoder + 0x40));
}
/* localdecomp:end func_003B02E8 */

/* localdecomp:start func_003B03A8 */
/* Returns nonzero when the decoder has sent enough data to start playing: a full playback buffer
   for types 2 and 4, 0x1000 bytes for type 3, and always for other types. */
s32 audio_decoder_is_preloaded(u8 *decoder) {
    switch (*(s32 *)(decoder + 4)) {
    case 4:
    case 2:
        return *(s32 *)(decoder + 0x50) >= *(s32 *)(decoder + 0x4C);
    case 3:
        return *(s32 *)(decoder + 0x50) >= 0x1000;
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
void audio_decoder_free_spans(s32 *out_ptr0, s32 *out_size0, s32 *out_ptr1, s32 *out_size1, void *decoder, s32 play_pos) {
    s32 buffer_size;
    s32 write_offset;
    s32 free_size;

    buffer_size = (*(s32 *)((u8 *)decoder + 0x4C));
    write_offset = (*(s32 *)((u8 *)decoder + 0x58));
    free_size = (((play_pos + buffer_size) - write_offset) - 0x400) % buffer_size;
    if ((u32)(play_pos - write_offset) < 0x400U) {
        *out_ptr0 = (*(s32 *)((u8 *)decoder + 0x48));
        *out_size0 = 0;
        *out_ptr1 = (*(s32 *)((u8 *)decoder + 0x48));
        *out_size1 = 0;
        return;
    }
    free_size = ((free_size / 1024) * 1024);
    if ((buffer_size - write_offset) >= free_size) {
        *out_ptr0 = (*(s32 *)((u8 *)decoder + 0x48)) + write_offset;
        *out_size0 = free_size;
        *out_ptr1 = 0;
        *out_size1 = 0;
        return;
    }
    *out_ptr0 = (*(s32 *)((u8 *)decoder + 0x48)) + write_offset;
    *out_size0 = (*(s32 *)((u8 *)decoder + 0x4C)) - (*(s32 *)((u8 *)decoder + 0x58));
    *out_ptr1 = (*(s32 *)((u8 *)decoder + 0x48));
    *out_size1 = free_size - ((*(s32 *)((u8 *)decoder + 0x4C)) - (*(s32 *)((u8 *)decoder + 0x58)));
}
/* localdecomp:end func_003B0470 */
