#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/movie/movie_yield.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void movie_yield(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003AFD88 */
// Declare the external game function target matching address 0x0011ECD0
extern void rotate_thread_ready_queue_syscall(s32 parameter);

// Signature must be void to eliminate the implicit return zero instruction (0x102d)
/* Calls `rotate_thread_ready_queue_syscall` with 1; the movie loops do this between steps, probably to let other
   threads run. */
void movie_yield(void) {
    // Calling this function with 1 triggers the 'li $a0, 1' optimization pass, 
    // which naturally slides directly into the jal branch delay slot at offset c:
    rotate_thread_ready_queue_syscall(1);
}
/* localdecomp:end func_003AFD88 */

/* localdecomp:start func_003AFDA8 */
extern s32 audio_decoder_is_preloaded();
extern s32 movie_audio_decoder[];

/* Calls `audio_decoder_is_preloaded` on the movie's audio decoder, which reports whether enough audio is
   preloaded. */
void movie_audio_is_ready(void) {
    audio_decoder_is_preloaded(movie_audio_decoder[0]);
}
/* localdecomp:end func_003AFDA8 */
