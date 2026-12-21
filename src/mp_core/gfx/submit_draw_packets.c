#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void mp_submit_draw_packets(void);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_submit_draw_packets */
/* DMA busy flags (frontbin's D_001D8014): the DMA interrupt handler clears their bits, and
   func_002990F0 spins on them, so the word is volatile. Port of frontbin's func_003A91D0. */
__asm__(".extern mp_packet_pending_mask, 4");
extern volatile s32 mp_packet_pending_mask;
extern s32 mp_peak_packet_bytes;
extern s32 mp_packet_buffer_size;
extern s32 mp_packet_buffer_index;
extern s32 mp_packet_buffer_bases[];
extern u32 *mp_packet_cursor;
extern s32 *mp_sce_dma_get_chan();
extern void mp_sce_dma_send();
extern void func_001264E0(s32);
extern void mp_frame_hook_stub(void);
extern void mp_swap_packet_buffers(void);
extern void mp_wait_for_draw_packets(s32 a);

/* mp_submit_draw_packets: Track peak packet usage, append an END tag and submit the active
   chain. If buffer zero overflows, wait and switch buffers. An overflow in buffer one drops the
   submission. */
void mp_submit_draw_packets(void)
{
    s32 usedBytes;
    s32 pendingMask;
    s32 peakBytes;
    s32 overflow;
    s32 *channel;

    usedBytes = (s32)mp_packet_cursor - mp_packet_buffer_bases[mp_packet_buffer_index];
    pendingMask = mp_packet_pending_mask | 0x1F;
    peakBytes = mp_peak_packet_bytes;
    if (usedBytes >= peakBytes)
        peakBytes = usedBytes;
    mp_packet_pending_mask = pendingMask;
    overflow = mp_packet_buffer_size < usedBytes;
    mp_peak_packet_bytes = peakBytes;
    if (overflow == 0 || mp_packet_buffer_index == 0) {
        /* End the chain with an empty DMA END tag. */
        mp_packet_cursor[0] = 0x70000000;
        mp_packet_cursor[1] = 0;
        mp_packet_cursor[2] = 0;
        mp_packet_cursor[3] = 0;
        channel = mp_sce_dma_get_chan(1);
        *channel |= 0xC0;
        func_001264E0(0);
        mp_sce_dma_send(channel, mp_packet_buffer_bases[mp_packet_buffer_index]);
        if (overflow != 0) {
            mp_wait_for_draw_packets(1);
            mp_swap_packet_buffers();
        }
    } else {
        mp_packet_pending_mask = 0;
        mp_frame_hook_stub();
    }
}
/* localdecomp:end mp_submit_draw_packets */

/* localdecomp:start mp_wait_for_draw_packets */
#include "vu0.h"
__asm__(".extern mp_packet_pending_mask_002990F0, 4");
/* PAL: retail reaches the flag word through $gp (lw $2, -0x489C($gp)), which Ps2EeAs
   only does for a symbol it already knows is small. D_00243B18_002990F0 is the same
   address (0x1D8014) and carries the .extern size hint earlier in this file. */
extern s32 mp_packet_pending_mask_002990F0;
extern void func_00280108(s32);
/* mp_wait_for_draw_packets: Wait while any requested completion bit is still set. The frame
   loop waits for bit zero before reusing a buffer. */
void mp_wait_for_draw_packets(s32 mask) {
    while (mp_packet_pending_mask_002990F0 & mask) {
        func_00280108(0x400);
    }
}
/* localdecomp:end mp_wait_for_draw_packets */

LINKER_REMNANT("asm/mp_core/remnants", func_00299138);
