#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/movie/movie_audio_send.h"
#include "structs/boot_elf_records.h"
#include "structs/movie_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void audio_decoder_start();
extern void movie_audio_update(void);
extern s32 audio_decoder_is_preloaded();
extern s32 audio_decoder_destroy();
/* --- end of declarations from other files --- */

extern void audio_decoder_reset(struct AudioDecoderResetRecord *);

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
/* Initializes an audio decoder over `buffer` with the given mode and allocates its IOP buffer,
   whose size depends on the mode. Returns 0 if the allocation fails, else 1. */
s32 audio_decoder_init(AudioDec *dec, s32 buffer, s32 buffer_size, s32 mode) {
    s32 iop_address;
    dec->unk_34 = buffer;
    dec->buffer_size = buffer_size;
    dec->unk_00 = 0;
    dec->unk_04 = mode;
    dec->unk_30 = 0;
    dec->unk_38 = 0;
    dec->unk_3C = 0;
    dec->unk_44 = 0;
    dec->unk_50 = 0;
    dec->unk_58 = 0;
    dec->unk_5C = 0;
    if (mode == 2) dec->unk_4C = 0x6000;
    else if (mode == 3) dec->unk_4C = 0x400;
    else dec->unk_4C = 0xC000;
    iop_address = snd_send_sync_command_3b(dec->unk_4C, 0x1000, 0x400, 0, 2, dec->unk_04);
    dec->unk_48 = iop_address;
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
/* Starts sound output from the decoder's IOP buffer and marks the decoder as playing (state 2). */
void audio_decoder_start(Type1 *dec) {
    if (dec->unk_04 != 3) {
        snd_send_sync_command_3e(dec->unk_48, (dec->unk_4C / 1024) * 1024, dec->unk_48 + dec->unk_5C, 0, 0);
    } else {
        snd_send_sync_command_3e(dec->unk_48, (dec->unk_4C / 1024) * 1024, dec->unk_5C, dec->format_arg_a, dec->format_arg_b);
    }
    dec->unk_00 = 2;
}
/* localdecomp:end func_003B04E8 */

/* localdecomp:start func_003B0588 */
extern s32 snd_send_sync_command_3d(struct AudioDecoderResetRecord *);
/* Stops the decoder's sound output and clears its state and buffer counters. */
void audio_decoder_reset(struct AudioDecoderResetRecord *dec) {
    snd_send_sync_command_3d(dec);
    dec->unk_00 = 0;
    dec->unk_30 = 0;
    dec->unk_38 = 0;
    dec->unk_3C = 0;
    dec->unk_44 = 0;
    dec->unk_50 = 0;
    dec->unk_58 = 0;
    dec->unk_5C = 0;
}
/* localdecomp:end func_003B0588 */

/* localdecomp:start func_003B05D0 */
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad8[0x28];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 put_pos;
    /* 0x3C */ s32 buffered;
    /* 0x40 */ s32 size;
} B_3AAC70;
/* Returns, as up to two pointer and length pairs, where the next audio bytes should be written:
   first into the 0x28-byte stream header (except in mode 4), then into the free space of the
   ring buffer. */
void audio_dec_begin_put(B_3AAC70 *dec, s32 *first_ptr, s32 *first_len, s32 *second_ptr, s32 *second_len) {
    s32 buffered, put_pos, size, free_bytes;
    if (dec->unk_00 == 0) {
        if (dec->unk_04 != 4) {
            *first_ptr = (s32)((u8 *)dec + 8 + dec->unk_30);
            *first_len = 0x28 - dec->unk_30;
            *second_ptr = dec->unk_34;
            *second_len = dec->size;
        } else {
            *first_ptr = dec->unk_34;
            *first_len = dec->size;
            *second_ptr = 0;
            *second_len = 0;
        }
    } else {
        size = dec->size;
        buffered = dec->buffered;
        put_pos = dec->put_pos;
        free_bytes = size - buffered;
        if (size - put_pos >= free_bytes) {
            *first_ptr = dec->unk_34 + put_pos;
            *first_len = free_bytes;
            *second_ptr = 0;
            *second_len = 0;
        } else {
            *first_ptr = dec->unk_34 + put_pos;
            *first_len = dec->size - dec->put_pos;
            *second_ptr = dec->unk_34;
            *second_len = free_bytes - (dec->size - dec->put_pos);
        }
    }
}
/* localdecomp:end func_003B05D0 */

/* localdecomp:start func_003B06A0 */
/* Commits `bytes` written after `audio_dec_begin_put`: completes the 0x28-byte header first, then
   advances the ring buffer's put position and counters. In mode 3 the ring size is first rounded
   down to a multiple of 256. */
void audio_decoder_end_put(struct AudioDecoderEndRecord *dec, s32 bytes) {
    s32 header_room;
    s32 header_bytes;
    s32 header_count;
    s32 new_header_count;
    s32 remaining;

    remaining = bytes;
    if ((dec->unk_00) == 0) {
        if ((dec->unk_04) != 4) {
            header_count = (dec->header_count);
            header_room = 0x28 - header_count;
            header_bytes = (header_room >= remaining) ? remaining : header_room;
            new_header_count = header_count + header_bytes;
            (dec->header_count) = new_header_count;
            if (new_header_count >= 0x28) {
                (dec->unk_00) = 1;
            }
            remaining -= header_bytes;
        } else {
            (dec->unk_00) = 1;
        }
    }
    if ((dec->unk_04) == 3) {
        (dec->unk_40) = ((dec->unk_40) / 256) * 256;
    }
    (dec->unk_3C) = (dec->unk_3C) + remaining;
    (dec->unk_44) = (dec->unk_44) + remaining;
    (dec->unk_38) = ((dec->unk_38) + remaining) % (dec->unk_40);
}
/* localdecomp:end func_003B06A0 */

/* localdecomp:start func_003B0760 */
/* Tells whether enough sound has been sent to start playback: a full IOP buffer in modes 2 and
   4, 0x1000 bytes in mode 3, and always in any other mode. */
s32 audio_decoder_is_preloaded(struct AudioDecoderIsRecord *dec) {
    switch (dec->state) {
    case 4:
    case 2:
        return dec->unk_50 >= dec->unk_4C;
    case 3:
        return dec->unk_50 >= 0x1000;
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
void audio_decoder_free_spans(s32 *first_ptr, s32 *first_len, s32 *second_ptr, s32 *second_len, struct AudioDecoderFreeRecord *dec, s32 play_pos) {
    s32 iop_size;
    s32 write_pos;
    s32 free_bytes;

    iop_size = (dec->iop_size);
    write_pos = (dec->write_pos);
    free_bytes = (((play_pos + iop_size) - write_pos) - 0x400) % iop_size;
    if ((u32)(play_pos - write_pos) < 0x400U) {
        *first_ptr = (dec->unk_48);
        *first_len = 0;
        *second_ptr = (dec->unk_48);
        *second_len = 0;
        return;
    }
    free_bytes = ((free_bytes / 1024) * 1024);
    if ((iop_size - write_pos) >= free_bytes) {
        *first_ptr = (dec->unk_48) + write_pos;
        *first_len = free_bytes;
        *second_ptr = 0;
        *second_len = 0;
        return;
    }
    *first_ptr = (dec->unk_48) + write_pos;
    *first_len = (dec->iop_size) - (dec->write_pos);
    *second_ptr = (dec->unk_48);
    *second_len = free_bytes - ((dec->iop_size) - (dec->write_pos));
}
/* localdecomp:end func_003B0828 */
