#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/audio/audio_decoder_send_interleaved.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3B0048.c's earlier functions */
extern void audio_decoder_send_interleaved(s32 *);
extern void audio_decoder_send_block(u8 *o, s32 a, s32 b, s32 c);

typedef struct { s32 x0; u8 p4[0x14]; s32 x18; s32 x1C; u8 p20[0x14]; s32 x34; s32 x38; s32 x3C; s32 x40; u8 p44[0xC]; s32 x50; u8 p54[0xC]; s32 x60; } AudioDecInterleavedView;
extern s32 snd_send_sync_command_5b();
typedef struct { u8 pad[0x7F00]; u8 buf[0x100]; } AudioStagingArea;
extern AudioStagingArea camera_matrix;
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
    switch (decoder->x0) {
    case 1:
        if (decoder->x3C < 0x1000) return;
        pending = 0x1000 - decoder->x50;
        break;
    case 2:
        pending = (snd_send_sync_command_5b() - decoder->x60) & 0xFFF;
        break;
    case 3:
        return;
    }
    while (pending >= 0x100 && decoder->x3C >= decoder->x18 << 8) {
        s32 pending_after = pending - 0x100;
        for (channel = 0; channel < decoder->x18; channel++) {
            AudioStagingArea *staging = &D_00226420;
            u8 *block = staging->buf;
            dest = &movie_audio_staging[0];
            gathered = 0;
            source = (u8 *)decoder->x34 + (decoder->x38 - decoder->x3C + decoder->x40) % decoder->x40;
            source += channel * decoder->x1C;
            do {
                for (byte_index = 0; byte_index < decoder->x1C; byte_index++) {
                    *dest++ = *source++;
                    gathered++;
                }
                source += decoder->x1C * (decoder->x18 - 1);
            } while (gathered < 0x100);
            if (decoder->x60 + 0x100 == 0x1000) staging->buf[0xF1] = 3;
            if (decoder->x60 == 0) {
                block[1] = 6;
                block[0x11] = 2;
            }
            audio_decoder_send_block((u8 *)decoder, (s32)&movie_audio_staging[0], 0x100, (channel << 12) + decoder->x60);
        }
        decoder->x60 = (decoder->x60 + 0x100) % 0x1000;
        decoder->x3C -= decoder->x18 << 8;
        decoder->x50 += 0x100;
        pending = pending_after;
    }
}
/* localdecomp:end func_003B0950 */
