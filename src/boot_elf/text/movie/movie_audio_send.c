#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/movie/movie_audio_send.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void audio_decoder_start();
extern void movie_audio_update(void);
extern void audio_decoder_reset(s32 *);
extern s32 audio_decoder_is_preloaded();
extern s32 audio_decoder_destroy();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B0400 */
extern void audio_decoder_send(s32 *);
extern s32 movie_audio_dec[];

/* Sends more of the global audio decoder's buffered sound to the IOP. */
void movie_audio_update(void) {
    audio_decoder_send((s32 *)movie_audio_dec[0]);
}
/* localdecomp:end func_003B0400 */

/* localdecomp:start func_003B0428 */
extern s32 snd_send_sync_command_3b();
typedef struct { s32 f0; s32 f4; u8 pad8[0x28]; s32 f30; s32 f34; s32 f38; s32 f3C; s32 f40; s32 f44; s32 f48; s32 f4C; s32 f50; u8 pad54[4]; s32 f58; s32 f5C; } AudioDec;
/* Initializes an audio decoder over `buffer` with the given mode and allocates its IOP buffer,
   whose size depends on the mode. Returns 0 if the allocation fails, else 1. */
s32 audio_decoder_init(AudioDec *dec, s32 buffer, s32 buffer_size, s32 mode) {
    s32 iop_address;
    dec->f34 = buffer;
    dec->f40 = buffer_size;
    dec->f0 = 0;
    dec->f4 = mode;
    dec->f30 = 0;
    dec->f38 = 0;
    dec->f3C = 0;
    dec->f44 = 0;
    dec->f50 = 0;
    dec->f58 = 0;
    dec->f5C = 0;
    if (mode == 2) dec->f4C = 0x6000;
    else if (mode == 3) dec->f4C = 0x400;
    else dec->f4C = 0xC000;
    iop_address = snd_send_sync_command_3b(dec->f4C, 0x1000, 0x400, 0, 2, dec->f4);
    dec->f48 = iop_address;
    if (iop_address < 0) return 0;
    return 1;
}
/* localdecomp:end func_003B0428 */

/* localdecomp:start func_003B04C0 */
extern s32 snd_send_sync_command_3c();
 
/* Releases the audio decoder's resources through `snd_send_sync_command_3c` and returns 1. */
s32 audio_decoder_destroy(void) {
    snd_send_sync_command_3c();
    return 1;
}
/* localdecomp:end func_003B04C0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003B04E0);

/* localdecomp:start func_003B04E8 */
extern s32 snd_send_sync_command_3e(s32, s32, s32, s32, s32);
typedef struct { s32 f0, f4; s32 f8, fC, f10; s32 f14, f18; u8 p1C[0x2C]; s32 f48, f4C; u8 p50[0xC]; s32 f5C; } T;
/* Starts sound output from the decoder's IOP buffer and marks the decoder as playing (state 2). */
void audio_decoder_start(T *dec) {
    if (dec->f4 != 3) {
        snd_send_sync_command_3e(dec->f48, (dec->f4C / 1024) * 1024, dec->f48 + dec->f5C, 0, 0);
    } else {
        snd_send_sync_command_3e(dec->f48, (dec->f4C / 1024) * 1024, dec->f5C, dec->f14, dec->f18);
    }
    dec->f0 = 2;
}
/* localdecomp:end func_003B04E8 */

/* localdecomp:start func_003B0588 */
extern s32 snd_send_sync_command_3d(s32 *);
/* Stops the decoder's sound output and clears its state and buffer counters. */
void audio_decoder_reset(s32 *dec) {
    snd_send_sync_command_3d(dec);
    dec[0] = 0;
    dec[0x30 / 4] = 0;
    dec[0x38 / 4] = 0;
    dec[0x3C / 4] = 0;
    dec[0x44 / 4] = 0;
    dec[0x50 / 4] = 0;
    dec[0x58 / 4] = 0;
    dec[0x5C / 4] = 0;
}
/* localdecomp:end func_003B0588 */

/* localdecomp:start func_003B05D0 */
typedef struct { s32 f0; s32 f4; u8 pad8[0x28]; s32 f30; s32 f34; s32 f38; s32 f3C; s32 f40; } B_3AAC70;
/* Returns, as up to two pointer and length pairs, where the next audio bytes should be written:
   first into the 0x28-byte stream header (except in mode 4), then into the free space of the
   ring buffer. */
void audio_dec_begin_put(B_3AAC70 *dec, s32 *first_ptr, s32 *first_len, s32 *second_ptr, s32 *second_len) {
    s32 buffered, put_pos, size, free_bytes;
    if (dec->f0 == 0) {
        if (dec->f4 != 4) {
            *first_ptr = (s32)((u8 *)dec + 8 + dec->f30);
            *first_len = 0x28 - dec->f30;
            *second_ptr = dec->f34;
            *second_len = dec->f40;
        } else {
            *first_ptr = dec->f34;
            *first_len = dec->f40;
            *second_ptr = 0;
            *second_len = 0;
        }
    } else {
        size = dec->f40;
        buffered = dec->f3C;
        put_pos = dec->f38;
        free_bytes = size - buffered;
        if (size - put_pos >= free_bytes) {
            *first_ptr = dec->f34 + put_pos;
            *first_len = free_bytes;
            *second_ptr = 0;
            *second_len = 0;
        } else {
            *first_ptr = dec->f34 + put_pos;
            *first_len = dec->f40 - dec->f38;
            *second_ptr = dec->f34;
            *second_len = free_bytes - (dec->f40 - dec->f38);
        }
    }
}
/* localdecomp:end func_003B05D0 */

/* localdecomp:start func_003B06A0 */
/* Commits `bytes` written after `audio_dec_begin_put`: completes the 0x28-byte header first, then
   advances the ring buffer's put position and counters. In mode 3 the ring size is first rounded
   down to a multiple of 256. */
void audio_decoder_end_put(void *dec, s32 bytes) {
    s32 header_room;
    s32 header_bytes;
    s32 header_count;
    s32 new_header_count;
    s32 remaining;

    remaining = bytes;
    if ((*(s32 *)((u8 *)dec + 0)) == 0) {
        if ((*(s32 *)((u8 *)dec + 4)) != 4) {
            header_count = (*(s32 *)((u8 *)dec + 0x30));
            header_room = 0x28 - header_count;
            header_bytes = (header_room >= remaining) ? remaining : header_room;
            new_header_count = header_count + header_bytes;
            (*(s32 *)((u8 *)dec + 0x30)) = new_header_count;
            if (new_header_count >= 0x28) {
                (*(s32 *)((u8 *)dec + 0)) = 1;
            }
            remaining -= header_bytes;
        } else {
            (*(s32 *)((u8 *)dec + 0)) = 1;
        }
    }
    if ((*(s32 *)((u8 *)dec + 4)) == 3) {
        (*(s32 *)((u8 *)dec + 0x40)) = ((*(s32 *)((u8 *)dec + 0x40)) / 256) * 256;
    }
    (*(s32 *)((u8 *)dec + 0x3C)) = (*(s32 *)((u8 *)dec + 0x3C)) + remaining;
    (*(s32 *)((u8 *)dec + 0x44)) = (*(s32 *)((u8 *)dec + 0x44)) + remaining;
    (*(s32 *)((u8 *)dec + 0x38)) = ((*(s32 *)((u8 *)dec + 0x38)) + remaining) % (*(s32 *)((u8 *)dec + 0x40));
}
/* localdecomp:end func_003B06A0 */

/* localdecomp:start func_003B0760 */
/* Tells whether enough sound has been sent to start playback: a full IOP buffer in modes 2 and
   4, 0x1000 bytes in mode 3, and always in any other mode. */
s32 audio_decoder_is_preloaded(u8 *dec) {
    switch (*(s32 *)(dec + 4)) {
    case 4:
    case 2:
        return *(s32 *)(dec + 0x50) >= *(s32 *)(dec + 0x4C);
    case 3:
        return *(s32 *)(dec + 0x50) >= 0x1000;
    default:
        return 1;
    }
}
/* localdecomp:end func_003B0760 */

/* localdecomp:start func_003B07C0 */
extern s32 front_movie_audio_send_mode4_empty(void);
extern void audio_decoder_send_pcm(s32 *);
extern void audio_decoder_send_interleaved(s32 *);
/* Sends buffered sound onwards with the routine for the decoder's mode (4, 2 or 3), unless the
   decoder is still in state 0. */
void audio_decoder_send(s32 *dec) {
    if (dec[0] != 0) {
        s32 mode = dec[1];
        if (mode == 4) front_movie_audio_send_mode4_empty();
        else if (mode == 2) audio_decoder_send_pcm(dec);
        else if (mode == 3) audio_decoder_send_interleaved(dec);
    }
}
/* localdecomp:end func_003B07C0 */

/* localdecomp:start func_003B0828 */
/* Works out, as up to two pointer and length pairs, how much of the IOP ring buffer can be
   refilled given the current play position, in multiples of 1024 bytes. Nothing is offered while
   the play position is within 0x400 bytes past the write position. */
void audio_decoder_free_spans(s32 *first_ptr, s32 *first_len, s32 *second_ptr, s32 *second_len, void *dec, s32 play_pos) {
    s32 iop_size;
    s32 write_pos;
    s32 free_bytes;

    iop_size = (*(s32 *)((u8 *)dec + 0x4C));
    write_pos = (*(s32 *)((u8 *)dec + 0x58));
    free_bytes = (((play_pos + iop_size) - write_pos) - 0x400) % iop_size;
    if ((u32)(play_pos - write_pos) < 0x400U) {
        *first_ptr = (*(s32 *)((u8 *)dec + 0x48));
        *first_len = 0;
        *second_ptr = (*(s32 *)((u8 *)dec + 0x48));
        *second_len = 0;
        return;
    }
    free_bytes = ((free_bytes / 1024) * 1024);
    if ((iop_size - write_pos) >= free_bytes) {
        *first_ptr = (*(s32 *)((u8 *)dec + 0x48)) + write_pos;
        *first_len = free_bytes;
        *second_ptr = 0;
        *second_len = 0;
        return;
    }
    *first_ptr = (*(s32 *)((u8 *)dec + 0x48)) + write_pos;
    *first_len = (*(s32 *)((u8 *)dec + 0x4C)) - (*(s32 *)((u8 *)dec + 0x58));
    *second_ptr = (*(s32 *)((u8 *)dec + 0x48));
    *second_len = free_bytes - ((*(s32 *)((u8 *)dec + 0x4C)) - (*(s32 *)((u8 *)dec + 0x58)));
}
/* localdecomp:end func_003B0828 */
