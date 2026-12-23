#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/movie/movie_yield_thread.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void movie_yield(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B0140 */
// Declare the external game function target matching address 0x0011ECD0
extern void rotate_thread_ready_queue_syscall(s32 parameter);

/* Calls `rotate_thread_ready_queue_syscall`(1), probably rotating the ready queue of priority 1 so that other threads
   of the movie player get to run. */
void movie_yield(void) {
    // Calling this function with 1 triggers the 'li $a0, 1' optimization pass, 
    // which naturally slides directly into the jal branch delay slot at offset c:
    rotate_thread_ready_queue_syscall(1);
}
/* localdecomp:end func_003B0140 */

/* localdecomp:start func_003B0160 */
extern s32 audio_decoder_is_preloaded();
extern s32 movie_audio_dec[];

/* Passes the global audio decoder to `audio_decoder_is_preloaded`, which tells whether enough sound has been
   sent to start playback; the result is left as the return value. */
void movie_audio_is_ready(void) {
    audio_decoder_is_preloaded(movie_audio_dec[0]);
}
/* localdecomp:end func_003B0160 */
