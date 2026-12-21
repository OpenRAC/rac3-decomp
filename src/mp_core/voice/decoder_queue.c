#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0019D500(u32 seed);
extern s32 func_0019D510(void);
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern s32 voice_find_free_decoder(void);
extern s32 voice_decoder_idle(s32 decoder);
extern void voice_tick_decoders(void);
/* --- end of declarations from other files --- */

extern u8 voice_packet_counts[];
extern u8 voice_decoder_holds[] __attribute__((section(".sdata")));
/* Linker name of the first of the three decoder state words. */
extern s32 voice_decoder_active;

/* localdecomp:start voice_find_free_decoder */
/* voice_find_free_decoder: Return the first decoder with no queued packets or remaining hold
 * time. Return -1 when all three are occupied. */
s32 voice_find_free_decoder(void)
{
    s32 index;
    s32 decoder = -1;

    for (index = 0; index < 3; index++) {
        if (!voice_packet_counts[index] && !voice_decoder_holds[index]) {
            decoder = index;
            break;
        }
    }
    return decoder;
}
/* localdecomp:end voice_find_free_decoder */

/* localdecomp:start voice_decoder_idle */
/* voice_decoder_idle: Return 1 if decoder has no packets and an active stream's hold time has
 * expired. Return 0 while it still owns its slot. */
s32 voice_decoder_idle(s32 decoder)
{
    if ((&voice_decoder_active)[decoder] == 1) {
        if (!voice_packet_counts[decoder] && !voice_decoder_holds[decoder]) {
            return 1;
        }
        return 0;
    }
    if (!voice_packet_counts[decoder]) {
        return 1;
    }
    return 0;
}
/* localdecomp:end voice_decoder_idle */

/* localdecomp:start voice_tick_decoders */
/* voice_tick_decoders: Decrement the hold counters of empty active queues. Mark each decoder
 * inactive on the next update after its counter reaches zero. */
void voice_tick_decoders(void)
{
    s32 decoder;

    for (decoder = 0; decoder < 3; decoder++) {
        if ((&voice_decoder_active)[decoder] == 1 && voice_packet_counts[decoder] == 0) {
            if (voice_decoder_holds[decoder] == 0) {
                (&voice_decoder_active)[decoder] = 0;
            } else {
                voice_decoder_holds[decoder]--;
            }
        }
    }
}
/* localdecomp:end voice_tick_decoders */

/* srand: Seed the multiplayer random number generator. Both DME startup paths pass a
 * clock-derived seed before drawing a port. Callers expect no result. */
ASM_FUNC("asm/mp_core/handwritten", func_0019D500);
/* rand: Return the next 15-bit random draw. The game scales it by 1/32768 for floating point
 * ranges and takes a remainder for integer ranges. */
ASM_FUNC("asm/mp_core/handwritten", func_0019D510);
