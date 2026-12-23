#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/movie/movie_player_init_mp.h"

/* localdecomp:start func_L39_00607E20 */
/* from boot_elf's func_003B0188 */
typedef struct { u8 pad[0xB0]; s32 handle; } MovieVideoDecoderMp;
typedef struct {
    s32 f0;
    void (*f4)(void);
    s32 f8;
    s32 fC;
    void *f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 pad[3];
} MovieThreadParamMp;
extern void read_buffer_create(s32);
extern void mpeg_initialize_ipu(void);
extern void video_dec_create_mp(s32, s32, s32, s32, s32, s32, s32, s32);
extern void audio_dec_create_mp(s32, s32, s32, s32);
extern void video_dec_add_stream_callback_mp(s32, s32, s32, void (*)(void), s32);
extern void vo_buf_create(s32, s32, s32, s32);
extern void video_dec_thread(void);
extern s32 mp_create_thread(MovieThreadParamMp *);
extern void thread_start_clean(s32, MovieVideoDecoderMp *);
extern void movie_file_open(s32, s32, s32);
extern void sce_gs_sync_v_callback(s32 *);
extern void movie_vblank_handler_mp(void);
extern s32 mp_add_dmac_handler(s32, void (*)(void), s32);
extern void mp_unmask_dma_interrupt(s32);
extern void movie_video_callback(void);
extern void movie_audio_callback(void);
extern void movie_vblank_handler(void);
extern s32 movie_video_timestamps_mp, movie_video_dma_tags_mp, movie_mpeg_work_area_mp, movie_audio_decoder, movie_audio_buffer_mp;
extern MovieVideoDecoderMp *movie_video_decoder_00607E20;
extern s32 movie_read_buffer_mp, movie_output_frame_data_mp, movie_output_frame_tags_mp, movie_video_output_queue_mp, movie_decode_thread_stack_mp, movie_file_mp;
extern u8 mp_global_pointer[1];
extern s32 movie_video_input_data_mp;
extern s32 movie_decode_thread_id_mp;
/* Sets up movie playback: enables the DMA controller, initializes the read buffer, video
   decoder, audio decoder and frame queue, registers the video and audio stream callbacks, starts
   the decode thread, opens the movie file and installs the vertical blank and GIF DMA handlers. */
void movie_player_init_mp(s32 start_sector, s32 size_bytes, s32 audio_channel) {
    MovieThreadParamMp thread_params;
    s32 thread_id;
    *(volatile u32 *)0x1000E000 |= 3;
    *(volatile u32 *)0x1000E010 = 4;
    read_buffer_create(movie_read_buffer_mp);
    mpeg_initialize_ipu();
    video_dec_create_mp((s32)movie_video_decoder_00607E20, movie_mpeg_work_area_mp, 0xEC800, movie_video_input_data_mp, movie_video_dma_tags_mp, 0x100, movie_video_timestamps_mp, 0x200);
    audio_dec_create_mp(movie_audio_decoder, movie_audio_buffer_mp, 0xC000, 3);
    video_dec_add_stream_callback_mp((s32)movie_video_decoder_00607E20, 0, 0, movie_video_callback, movie_read_buffer_mp);
    video_dec_add_stream_callback_mp((s32)movie_video_decoder_00607E20, 3, audio_channel, movie_audio_callback, movie_read_buffer_mp);
    vo_buf_create(movie_video_output_queue_mp, (movie_output_frame_data_mp & 0xFFFFFFF) | 0x20000000, movie_output_frame_tags_mp, 2);
    thread_params.f4 = video_dec_thread;
    thread_params.fC = 0x4000;
    thread_params.f14 = 1;
    thread_params.f10 = mp_global_pointer;
    thread_params.f20 = 0;
    thread_params.f8 = movie_decode_thread_stack_mp;
    thread_id = mp_create_thread(&thread_params);
    movie_decode_thread_id_mp = thread_id;
    thread_start_clean(thread_id, movie_video_decoder_00607E20);
    movie_file_open(movie_file_mp, start_sector, size_bytes);
    sce_gs_sync_v_callback((s32 *)movie_vblank_handler_mp);
    movie_video_decoder_00607E20->handle = mp_add_dmac_handler(2, movie_vblank_handler, 0);
    mp_unmask_dma_interrupt(2);
}
/* localdecomp:end func_L39_00607E20 */

/* localdecomp:start func_L39_00607FF8 */
typedef struct { u8 pad[0xB0]; s32 handle; } S_00607FF8;
extern void vendor_special_step_empty(s32);
extern void func_L01_004CE7E8_00607FF8(s32);
extern void mp_terminate_thread(s32);
extern void mp_delete_thread(s32);
extern s32 mp_mask_dma_interrupt(s32);
extern void mp_remove_dmac_handler(s32, s32);
extern void sce_gs_sync_v_callback(s32 *);
extern void video_dec_delete_mp(s32);
extern void audio_dec_delete_mp(s32);
extern void movie_file_close_mp(s32);
extern s32 movie_read_buffer_mp;
extern s32 movie_video_output_queue_mp;
extern s32 movie_decode_thread_id_mp;
extern S_00607FF8 *movie_video_decoder;
extern s32 movie_audio_decoder;
extern s32 movie_file_mp;
extern s32 mp_game_vsync_callback[];
/* Shuts movie playback down: deletes the read buffer, frame queue, decode thread, interrupt
   handlers, video and audio decoders and movie file, then disables the DMA controller's enable
   bit set by the setup. */
void movie_player_shutdown_mp(void) {
    vendor_special_step_empty(movie_read_buffer_mp);
    func_L01_004CE7E8_00607FF8(movie_video_output_queue_mp);
    mp_terminate_thread(movie_decode_thread_id_mp);
    mp_delete_thread(movie_decode_thread_id_mp);
    mp_mask_dma_interrupt(2);
    mp_remove_dmac_handler(2, movie_video_decoder->handle);
    sce_gs_sync_v_callback(mp_game_vsync_callback);
    video_dec_delete_mp((s32)movie_video_decoder);
    audio_dec_delete_mp(movie_audio_decoder);
    movie_file_close_mp(movie_file_mp);
    *(volatile u32 *)0x1000E000 &= ~2; /* D_CTRL */
}
/* localdecomp:end func_L39_00607FF8 */
