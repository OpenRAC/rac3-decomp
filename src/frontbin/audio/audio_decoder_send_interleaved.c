#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/audio/audio_decoder_send_interleaved.h"
#include "structs/audio_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3B0048.c's earlier functions */
extern void audio_decoder_send_interleaved(s32 *);
extern void audio_decoder_send_block(u8 *o, s32 a, s32 b, s32 c);

extern s32 snd_send_sync_command_5b();
typedef struct {
    /* 0x0000 */ u8 pad[0x7F00];
    /* 0x7F00 */ u8 buf[0x100];
} AudioStagingArea;
extern u8 movie_audio_staging[];
/* localdecomp:start func_003B0950 */
extern void audio_decoder_send_block(u8 *, s32, s32, s32);
extern AudioStagingArea D_00226420;
/* Sends buffered audio for stream type 3, whose channels are interleaved: gathers 0x100 bytes
   per channel into a staging buffer, sets flag bytes at the start and end of each 0x1000-byte
   loop (probably sound processor loop flags) and sends the block. */
void audio_decoder_send_interleaved(s32 *decoder_ptr) {
    AudioDecInterleavedView *decoder = (AudioDecInterleavedView *)decoder_ptr;
    s32 pending = 0;
    s32 channel, byte_index, gathered;
    u8 *source, *dest;
    switch (decoder->state) {
    case 1:
        if (decoder->unk_3C < 0x1000) return;
        pending = 0x1000 - decoder->unk_50;
        break;
    case 2:
        pending = (snd_send_sync_command_5b() - decoder->unk_60) & 0xFFF;
        break;
    case 3:
        return;
    }
    while (pending >= 0x100 && decoder->unk_3C >= decoder->unk_18 << 8) {
        s32 pending_after = pending - 0x100;
        for (channel = 0; channel < decoder->unk_18; channel++) {
            AudioStagingArea *staging = &D_00226420;
            u8 *block = staging->buf;
            dest = &movie_audio_staging[0];
            gathered = 0;
            source = (u8 *)decoder->unk_34 + (decoder->unk_38 - decoder->unk_3C + decoder->unk_40) % decoder->unk_40;
            source += channel * decoder->unk_1C;
            do {
                for (byte_index = 0; byte_index < decoder->unk_1C; byte_index++) {
                    *dest++ = *source++;
                    gathered++;
                }
                source += decoder->unk_1C * (decoder->unk_18 - 1);
            } while (gathered < 0x100);
            if (decoder->unk_60 + 0x100 == 0x1000) staging->buf[0xF1] = 3;
            if (decoder->unk_60 == 0) {
                block[1] = 6;
                block[0x11] = 2;
            }
            audio_decoder_send_block((u8 *)decoder, (s32)&movie_audio_staging[0], 0x100, (channel << 12) + decoder->unk_60);
        }
        decoder->unk_60 = (decoder->unk_60 + 0x100) % 0x1000;
        decoder->unk_3C -= decoder->unk_18 << 8;
        decoder->unk_50 += 0x100;
        pending = pending_after;
    }
}
/* localdecomp:end func_003B0950 */
