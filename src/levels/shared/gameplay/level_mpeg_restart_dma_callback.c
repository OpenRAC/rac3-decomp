#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_004D5A50 */
extern s32 level_mpeg_stop_dma_callback();
extern u8 *movie_video_decoder[];

extern void vi_buf_stop_dma(void *);

/* Movie decoder callback: stops the video input ring's DMA (the decoder at `movie_video_decoder`, ring
   at +0x48) and returns 1. */
s32 level_mpeg_stop_dma_callback(void) {
    vi_buf_stop_dma(movie_video_decoder[0] + 0x48);
    return 1;
}
/* localdecomp:end func_L01_004D5A50 */

/* localdecomp:start func_L01_004D5A78 */
extern s32 level_mpeg_restart_dma_callback();
extern u8 *movie_video_decoder[];

extern void vi_buf_restart_dma(void *);

/* Movie decoder callback: restarts the video input ring's DMA (the decoder at `movie_video_decoder`,
   ring at +0x48) and returns 1. */
s32 level_mpeg_restart_dma_callback(void) {
    vi_buf_restart_dma(movie_video_decoder[0] + 0x48);
    return 1;
}
/* localdecomp:end func_L01_004D5A78 */
