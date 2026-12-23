#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/movie/movie_playback_loop.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3AF2A0.c's earlier functions */
extern s32 movie_vo_buf;
extern s32 movie_video_decoder;
extern s32 movie_audio_decoder;
extern s32 movie_play_flags;
extern s32 movie_playback_loop();

typedef struct { u8 p0[0x1A0]; s32 f1A0; s32 f1A4; } MoviePadButtons;
extern MoviePadButtons *pad_player;
extern s32 movie_play_flags;
extern volatile s32 movie_shown_field_count;
extern s32 movie_vo_buf;
extern s32 movie_video_decoder;
extern s32 movie_audio_decoder;
extern void update_all_pads(void);
extern void audio_decoder_start();
extern void video_dec_abort(void *);
extern s32 read_buf_begin_put(u8 *, void **);
extern s32 movie_file_read();
extern void read_buffer_end_put(u8 *, s32);
extern s32 read_buf_begin_get(u8 *, u8 **);
extern s32 func_139A70(void *, u8 *, s32, u8 *, s32);
extern s32 read_buf_end_get();
extern void movie_audio_update(void);
extern s32 vo_buf_is_full(void *);
extern s32 movie_audio_is_ready(void);
extern void movie_display_start(s32);
extern s32 video_dec_get_state(void *);
extern s32 video_dec_flush();
extern s32 video_dec_is_flushed(void *);
extern void movie_display_stop(void);
extern void audio_decoder_reset(s32 *);
/* localdecomp:start func_003AFA58 */
extern void movie_yield(void);
/* Movie playback loop: feeds file data into the read buffer, demultiplexes it to the video and
   audio decoders and handles the skip button, until the data runs out or the video decoder stops
   (state 3). Audio starts once `movie_shown_field_count` reaches 10. Returns nonzero if the player skipped the
   movie. */
s32 movie_playback_loop(void *video_decoder, u8 *read_buffer, s32 *movie_file) {
    void *put_ptr;
    u8 *get_ptr;
    s32 skipped;
    u8 *bp;
    s32 audio_started;
    s32 bytes_left;
    s32 bytes_to_read;
    s32 can_skip;
    s32 display_started;
    s32 skip_requested;
    s32 put_space;
    s32 get_size;
    s32 count;

    audio_started = 0;
    can_skip = 0;
    display_started = 0;
    bytes_left = *movie_file;
    skipped = 0;
    bp = read_buffer + 0x50000;
    bytes_to_read = bytes_left;
    movie_shown_field_count = 0;
    while (bytes_left >= 5 && video_dec_get_state(video_decoder) != 3) {
        update_all_pads();
        skip_requested = 0;
        if (pad_player->f1A0 == 0 && audio_started && display_started) can_skip = 1;
        if (can_skip && !(movie_play_flags & 0x80)) {
            s32 pad_mode = movie_play_flags & ~0xC0;
            if (pad_mode != 2) {
                if (pad_mode == 0 && pad_player->f1A0 != 0 && pad_player->f1A4 == 0) skip_requested = 1;
                else if (pad_player->f1A4 & 0x800) skip_requested = 1;
            }
        }
        if (!audio_started && movie_shown_field_count >= 10) {
            audio_started = 1;
            audio_decoder_start(movie_audio_decoder);
        }
        if (skip_requested && !skipped) {
            skipped = 1;
            video_dec_abort((void *)movie_video_decoder);
        }
        if (!audio_started && movie_shown_field_count >= 10) {
            audio_started = 1;
            audio_decoder_start(movie_audio_decoder);
        }
        put_space = read_buf_begin_put(read_buffer, &put_ptr);
        if (bytes_to_read > 0 && put_space > 0xFFFF) {
            count = movie_file_read(movie_file, put_ptr, 0x10000);
            bytes_to_read -= count;
            read_buffer_end_put(read_buffer, count);
        }
        movie_yield();
        if (!audio_started && movie_shown_field_count >= 10) {
            audio_started = 1;
            audio_decoder_start(movie_audio_decoder);
        }
        get_size = read_buf_begin_get(read_buffer, &get_ptr);
        if (get_size > 0) {
            count = func_139A70(video_decoder, get_ptr, get_size, read_buffer, *(s32 *)(bp + 8));
            bytes_left -= count;
            read_buf_end_get(read_buffer, count);
        }
        movie_audio_update();
        if (!audio_started && movie_shown_field_count >= 10) {
            audio_started = 1;
            audio_decoder_start(movie_audio_decoder);
        }
        if (!display_started && vo_buf_is_full((void *)movie_vo_buf) && movie_audio_is_ready()) {
            movie_display_start(1);
            display_started = 1;
        }
    }
    while (video_dec_flush(video_decoder) == 0) {
        movie_audio_update();
        movie_yield();
    }
    while (video_dec_is_flushed(video_decoder) == 0 && video_dec_get_state(video_decoder) != 3) {
        movie_audio_update();
        movie_yield();
    }
    movie_display_stop();
    audio_decoder_reset((s32 *)movie_audio_decoder);
    return skipped;
}
/* localdecomp:end func_003AFA58 */
