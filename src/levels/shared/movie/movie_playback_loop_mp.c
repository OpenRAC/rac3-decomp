#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/movie/movie_playback_loop_mp.h"
#include "structs/pad.h"
#include "structs/movie_types.h"

/* localdecomp:start func_L39_00607AA8 */
extern struct Pad *mp_active_pad;
__asm__(".extern D_L39_00241164, 16");
/* counter written by the handwritten interrupt handler `movie_vblank_handler_mp` */
extern volatile s32 movie_fields_sent_count_mp;
__asm__(".extern D_L39_0024CC24, 16");
extern s32 movie_video_decoder;
__asm__(".extern D_L39_0024CC0C, 16");
extern void *movie_audio_decoder;
__asm__(".extern D_L39_0024CC10, 16");
extern s32 D_L39_00240468_sda;
extern void *D_L39_0024CC10_sda;
extern s32 D_L39_0024CBE0_sda;
extern void pads_update_all(void);
extern void audio_dec_start_mp(void *);
extern void video_dec_abort(s32);
extern s32 read_buf_begin_put(char *, s32 *);
extern s32 movie_file_read_mp(s32 *, s32, s32);
extern void read_buffer_end_put(char *, s32);
extern void movie_yield_thread_mp(void);
extern s32 read_buf_begin_get(char *, s32 *);
extern s32 mpeg_demux_pss_ring(s32, s32, s32, char *, s32);
extern void read_buf_end_get(char *, s32);
extern void level_movie_audio_send(void);
extern s32 vo_buf_is_full(s32);
extern s32 movie_audio_decoder_tick(void);
extern void movie_display_start_mp(s32);
extern s32 video_dec_get_state(s32);
extern s32 video_dec_flush(s32);
extern s32 video_dec_is_flushed_mp(s32);
extern void movie_display_stop(void);
extern void audio_dec_reset_mp(void *);

/* Movie playback loop: reads the file into the read buffer, demultiplexes it to the video and
   audio decoders, starts sound and then picture once enough is buffered and lets a button press
   abort. Waits for the video decoder to flush. Returns 1 if the player skipped the movie. */
s32 movie_playback_loop_mp(s32 video_decoder, char *read_buffer, s32 *movie_file) {
    s32 put_ptr;
    s32 get_ptr;
    s32 skipped;
    MovieReadRingControl *ring_control;
    s32 audio_started = 0;
    s32 can_skip = 0;
    s32 display_started = 0;
    s32 bytes_left;
    s32 bytes_to_read;
    s32 put_space;
    s32 get_size;
    s32 count;

    skipped = 0;
    ring_control = &((MovieReadRing *)read_buffer)->control;
    bytes_left = *movie_file;
    bytes_to_read = bytes_left;
    movie_fields_sent_count_mp = 0;
    while (bytes_left >= 5 && video_dec_get_state(video_decoder) != 3) {
        s32 skip_requested = 0;
        pads_update_all();
        if (mp_active_pad->held == 0 && audio_started != 0 && display_started != 0) {
            can_skip = 1;
        }
        if (can_skip && !(D_L39_00240468_sda & 0x80)) {
            s32 pad_mode = D_L39_00240468_sda & ~0xC0;
            if (pad_mode != 2) {
                if (pad_mode == 0 && mp_active_pad->held != 0 && mp_active_pad->pressed == 0) {
                    skip_requested = 1;
                } else if (mp_active_pad->pressed & 0x800) {
                    skip_requested = 1;
                }
            }
        }
        if (!audio_started && movie_fields_sent_count_mp >= 10) {
            audio_dec_start_mp(D_L39_0024CC10_sda);
            audio_started = 1;
        }
        if (skip_requested && !skipped) {
            skipped = 1;
            video_dec_abort(movie_video_decoder);
        }
        if (!audio_started && movie_fields_sent_count_mp >= 10) {
            audio_dec_start_mp(movie_audio_decoder);
            audio_started = 1;
        }
        put_space = read_buf_begin_put(read_buffer, &put_ptr);
        if (bytes_to_read > 0 && put_space > 0xFFFF) {
            count = movie_file_read_mp(movie_file, put_ptr, 0x10000);
            bytes_to_read -= count;
            read_buffer_end_put(read_buffer, count);
        }
        movie_yield_thread_mp();
        if (!audio_started && movie_fields_sent_count_mp >= 10) {
            audio_dec_start_mp(movie_audio_decoder);
            audio_started = 1;
        }
        get_size = read_buf_begin_get(read_buffer, &get_ptr);
        if (get_size > 0) {
            count = mpeg_demux_pss_ring(video_decoder, get_ptr, get_size, read_buffer, ring_control->size);
            bytes_left -= count;
            read_buf_end_get(read_buffer, count);
        }
        level_movie_audio_send();
        if (!audio_started && movie_fields_sent_count_mp >= 10) {
            audio_dec_start_mp(D_L39_0024CC10_sda);
            audio_started = 1;
        }
        if (!display_started && vo_buf_is_full(D_L39_0024CBE0_sda) && movie_audio_decoder_tick()) {
            movie_display_start_mp(1);
            display_started = 1;
        }
    }
    while (!video_dec_flush(video_decoder)) {
        level_movie_audio_send();
        movie_yield_thread_mp();
    }
    while (!video_dec_is_flushed_mp(video_decoder) && video_dec_get_state(video_decoder) != 3) {
        level_movie_audio_send();
        movie_yield_thread_mp();
    }
    movie_display_stop();
    audio_dec_reset_mp(D_L39_0024CC10_sda);
    return skipped;
}
/* localdecomp:end func_L39_00607AA8 */

/* localdecomp:start func_L39_00607DD8 */
void mp_rotate_thread_ready_queue(s32);

/* Lets other threads of the same priority run; the movie loops call it between steps. */
void movie_yield_thread_mp(void) {
    mp_rotate_thread_ready_queue(1);
}
/* localdecomp:end func_L39_00607DD8 */
