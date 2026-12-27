#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/shared_audio_records.h"

/* localdecomp:start func_L39_006086F8 */
extern void mp_flush_cache(s32);
extern s32 mp_sif_set_dma(s32 *, s32);

/* Copies size bytes from src in EE memory to iop_dest over the SIF, retrying until the transfer
   is queued. Returns size, or 0 without transferring if size is not positive. */
s32 audio_dec_send_to_iop_mp(void *a0, s32 iop_dest, s32 src, s32 size) {
    s32 transfer[4];
    s32 transfer_id;

    if (size <= 0) {
        return 0;
    }
    mp_flush_cache(0);
    transfer[0] = src;
    transfer[1] = iop_dest;
    transfer[2] = size;
    transfer[3] = 0;
    do {
        transfer_id = mp_sif_set_dma(transfer, 1);
    } while (transfer_id == 0);
    return size;
}
/* localdecomp:end func_L39_006086F8 */

/* localdecomp:start func_L39_00608778 */
extern void mp_flush_cache(s32 a0);
extern s32 mp_sif_set_dma(s32 *a0, s32 a1);
extern s32 mp_sif_dma_status(s32 a0);
extern void sound_update_movie_adpcm(s32 a0, s32 a1);

/* Copies size bytes into the decoder's IOP buffer, waits for the DMA to finish, then has the
   sound driver move them to spu_offset (probably in sound memory). */
void audio_dec_send_block_mp(struct AudioDecSendRecord *dec, u8 *src, s32 size, s32 spu_offset) {
    s32 transfer[4], transfer_id;
    mp_flush_cache(0);
    transfer[0] = (s32)src; transfer[1] = dec->unk_48; transfer[2] = size; transfer[3] = 0;
    do { transfer_id = mp_sif_set_dma(transfer, 1); } while (transfer_id == 0);
    while (mp_sif_dma_status(transfer_id) >= 0) {}
    sound_update_movie_adpcm(size, spu_offset);
}
/* localdecomp:end func_L39_00608778 */

/* localdecomp:start func_L39_00608818 */
extern s32 audio_decoder_free_spans();
extern s32 audio_copy_spans();
typedef struct {
    /* 0x00 */ s32 state;
    /* 0x04 */ u8 unk_04[0x30];
    /* 0x34 */ s32 buffer;
    /* 0x38 */ s32 put_pos;
    /* 0x3C */ s32 buffered;
    /* 0x40 */ s32 buffer_size;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 iop_buffer;
    /* 0x4C */ s32 iop_size;
    /* 0x50 */ s32 iop_sent;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 iop_write_pos;
} Type1;
extern u32 sound_movie_position();

/* from rac4-decomp's func_004EFE28, renamed */
/* Refills the IOP playback ring from the decoder's buffer: before playback starts it fills what
   is left of the ring, during playback what the play position has freed, and does nothing when
   paused (state 3). */
void audio_dec_send_ring_mp(s32 *words) {
    Type1 *dec = (Type1 *)words;
    s32 dst0, dst0_len, dst1, dst1_len;
    s32 sent = 0;
    s32 buffer, src0;
    s32 buffered, whole_bytes, read_pos, src0_len, src1_len;
    s32 play_pos;
    switch (dec->state) {
    case 1:
        dst0 = dec->iop_buffer + dec->iop_sent % dec->iop_size;
        dst0_len = dec->iop_size - dec->iop_sent;
        dst1 = 0;
        dst1_len = 0;
        break;
    case 2:
        play_pos = sound_movie_position() & 0xFFFFFF;
        audio_decoder_free_spans(&dst0, &dst0_len, &dst1, &dst1_len, dec, play_pos - dec->iop_buffer);
        break;
    case 3:
        return;
    }
    buffered = dec->buffered;
    whole_bytes = buffered / 1024 * 1024;
    read_pos = (dec->put_pos - buffered + dec->buffer_size) % dec->buffer_size;
    src0_len = dec->buffer_size - read_pos;
    if (whole_bytes < src0_len) src0_len = whole_bytes;
    src1_len = whole_bytes - src0_len;
    buffer = dec->buffer;
    src0 = buffer + read_pos;
    if (dst0_len + dst1_len >= 0x400 && src0_len + src1_len >= 0x400) {
        sent = audio_copy_spans(dec, dst0, dst0_len, dst1, dst1_len, src0, src0_len, buffer, src1_len);
    }
    dec->buffered -= sent;
    dec->iop_sent += sent;
    dec->iop_write_pos = (dec->iop_write_pos + sent) % dec->iop_size;
}
/* localdecomp:end func_L39_00608818 */

/* localdecomp:start func_L39_006089A0 */
extern u8 audio_dec_block_flags_base_mp[];
extern u8 audio_dec_channel_block_mp[];
extern s32 sound_get_movie_nax(void);
extern void audio_dec_send_block_mp(struct AudioDecSendRecord *obj, u8 *buf, s32 size, s32 off);

/* Multi-channel refill: while the playback ring has 256 free bytes and enough sound is buffered,
   takes 256 bytes for each channel out of the interleaved buffer, sets the loop flags at the
   ends of the 0x1000-byte ring and sends each block to that channel's area. */
void audio_dec_send_channels_mp(void *dec) {
    struct AudioDecSendRecord *words = dec;
    s32 space = 0;
    s32 space_left, channel, copied;
    u8 *src;
    u8 *dst;

    switch (words->object) {
    case 1:
        if (words->unk_3C < 0x1000)
            return;
        space = 0x1000 - words->unk_50;
        break;
    case 2:
        space = (sound_get_movie_nax() - words->unk_60) & 0xFFF;
        break;
    case 3:
        return;
    default:
        break;
    }
    while (space >= 0x100 && words->unk_3C >= words->unk_18 * 256) {
        space_left = space - 0x100;
        for (channel = 0; channel < words->unk_18; channel++) {
            dst = audio_dec_channel_block_mp;
            copied = 0;
            src = (u8 *)words->unk_34 + (words->unk_38 - words->unk_3C + words->unk_40) % words->unk_40;
            src += channel * words->unk_1C;
            do {
                s32 byte_index;
                for (byte_index = 0; byte_index < words->unk_1C; byte_index++) {
                    *dst++ = *src++;
                    copied++;
                }
                src += words->unk_1C * (words->unk_18 - 1);
            } while (copied < 0x100);
            if (words->unk_60 + 0x100 == 0x1000)
                audio_dec_block_flags_base_mp[0x7FF1] = 3;
            if (words->unk_60 == 0) {
                u8 *p = audio_dec_block_flags_base_mp + 0x7F00;
                p[1] = 6;
                p[0x11] = 2;
            }
            audio_dec_send_block_mp(words, audio_dec_channel_block_mp, 0x100, (channel << 12) + words->unk_60);
        }
        space = space_left;
        words->unk_3C -= words->unk_18 * 256;
        words->unk_60 = (words->unk_60 + 0x100) % 0x1000;
        words->unk_50 += 0x100;
    }
}
/* localdecomp:end func_L39_006089A0 */
