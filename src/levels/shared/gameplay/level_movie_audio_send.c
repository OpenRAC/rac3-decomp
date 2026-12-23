#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/level_movie_audio_send.h"

/* localdecomp:start func_L01_004D3060 */
/* Does nothing. */
void func_L01_004D3060(void) {

}
/* localdecomp:end func_L01_004D3060 */

/* localdecomp:start func_L01_004D3068 */
extern s32 audio_decoder_send();
extern s32 movie_audio_decoder[];

/* Feeds the movie's audio decoder (the one at `movie_audio_decoder`), sending its buffered audio on to
   playback. */
void level_movie_audio_send(void) {
    audio_decoder_send(movie_audio_decoder[0]);
}
/* localdecomp:end func_L01_004D3068 */
