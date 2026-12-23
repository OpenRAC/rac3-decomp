#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/movie/movie_play_loop.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3AFC48.c's earlier functions */
extern s32 movie_vo_buf;
extern s32 movie_video_dec;
extern s32 movie_audio_dec;
extern s32 movie_play_flags;
extern s32 movie_playback_loop();

typedef struct { u8 p0[0x1A0]; s32 f1A0; s32 f1A4; } MoviePadButtons;
extern MoviePadButtons *hero_pad;
extern s32 movie_play_flags;
extern volatile s32 movie_vblank_count;
extern s32 movie_vo_buf;
extern s32 movie_video_dec;
extern s32 movie_audio_dec;
extern void update_all_pads(void);
extern void audio_decoder_start();
extern void video_dec_abort(void *);
extern s32 read_buf_begin_put(u8 *, void **);
extern s32 movie_file_read();
extern void read_buffer_end_put(u8 *, s32);
extern s32 read_buf_begin_get(u8 *, u8 **);
extern s32 func_00139A70(void *, u8 *, s32, u8 *, s32);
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
/* localdecomp:start func_003AFE10 */
/* from rac3-uya-decomp's func_003AFC70 (the NTSC-U twin) */
extern void movie_yield(void);
/* The movie playback loop: reads the stream from disc into the read ring, demuxes it into the
   video and audio decoders, starts the sound and then the picture once enough is buffered, and
   lets a button press abort playback. Waits for the video decoder to flush before stopping.
   Returns 1 if the player skipped the movie. */
s32 movie_playback_loop(void *mpeg, u8 *read_ring, s32 *stream_file) {
    void *read_ptr;
    u8 *demux_ptr;
    s32 skipped;
    s32 audio_started;
    s32 bytes_to_demux;
    s32 bytes_to_read;
    s32 can_skip;
    s32 display_started;
    s32 skip_pressed;
    s32 free_bytes;
    s32 buffered_bytes;
    s32 moved_bytes;

    audio_started = 0;
    can_skip = 0;
    display_started = 0;
    bytes_to_demux = *stream_file;
    skipped = 0;
    bytes_to_read = bytes_to_demux;
    movie_vblank_count = 0;
    while (bytes_to_demux >= 5 && video_dec_get_state(mpeg) != 3) {
        update_all_pads();
        skip_pressed = 0;
        if (hero_pad->f1A0 == 0 && audio_started && display_started) can_skip = 1;
        if (can_skip && !(movie_play_flags & 0x80)) {
            s32 state_bits = movie_play_flags & ~0xC0;
            if (state_bits != 2) {
                if (state_bits == 0 && hero_pad->f1A0 != 0 && hero_pad->f1A4 == 0) skip_pressed = 1;
                else if (hero_pad->f1A4 & 0x800) skip_pressed = 1;
            }
        }
        if (!audio_started && movie_vblank_count >= 10) {
            audio_started = 1;
            audio_decoder_start(movie_audio_dec);
        }
        if (skip_pressed && !skipped) {
            skipped = 1;
            video_dec_abort((void *)movie_video_dec);
        }
        if (!audio_started && movie_vblank_count >= 10) {
            audio_started = 1;
            audio_decoder_start(movie_audio_dec);
        }
        free_bytes = read_buf_begin_put(read_ring, &read_ptr);
        if (bytes_to_read > 0 && free_bytes > 0xFFFF) {
            moved_bytes = movie_file_read(stream_file, read_ptr, 0x10000);
            bytes_to_read -= moved_bytes;
            read_buffer_end_put(read_ring, moved_bytes);
        }
        movie_yield();
        if (!audio_started && movie_vblank_count >= 10) {
            audio_started = 1;
            audio_decoder_start(movie_audio_dec);
        }
        buffered_bytes = read_buf_begin_get(read_ring, &demux_ptr);
        if (buffered_bytes > 0) {
            moved_bytes = func_00139A70(mpeg, demux_ptr, buffered_bytes, read_ring, *(s32 *)(read_ring + 0x50008));
            bytes_to_demux -= moved_bytes;
            read_buf_end_get(read_ring, moved_bytes);
        }
        movie_audio_update();
        if (!audio_started && movie_vblank_count >= 10) {
            audio_started = 1;
            audio_decoder_start(movie_audio_dec);
        }
        if (!display_started && vo_buf_is_full((void *)movie_vo_buf) && movie_audio_is_ready()) {
            movie_display_start(1);
            display_started = 1;
        }
    }
    while (video_dec_flush(mpeg) == 0) {
        movie_audio_update();
        movie_yield();
    }
    while (video_dec_is_flushed(mpeg) == 0 && video_dec_get_state(mpeg) != 3) {
        movie_audio_update();
        movie_yield();
    }
    movie_display_stop();
    audio_decoder_reset((s32 *)movie_audio_dec);
    return skipped;
}
/* localdecomp:end func_003AFE10 */
