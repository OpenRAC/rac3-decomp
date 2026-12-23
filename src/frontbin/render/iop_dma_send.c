#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/render/iop_dma_send.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void audio_decoder_send_pcm(s32 *);
extern s32 iop_dma_send();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B06A8 */
extern void flush_cache_syscall(s32);
extern s32 sif_set_dma_syscall(s32 *, s32);
/* Queues a DMA transfer of `size` bytes from `source` to `dest` (probably into I/O processor
   memory), retrying until it is accepted. Returns the size, or 0 when it is not positive. */
s32 iop_dma_send(s32 a0, s32 dest, s32 source, s32 size) {
    s32 dma_request[4];
    s32 id;
    if (size <= 0) return 0;
    flush_cache_syscall(0);
    dma_request[0] = source; dma_request[1] = dest; dma_request[2] = size; dma_request[3] = 0;
    do { id = sif_set_dma_syscall(dma_request, 1); } while (id == 0);
    return size;
}
/* localdecomp:end func_003B06A8 */

/* localdecomp:start func_003B0728 */
extern void flush_cache_syscall_short();
extern s32 sif_set_dma_syscall_short();
extern s32 sif_dma_status_syscall();
extern s32 snd_send_sync_command_5a();
/* Transfers `size` bytes from `source` into the decoder's remote buffer at +0x48, waits for the
   DMA to finish, then calls `snd_send_sync_command_5a` with the size and offset `dest_offset` (probably to move
   the block on into sound memory). */
void audio_decoder_send_block(u8 *decoder, s32 source, s32 size, s32 dest_offset) {
    s32 dma_request[4];
    s32 id;
    flush_cache_syscall_short(0);
    dma_request[0] = source;
    dma_request[1] = *(s32 *)(decoder + 0x48);
    dma_request[2] = size;
    dma_request[3] = 0;
    do {
        id = sif_set_dma_syscall_short(dma_request, 1);
    } while (id == 0);
    do {
    } while (sif_dma_status_syscall(id) >= 0);
    snd_send_sync_command_5a(size, dest_offset);
}
/* localdecomp:end func_003B0728 */

/* localdecomp:start func_003B07C8 */
typedef struct { s32 x0; u8 p4[0x30]; s32 x34; s32 x38; s32 x3C; s32 x40; s32 x44; s32 x48; s32 x4C; s32 x50; s32 x54; s32 x58; } AudioDecPcmView;
extern u32 snd_send_sync_command_40();
/* Sends buffered audio to the playback buffer for stream type 2: finds the free spans (all that
   is left while preloading in state 1, from the play position in state 2), copies as much as is
   available and advances the counters. */
void audio_decoder_send_pcm(s32 *decoder_ptr) {
    AudioDecPcmView *decoder = (AudioDecPcmView *)decoder_ptr;
    s32 dest0, dest0_size, dest1, dest1_size;
    s32 copied = 0;
    s32 ring_start, read_ptr;
    s32 buffered, available, read_offset, first_size, second_size;
    s32 play_pos;
    switch (decoder->x0) {
    case 1:
        dest0 = decoder->x48 + decoder->x50 % decoder->x4C;
        dest0_size = decoder->x4C - decoder->x50;
        dest1 = 0;
        dest1_size = 0;
        break;
    case 2:
        play_pos = snd_send_sync_command_40() & 0xFFFFFF;
        audio_decoder_free_spans(&dest0, &dest0_size, &dest1, &dest1_size, decoder, play_pos - decoder->x48);
        break;
    case 3:
        return;
    }
    buffered = decoder->x3C;
    available = buffered / 1024 * 1024;
    read_offset = (decoder->x38 - buffered + decoder->x40) % decoder->x40;
    first_size = decoder->x40 - read_offset;
    if (available < first_size) first_size = available;
    second_size = available - first_size;
    ring_start = decoder->x34;
    read_ptr = ring_start + read_offset;
    if (dest0_size + dest1_size >= 0x400 && first_size + second_size >= 0x400) {
        copied = audio_copy_spans(decoder, dest0, dest0_size, dest1, dest1_size, read_ptr, first_size, ring_start, second_size);
    }
    decoder->x3C -= copied;
    decoder->x50 += copied;
    decoder->x58 = (decoder->x58 + copied) % decoder->x4C;
}
/* localdecomp:end func_003B07C8 */
