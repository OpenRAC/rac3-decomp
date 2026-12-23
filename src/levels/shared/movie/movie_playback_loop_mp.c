#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00607AA8 */
typedef struct { u8 p0[0x1A0]; s32 f1A0; s32 f1A4; } MoviePadStateMp;
typedef struct { u8 p0[8]; s32 f8; } MovieReadRingControlMp;
extern MoviePadStateMp *mp_active_pad;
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
extern void func_L39_005C42A0(void);
extern void audio_dec_start_mp(void *);
extern void func_L39_0060A670(s32);
extern s32 func_L39_00609378(char *, s32 *);
extern s32 movie_file_read_mp(s32 *, s32, s32);
extern void func_L39_006093A8(char *, s32);
extern void movie_yield_thread_mp(void);
extern s32 func_L39_006093E8(char *, s32 *);
extern s32 mpeg_demux_pss_ring(s32, s32, s32, char *, s32);
extern void func_L39_00609428(char *, s32);
extern void func_L39_00608098(void);
extern s32 func_L39_0060ACB8(s32);
extern s32 func_L39_00607DF8(void);
extern void movie_display_start_mp(s32);
extern s32 func_L39_0060A680(s32);
extern s32 func_L39_0060A700(s32);
extern s32 video_dec_is_flushed_mp(s32);
extern void func_L39_00609030(void);
extern void audio_dec_reset_mp(void *);

/* Movie playback loop: reads the file into the read buffer, demultiplexes it to the video and
   audio decoders, starts sound and then picture once enough is buffered and lets a button press
   abort. Waits for the video decoder to flush. Returns 1 if the player skipped the movie. */
s32 movie_playback_loop_mp(s32 video_decoder, char *read_buffer, s32 *movie_file) {
    s32 put_ptr;
    s32 get_ptr;
    s32 skipped;
    MovieReadRingControlMp *ring_control;
    s32 audio_started = 0;
    s32 can_skip = 0;
    s32 display_started = 0;
    s32 bytes_left;
    s32 bytes_to_read;
    s32 put_space;
    s32 get_size;
    s32 count;

    skipped = 0;
    ring_control = (MovieReadRingControlMp *)(read_buffer + 0x50000);
    bytes_left = *movie_file;
    bytes_to_read = bytes_left;
    movie_fields_sent_count_mp = 0;
    while (bytes_left >= 5 && func_L39_0060A680(video_decoder) != 3) {
        s32 skip_requested = 0;
        func_L39_005C42A0();
        if (mp_active_pad->f1A0 == 0 && audio_started != 0 && display_started != 0) {
            can_skip = 1;
        }
        if (can_skip && !(D_L39_00240468_sda & 0x80)) {
            s32 pad_mode = D_L39_00240468_sda & ~0xC0;
            if (pad_mode != 2) {
                if (pad_mode == 0 && mp_active_pad->f1A0 != 0 && mp_active_pad->f1A4 == 0) {
                    skip_requested = 1;
                } else if (mp_active_pad->f1A4 & 0x800) {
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
            func_L39_0060A670(movie_video_decoder);
        }
        if (!audio_started && movie_fields_sent_count_mp >= 10) {
            audio_dec_start_mp(movie_audio_decoder);
            audio_started = 1;
        }
        put_space = func_L39_00609378(read_buffer, &put_ptr);
        if (bytes_to_read > 0 && put_space > 0xFFFF) {
            count = movie_file_read_mp(movie_file, put_ptr, 0x10000);
            bytes_to_read -= count;
            func_L39_006093A8(read_buffer, count);
        }
        movie_yield_thread_mp();
        if (!audio_started && movie_fields_sent_count_mp >= 10) {
            audio_dec_start_mp(movie_audio_decoder);
            audio_started = 1;
        }
        get_size = func_L39_006093E8(read_buffer, &get_ptr);
        if (get_size > 0) {
            count = mpeg_demux_pss_ring(video_decoder, get_ptr, get_size, read_buffer, ring_control->f8);
            bytes_left -= count;
            func_L39_00609428(read_buffer, count);
        }
        func_L39_00608098();
        if (!audio_started && movie_fields_sent_count_mp >= 10) {
            audio_dec_start_mp(D_L39_0024CC10_sda);
            audio_started = 1;
        }
        if (!display_started && func_L39_0060ACB8(D_L39_0024CBE0_sda) && func_L39_00607DF8()) {
            movie_display_start_mp(1);
            display_started = 1;
        }
    }
    while (!func_L39_0060A700(video_decoder)) {
        func_L39_00608098();
        movie_yield_thread_mp();
    }
    while (!video_dec_is_flushed_mp(video_decoder) && func_L39_0060A680(video_decoder) != 3) {
        func_L39_00608098();
        movie_yield_thread_mp();
    }
    func_L39_00609030();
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
