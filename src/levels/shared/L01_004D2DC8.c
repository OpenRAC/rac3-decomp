#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/level_01.h"
#include "names/variants/levels/shared/l01_004d2dc8.h"

/* localdecomp:start func_L01_004D2DC8 */
/* NTSC-U level 39 uses its own callee and data address for this wrapper. */
extern s32 func_L01_004D33C8_004D2DC8();
extern s32 movie_audio_decoder[];

/* Passes the word at `movie_audio_decoder`, probably the movie's audio decoder, to func_L01_004D33C8. */
void func_L01_004D2DC8(void) {
    func_L01_004D33C8_004D2DC8(movie_audio_decoder[0]);
}
/* localdecomp:end func_L01_004D2DC8 */
