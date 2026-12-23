#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/movie/movie_player_init.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3AF2A0.c's earlier functions */
extern s32 movie_frame_data;
extern s32 movie_frame_tags;
extern s32 movie_vi_dma_tags;
extern s32 movie_mpeg_work;
extern s32 movie_audio_ring;
extern s32 movie_vi_data;
extern s32 movie_decode_thread_stack;
extern s32 movie_time_stamp_queue;
extern void movie_player_shutdown();
extern void movie_player_init();

extern s32 movie_frame_data;
extern s32 movie_frame_tags;
extern s32 movie_vo_buf_003AFDD0;
extern s32 movie_vi_dma_tags;
extern s32 movie_mpeg_work;
extern s32 movie_read_buffer_003AFDD0;
extern s32 movie_audio_ring;
extern s32 movie_vi_data;
extern s32 movie_decode_thread_stack;
extern s32 movie_time_stamp_queue;
extern s32 movie_file_handle_003AFDD0;
extern s32 movie_video_decoder_003AFDD0;
extern s32 movie_audio_decoder_003AFDD0;
extern s32 movie_decode_thread_id_003AFDD0;
extern u8 movie_thread_gp[1];
extern void read_buffer_create();
extern void func_135B50();
extern s32 video_dec_create(s32, s32, s32, s32, s32, s32, s32, s32);
extern void audio_decoder_init();
extern void video_dec_set_stream();
extern void movie_video_callback();
extern void movie_audio_callback();
extern void vo_buf_create();
extern void video_dec_thread();
extern s32 create_thread_syscall();
extern void start_thread_clean_context();
extern void movie_file_open();
extern void sceGsSyncVCallback();
extern void movie_vsync_handler();
extern s32 add_dmac_handler_syscall();
extern void movie_vblank_handler();
extern void unmask_dma_interrupt_boot();
typedef struct { s32 f0; void *f4; s32 f8; s32 fC; void *f10; s32 f14; s32 f18; s32 f1C; s32 f20; s32 pad[3]; } MovieThreadParam;
/* localdecomp:start func_003AFDD0 */
/* from boot_elf's twin func_003B0188 (names through config/frontend_pairs.tsv) */
/* Sets up the movie player: resets the DMA controller, creates the video and audio decoders and
   the output buffer, registers the stream callbacks, starts the decoding thread, opens the movie
   file and installs an interrupt handler for cause 2 (probably vertical blank). */
void movie_player_init(s32 movie_start, s32 movie_size, s32 audio_channel) {
    MovieThreadParam thread_param;
    s32 id;
    *(volatile u32 *)0x1000E000 |= 3;
    *(volatile u32 *)0x1000E010 = 4;
    read_buffer_create(movie_read_buffer_003AFDD0);
    func_135B50();
    video_dec_create(movie_video_decoder_003AFDD0, movie_mpeg_work, 0xEC800, movie_vi_data, movie_vi_dma_tags, 0x100, movie_time_stamp_queue, 0x200);
    audio_decoder_init(movie_audio_decoder_003AFDD0, movie_audio_ring, 0xC000, 3);
    video_dec_set_stream(movie_video_decoder_003AFDD0, 0, 0, movie_video_callback, movie_read_buffer_003AFDD0);
    video_dec_set_stream(movie_video_decoder_003AFDD0, 3, audio_channel, movie_audio_callback, movie_read_buffer_003AFDD0);
    vo_buf_create(movie_vo_buf_003AFDD0, (movie_frame_data & 0xFFFFFFF) | 0x20000000, movie_frame_tags, 2);
    thread_param.f4 = video_dec_thread;
    thread_param.fC = 0x4000;
    thread_param.f14 = 1;
    thread_param.f10 = movie_thread_gp;
    thread_param.f20 = 0;
    thread_param.f8 = movie_decode_thread_stack;
    id = create_thread_syscall(&thread_param);
    movie_decode_thread_id_003AFDD0 = id;
    start_thread_clean_context(id, movie_video_decoder_003AFDD0);
    movie_file_open(movie_file_handle_003AFDD0, movie_start, movie_size);
    sceGsSyncVCallback(movie_vsync_handler);
    id = add_dmac_handler_syscall(2, movie_vblank_handler, 0);
    *(s32 *)(movie_video_decoder_003AFDD0 + 0xB0) = id;
    unmask_dma_interrupt_boot(2);
}
/* localdecomp:end func_003AFDD0 */

typedef struct { u8 pad[0xB0]; s32 wB0; } VideoDecDmaHandler;
extern void *movie_read_buffer;
extern void *movie_vo_buf;
extern void *movie_decode_thread_id;
extern VideoDecDmaHandler *movie_video_decoder;
extern void *movie_audio_decoder_003AFFA8;
extern void *movie_file_handle;
extern u8 game_vsync_callback[];
extern s32 read_buffer_delete();
extern s32 vo_buf_delete();
extern void terminate_thread_syscall(void *);
extern void delete_thread_syscall(void *);
extern void remove_dmac_handler_syscall(s32, s32);
extern void sceGsSyncVCallback(u8 *);
extern s32 video_dec_delete();
extern s32 audio_decoder_destroy();
extern s32 movie_file_close();
/* localdecomp:start func_003AFFA8 */
/* `movie_player_shutdown` (frontbin). From boot_elf's func_003B0360 (its twin) */
/* Log: PAL draft (arrays for the lui globals, literal 0x13D208): 2 diff with the file's flags.
 * Plain declarations of the file: MATCH with --mode S --as ps2as only. In mode N (the file's
 * flags) `game_vsync_callback`'s address is one `la` macro that gcc cannot put in the jal delay slot
 * (19 diff, tried small/sized/.data/.sdata aliases). The lui form of `movie_read_buffer` and the
 * first `movie_video_decoder` comes from Ps2EeAs (late .extern sizes), not from the C. */
extern s32 mask_dma_interrupt_boot(s32);
/* from boot_elf's func_003B0360 */
/* Shuts the movie player down: destroys the decoders, the output buffer and the decoding thread,
   removes the interrupt handler and closes the file. */
void movie_player_shutdown(void) {
    read_buffer_delete(movie_read_buffer);
    vo_buf_delete(movie_vo_buf);
    terminate_thread_syscall(movie_decode_thread_id);
    delete_thread_syscall(movie_decode_thread_id);
    mask_dma_interrupt_boot(2);
    remove_dmac_handler_syscall(2, movie_video_decoder->wB0);
    sceGsSyncVCallback(game_vsync_callback);
    video_dec_delete(movie_video_decoder);
    audio_decoder_destroy(movie_audio_decoder_003AFFA8);
    movie_file_close(movie_file_handle);
    *(volatile u32 *)0x1000E000 &= ~2;
}
/* localdecomp:end func_003AFFA8 */

/* localdecomp:start func_003B0040 */
/* Does nothing. */
s32 movie_error_message_front(void) {
}
/* localdecomp:end func_003B0040 */
