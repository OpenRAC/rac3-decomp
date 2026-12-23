#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/movie/movie_play.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 movie_play(s32, s32, s32 (*)(s32, s32), s32, s32);
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/remnants", func_003AF878);

extern s32 movie_frame_data;
extern s32 movie_frame_tags;
extern s32 movie_vi_dma_tags;
extern s32 movie_mpeg_work;
extern s32 movie_audio_ring;
extern s32 movie_vi_data;
extern s32 movie_decode_thread_stack;
extern s32 movie_time_stamp_queue;
extern s32 movie_vo_buf;
extern s32 movie_read_buffer;
extern s32 movie_file_handle;
extern s32 movie_video_decoder;
extern s32 movie_audio_decoder;
extern s32 movie_upload_packets[];
extern s32 movie_play_flags;
extern void gfx_build_frame_blit();
extern s32 movie_playback_loop();
extern void movie_player_shutdown();
extern void movie_player_init();
/* localdecomp:start func_003AF890 */
extern s32 movie_frame_data;
extern s32 movie_frame_tags;
extern s32 movie_vi_dma_tags;
extern s32 movie_mpeg_work;
/* Plays a movie from start to end: allocates every buffer through `alloc` (size, alignment),
   sets up the player, runs the playback loop and shuts the player down. Returns nonzero if the
   movie was skipped. */
s32 movie_play(s32 movie_start, s32 movie_size, s32 (*alloc)(s32, s32), s32 audio_channel, s32 flag) {
    s32 i;
    s32 *packet_buffer;
    s32 skipped;
    movie_frame_data = alloc(0x1A0000, 0x40);
    packet_buffer = movie_upload_packets;
    movie_frame_tags = alloc(0x4FC80, 0x40);
    movie_vi_dma_tags = alloc(0x1010, 0x40);
    movie_vo_buf = alloc(0x14, 0x40);
    movie_mpeg_work = alloc(0xEC800, 0x40);
    movie_read_buffer = alloc(0x5000C, 0x40);
    movie_audio_ring = alloc(0xC000, 0x40);
    movie_vi_data = alloc(0x80000, 0x40);
    movie_decode_thread_stack = alloc(0x4000, 0x40);
    movie_time_stamp_queue = alloc(0x3000, 0x40);
    movie_file_handle = alloc(0xC, 0x40);
    movie_video_decoder = alloc(0xB8, 0x40);
    movie_audio_decoder = alloc(0x68, 0x40);
    for (i = 1; i >= 0; i--) {
        *packet_buffer++ = alloc(0x4000, 0x80);
    }
    gfx_build_frame_blit(flag != 0, flag != 0);
    movie_player_init(movie_start, movie_size, audio_channel);
    skipped = movie_playback_loop(movie_video_decoder, movie_read_buffer, movie_file_handle);
    movie_player_shutdown();
    movie_play_flags = movie_play_flags & ~0x80;
    return skipped;
}
/* localdecomp:end func_003AF890 */
