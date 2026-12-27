#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"

/* localdecomp:start func_L39_00605998 */
void audio_decoder_send_us(s32);
extern s32 D_L39_0024CD10_00605998[];

/* Calls `audio_decoder_send_us` with the first entry of the table D_L39_0024CD10_00605998. */
void movie_audio_send_mp_us(void) {
    audio_decoder_send_us(D_L39_0024CD10_00605998[0]);
}
/* localdecomp:end func_L39_00605998 */
