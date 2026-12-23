#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/audio/audio_dec_send_channels.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3B0400.c's earlier functions */
extern void audio_decoder_send_interleaved(s32 *);
extern void audio_decoder_send_block(u8 *o, s32 a, s32 b, s32 c);

typedef struct { s32 x0; u8 p4[0x14]; s32 x18; s32 x1C; u8 p20[0x14]; s32 x34; s32 x38; s32 x3C; s32 x40; u8 p44[0xC]; s32 x50; u8 p54[0xC]; s32 x60; } AudioDecInterleavedView;
extern s32 snd_send_sync_command_5b();
typedef struct { u8 pad[0x7F00]; u8 buf[0x100]; } S_2264A0;
extern S_2264A0 D_00226420;
extern u8 audio_dec_channel_block_boot[];
/* localdecomp:start func_003B0D08 */
/* from rac3-uya-decomp's func_003B0B68 */
extern void audio_decoder_send_block(u8 *, s32, s32, s32);
/* Mode 3 refill: while there is room and enough buffered sound, takes 256 bytes for each channel
   out of the interleaved ring, sets the loop flags at the ends of the 0x1000-byte playback ring
   and sends each block to that channel's 0x1000-byte area. */
/* The flag writes reach the buffer at 0x22E3A0 as 0x2264A0 + 0x7F00 in retail. */
void audio_decoder_send_interleaved(s32 *dec_words) {
    AudioDecInterleavedView *dec = (AudioDecInterleavedView *)dec_words;
    s32 space = 0;
    s32 channel, byte_index, copied;
    u8 *src, *dst;
    switch (dec->x0) {
    case 1:
        if (dec->x3C < 0x1000) return;
        space = 0x1000 - dec->x50;
        break;
    case 2:
        space = (snd_send_sync_command_5b() - dec->x60) & 0xFFF;
        break;
    case 3:
        return;
    }
    while (space >= 0x100 && dec->x3C >= dec->x18 << 8) {
        s32 space_left = space - 0x100;
        for (channel = 0; channel < dec->x18; channel++) {
            dst = audio_dec_channel_block_boot;
            copied = 0;
            src = (u8 *)dec->x34 + (dec->x38 - dec->x3C + dec->x40) % dec->x40;
            src += channel * dec->x1C;
            do {
                for (byte_index = 0; byte_index < dec->x1C; byte_index++) {
                    *dst++ = *src++;
                    copied++;
                }
                src += dec->x1C * (dec->x18 - 1);
            } while (copied < 0x100);
            if (dec->x60 + 0x100 == 0x1000) D_00226420.buf[0xF1] = 3;
            if (dec->x60 == 0) {
                u8 *h = D_00226420.buf;
                h[1] = 6;
                h[0x11] = 2;
            }
            audio_decoder_send_block((u8 *)dec, (s32)audio_dec_channel_block_boot, 0x100, (channel << 12) + dec->x60);
        }
        dec->x60 = (dec->x60 + 0x100) % 0x1000;
        dec->x3C -= dec->x18 << 8;
        dec->x50 += 0x100;
        space = space_left;
    }
}
/* localdecomp:end func_003B0D08 */
