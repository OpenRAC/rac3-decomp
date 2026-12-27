#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/movie/movie_init.h"
#include "structs/globals_movie.h"
#include "structs/pad.h"
#include "structs/movie_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void mask_dma_interrupt_boot(s32);
extern void movie_player_shutdown();
extern void movie_player_init();
/* --- end of declarations from other files --- */

/* declarations of 3AF4B8.c's earlier functions (tools/port_from_us.py) */
typedef s32 (*FN_A9EF0)();
typedef struct {
    /* 0x00 */ FN_A9EF0 a;
    /* 0x04 */ s32 b;
} HudGuiUpdateHook;
typedef struct {
    /* 0x0000 */ u8 pad[0x24DD0];
    /* 0x24DD0 */ void (*cb24DD0)();
    /* 0x24DD4 */ u8 padA[0x14];
    /* 0x24DE8 */ FN_A9EF0 cb24DE8;
    /* 0x24DEC */ u8 padB[4];
    /* 0x24DF0 */ HudGuiUpdateHook e1[4];
    /* 0x24E10 */ HudGuiUpdateHook e2[3];
} HudGuiUpdateView;
typedef s32 (*FN_AA0B8)();
typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ FN_AA0B8 f;
} HudGuiDrawHook;
typedef struct {
    /* 0x0000 */ u8 pad[0x24DCC];
    /* 0x24DCC */ void (*cb24DCC)();
    /* 0x24DD0 */ u8 pad2[0x1C];
    /* 0x24DEC */ FN_AA0B8 cb24DEC;
    /* 0x24DF0 */ HudGuiDrawHook e1[4];
    /* 0x24E10 */ HudGuiDrawHook e2[3];
} HudGuiDrawView;
extern s32 movie_vo_frame_memory;
extern s32 movie_vo_tag_memory;
extern s32 movie_vi_dma_tags;
extern s32 movie_mpeg_work_area;
extern s32 movie_audio_buffer;
extern s32 movie_vi_data;
extern s32 movie_decode_thread_stack;
extern s32 movie_vi_time_stamps;

/* localdecomp:start func_003B0188 */
extern s32 movie_vo_buf_003B0188;
extern s32 movie_read_buffer_003B0188;
extern s32 movie_stream_file_003B0188;
extern s32 movie_video_dec_003B0188;
extern s32 movie_audio_dec_003B0188;
extern s32 movie_decode_thread_id_003B0188;
extern u8 boot_gp[1];
extern void read_buffer_create();
extern void sce_mpeg_init();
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


/* Sets up movie playback: enables the DMA controller, initializes the read ring, MPEG video
   decoder, audio decoder and video output queue, registers the video and audio stream callbacks,
   starts the decode thread, opens the disc stream and installs the vertical blank and GIF DMA
   handlers. */
void movie_player_init(s32 start_sector, s32 size_bytes, s32 audio_channel) {
    MovieThreadParam thread_params;
    s32 result_id;
    *(volatile u32 *)0x1000E000 |= 3;
    *(volatile u32 *)0x1000E010 = 4;
    read_buffer_create(movie_read_buffer_003B0188);
    sce_mpeg_init();
    video_dec_create(movie_video_dec_003B0188, movie_mpeg_work_area, 0xEC800, movie_vi_data, movie_vi_dma_tags, 0x100, movie_vi_time_stamps, 0x200);
    audio_decoder_init(movie_audio_dec_003B0188, movie_audio_buffer, 0xC000, 3);
    video_dec_set_stream(movie_video_dec_003B0188, 0, 0, movie_video_callback, movie_read_buffer_003B0188);
    video_dec_set_stream(movie_video_dec_003B0188, 3, audio_channel, movie_audio_callback, movie_read_buffer_003B0188);
    vo_buf_create(movie_vo_buf_003B0188, (movie_vo_frame_memory & 0xFFFFFFF) | 0x20000000, movie_vo_tag_memory, 2);
    thread_params.unk_04 = video_dec_thread;
    thread_params.unk_0C = 0x4000;
    thread_params.unk_14 = 1;
    thread_params.unk_10 = boot_gp;
    thread_params.unk_20 = 0;
    thread_params.unk_08 = movie_decode_thread_stack;
    result_id = create_thread_syscall(&thread_params);
    movie_decode_thread_id_003B0188 = result_id;
    start_thread_clean_context(result_id, movie_video_dec_003B0188);
    movie_file_open(movie_stream_file_003B0188, start_sector, size_bytes);
    sceGsSyncVCallback(movie_vsync_handler);
    result_id = add_dmac_handler_syscall(2, movie_vblank_handler, 0);
    ((struct MovieVideoDec *)movie_video_dec_003B0188)->dma_handler_id = result_id;
    unmask_dma_interrupt_boot(2);
}
/* localdecomp:end func_003B0188 */

/* localdecomp:start func_003B0360 */
extern void *movie_read_buffer;
extern void *movie_vo_buf;
extern void *movie_decode_thread_id;
extern struct MovieVideoDec *movie_video_dec;
extern void *movie_audio_dec_003B0360;
extern void *movie_stream_file;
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
/* Shuts movie playback down: deletes the read ring, output queue, decode thread, DMA handler,
   vertical blank callback, video decoder, audio decoder and disc stream, then disables the DMA
   release bit in D_CTRL. */
void movie_player_shutdown(void) {
    ((void (*)(void *))read_buffer_delete)(movie_read_buffer);
    ((void (*)(void *))vo_buf_delete)(movie_vo_buf);
    terminate_thread_syscall(movie_decode_thread_id);
    delete_thread_syscall(movie_decode_thread_id);
    ((s32 (*)(s32))mask_dma_interrupt_boot)(2);  /* s32 return matters: keeps $v0 live */
    remove_dmac_handler_syscall(2, movie_video_dec->dma_handler_id);
    sceGsSyncVCallback(game_vsync_callback);
    ((void (*)(void *))video_dec_delete)(movie_video_dec);
    ((void (*)(void *))audio_decoder_destroy)(movie_audio_dec_003B0360);
    ((void (*)(void *))movie_file_close)(movie_stream_file);
    *(u32 *)0x1000E000 &= ~2;
}
/* localdecomp:end func_003B0360 */
