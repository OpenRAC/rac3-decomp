#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_movie.h"


/* localdecomp:start func_L39_006058F8 */
extern void func_L01_004BF948_00607FF8(s32);
extern void func_L01_004CE7E8_00607FF8(s32);
extern void mp_terminate_thread_us(s32);
extern void mp_delete_thread_us(s32);
extern s32 mp_mask_dma_interrupt_us(s32);
extern void mp_remove_dmac_handler_us(s32, s32);
extern void sce_gs_sync_v_callback_us(s32 *);
extern void video_dec_delete_mp(s32);
extern void audio_dec_delete_mp_us(s32);
extern void movie_file_close_mp_us(s32);
extern s32 D_L39_0024CCF4;
extern s32 D_L39_0024CCE0;
extern s32 movie_decode_thread_id_mp_us;
extern struct MovieVideoDec *movie_video_dec_mp_us;
extern s32 D_L39_0024CD10_006058F8;
extern s32 movie_stream_file_mp_us;
extern s32 mp_game_vsync_callback_us[];
/* Shuts movie playback down: deletes the read buffer, frame queue, decode thread, interrupt
   handlers, video and audio decoders and movie file, then disables the DMA controller's enable
   bit set by the setup. */
void movie_player_shutdown_mp_us(void) {
    func_L01_004BF948_00607FF8(D_L39_0024CCF4);
    func_L01_004CE7E8_00607FF8(D_L39_0024CCE0);
    mp_terminate_thread_us(movie_decode_thread_id_mp_us);
    mp_delete_thread_us(movie_decode_thread_id_mp_us);
    mp_mask_dma_interrupt_us(2);
    mp_remove_dmac_handler_us(2, movie_video_dec_mp_us->dma_handler_id);
    sce_gs_sync_v_callback_us(mp_game_vsync_callback_us);
    video_dec_delete_mp((s32)movie_video_dec_mp_us);
    audio_dec_delete_mp_us(D_L39_0024CD10_006058F8);
    movie_file_close_mp_us(movie_stream_file_mp_us);
    *(volatile u32 *)0x1000E000 &= ~2; /* D_CTRL */
}
/* localdecomp:end func_L39_006058F8 */
