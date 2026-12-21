#include "common.h"
#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern u32 peer_clock(void);
extern void peer_delay(u32);
extern void peer_free_audio_ring(void *);
extern ChannelSet *peer_allocate_audio_ring(void);
extern void peer_reset_audio_ring(ChannelSet *set);
/* --- end of declarations from other files --- */

#include "cpu.h"

/* localdecomp:start peer_read_counter */
/* peer_read_counter: Read the processor count and synchronize before returning the sample. */
u32 peer_read_counter(void) {
    u32 count = CpuGetCount();
    CpuSyncP();
    return count;
}
/* localdecomp:end peer_read_counter */

extern u32 peer_clock_ticks;
extern u32 peer_clock_base;
extern u32 peer_read_counter(void);

/* localdecomp:start peer_clock */
/* peer_clock: Return a nonzero tick count for peer timeouts. Accumulate one tick for every
 * 0x48000 counts. */
u32 peer_clock(void) {
    u32 now = peer_read_counter();
    s32 elapsed;
    u32 periods;

    if (peer_clock_ticks == 1 && peer_clock_base == 0) {
        peer_clock_base = now;
    }
    elapsed = now - peer_clock_base;
    if (elapsed > 0x47FFF) {
        periods = (u32)elapsed / 0x48000;
        peer_clock_ticks += periods;
        peer_clock_base += periods * 0x48000;
    /* After a backwards step, use the unsigned interval and rebase the counter. */
    } else if (elapsed < 0) {
        peer_clock_ticks += (u32)elapsed / 0x48000;
        peer_clock_base = now;
    }
    return peer_clock_ticks ? peer_clock_ticks : 1;
}
/* localdecomp:end peer_clock */

extern void func_00127068(s32);

/* localdecomp:start peer_delay_alarm */
/* peer_delay_alarm: Wake threadId when the peer connection polling delay expires. alarm and
 * argument are unused. */
void peer_delay_alarm(void *alarm, void *argument, s32 threadId) {
    func_00127068(threadId);
}
/* localdecomp:end peer_delay_alarm */

extern void peer_delay_alarm(void *, void *, s32);
extern s32 func_00126150(void);
extern s32 func_00125FE0(u32, void (*)(void *, void *, s32), s32);
extern void func_00126180(void);

/* localdecomp:start peer_delay */
/* peer_delay: Arm an alarm with the low 16 bits of delay and sleep until the thread is woken. */
void peer_delay(u32 delay) {
    func_00125FE0(delay & 0xFFFF, peer_delay_alarm, func_00126150());
    func_00126180();
}
/* localdecomp:end peer_delay */

extern s32 dme_heap_calloc(void *, unsigned long);

/* localdecomp:start peer_allocate_audio_ring */
/* peer_allocate_audio_ring: Allocate a closed audio queue with 64 empty slots. Return the queue
 * or null. */
ChannelSet *peer_allocate_audio_ring(void) {
    ChannelSet *ring = 0;
    u32 slotIndex;

    dme_heap_calloc(&ring, 0x4010);
    if (ring != 0) {
        ring->field04 = 0;
        ring->state = 1;
        ring->count = 0;
        ring->cursor = 0;
        for (slotIndex = 0; slotIndex < 64; slotIndex++) {
            ring->slots[slotIndex].active = 0;
            ring->slots[slotIndex].size = 0;
        }
    }
    return ring;
}
/* localdecomp:end peer_allocate_audio_ring */

extern s32 dme_heap_free(void *);

/* localdecomp:start peer_free_audio_ring */
/* peer_free_audio_ring: Release the audio ring when its pool is destroyed. */
void peer_free_audio_ring(void *ring) {
    if (ring) {
        dme_heap_free(&ring);
    }
}
/* localdecomp:end peer_free_audio_ring */

/* localdecomp:start peer_reset_audio_ring */
/* peer_reset_audio_ring: Close the recycled ring and clear its slots and counters. */
void peer_reset_audio_ring(ChannelSet *ring) {
    u32 slotIndex;

    ring->state = 1;
    ring->count = 0;
    ring->cursor = 0;
    for (slotIndex = 0; slotIndex < 64; slotIndex++) {
        ring->slots[slotIndex].active = 0;
        ring->slots[slotIndex].size = 0;
    }
}
/* localdecomp:end peer_reset_audio_ring */
