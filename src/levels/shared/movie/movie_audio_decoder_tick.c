#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/movie/movie_audio_decoder_tick.h"

/* localdecomp:start func_L01_004D2DC8 */
extern s32 audio_decoder_is_preloaded();
extern s32 movie_audio_decoder[];

/*
 * Passes the word at `movie_audio_decoder`, probably the movie's audio decoder, to
 * func_L01_004D33C8. NTSC-U level 39 uses its own callee and data address for this wrapper.
 */
void movie_audio_decoder_tick(void) {
    audio_decoder_is_preloaded(movie_audio_decoder[0]);
}
/* localdecomp:end func_L01_004D2DC8 */
