#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/render/iop_dma_send.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void audio_decoder_send_pcm(s32 *);
extern s32 iop_dma_send();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B0A60 */
extern void flush_cache_syscall(s32);
extern s32 sif_set_dma_syscall(s32 *, s32);
/* Flushes the data cache and queues a DMA transfer of `length` bytes to IOP address `dst`,
   retrying until it is accepted. Returns the length, or 0 if it was not positive. The first
   argument is unused. */
s32 iop_dma_send(s32 unused, s32 dst, s32 src, s32 length) {
    s32 transfer[4];
    s32 transfer_id;
    if (length <= 0) return 0;
    flush_cache_syscall(0);
    transfer[0] = src; transfer[1] = dst; transfer[2] = length; transfer[3] = 0;
    do { transfer_id = sif_set_dma_syscall(transfer, 1); } while (transfer_id == 0);
    return length;
}
/* localdecomp:end func_003B0A60 */

/* localdecomp:start func_003B0AE0 */
extern void flush_cache_syscall_short();
extern s32 sif_set_dma_syscall_short();
extern s32 sif_dma_status_syscall();
extern s32 snd_send_sync_command_5a();
/* Copies `size` bytes into the decoder's IOP buffer, waits for the DMA to finish, then calls
   `snd_send_sync_command_5a` to pass them on to offset spu_offset (probably in sound memory). */
void audio_decoder_send_block(u8 *dec, s32 src, s32 size, s32 spu_offset) {
    s32 transfer[4];
    s32 transfer_id;
    flush_cache_syscall_short(0);
    transfer[0] = src;
    transfer[1] = *(s32 *)(dec + 0x48);
    transfer[2] = size;
    transfer[3] = 0;
    do {
        transfer_id = sif_set_dma_syscall_short(transfer, 1);
    } while (transfer_id == 0);
    do {
    } while (sif_dma_status_syscall(transfer_id) >= 0);
    snd_send_sync_command_5a(size, spu_offset);
}
/* localdecomp:end func_003B0AE0 */

/* localdecomp:start func_003B0B80 */
typedef struct { s32 x0; u8 p4[0x30]; s32 x34; s32 x38; s32 x3C; s32 x40; s32 x44; s32 x48; s32 x4C; s32 x50; s32 x54; s32 x58; } AudioDecPcmView;
extern u32 snd_send_sync_command_40();
/* Mode 2 refill: finds the free space in the IOP ring buffer (all that is left to fill before
   playback, else what the play position has freed) and copies buffered sound into it once at
   least 0x400 bytes fit. */
void audio_decoder_send_pcm(s32 *dec) {
    AudioDecPcmView *ring = (AudioDecPcmView *)dec;
    s32 dst0, dst0_len, dst1, dst1_len;
    s32 sent = 0;
    s32 buffer, src0;
    s32 buffered, whole_bytes, read_pos, src0_len, src1_len;
    s32 play_pos;
    switch (ring->x0) {
    case 1:
        dst0 = ring->x48 + ring->x50 % ring->x4C;
        dst0_len = ring->x4C - ring->x50;
        dst1 = 0;
        dst1_len = 0;
        break;
    case 2:
        play_pos = snd_send_sync_command_40() & 0xFFFFFF;
        audio_decoder_free_spans(&dst0, &dst0_len, &dst1, &dst1_len, ring, play_pos - ring->x48);
        break;
    case 3:
        return;
    }
    buffered = ring->x3C;
    whole_bytes = buffered / 1024 * 1024;
    read_pos = (ring->x38 - buffered + ring->x40) % ring->x40;
    src0_len = ring->x40 - read_pos;
    if (whole_bytes < src0_len) src0_len = whole_bytes;
    src1_len = whole_bytes - src0_len;
    buffer = ring->x34;
    src0 = buffer + read_pos;
    if (dst0_len + dst1_len >= 0x400 && src0_len + src1_len >= 0x400) {
        sent = audio_copy_spans(ring, dst0, dst0_len, dst1, dst1_len, src0, src0_len, buffer, src1_len);
    }
    ring->x3C -= sent;
    ring->x50 += sent;
    ring->x58 = (ring->x58 + sent) % ring->x4C;
}
/* localdecomp:end func_003B0B80 */
