#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/movie/set_queued_movie.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_movie.h"
#include "structs/globals_save.h"
#include "structs/globals_system.h"
#include "structs/globals_ui.h"
#include "structs/pad.h"
#include "structs/movie_types.h"
#include "structs/stream.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void finish_movie_playback(void);
extern void set_queued_movie(s32, s32, s32, s32, s32);
/* --- end of declarations from other files --- */

/* declarations of 3A56A8.c's earlier functions (tools/port_from_us.py) */
extern u8 sound_slots_base[];
#define QZERO(p) __asm__ __volatile__("sq $0,0x0(%0)" : : "r"(p))
extern void flush_cache_syscall(s32);
extern void fade_to_black(s32);
extern s32 game_mode_pending;
extern void stream_stop_all(void);
extern s32 snd_queue_command_50(s32, s32, s32, s32, s32);
extern void sound_reset(void);
extern void packet_buffers_reset(void);
extern s32 queued_movie_size;

/* localdecomp:start func_003A8D38 */
extern s32 queued_movie_sector;
extern s32 queued_movie_entry;
extern s32 queued_movie_language;
extern s32 queued_movie_special;
extern s32 movie_resume_music_track;
extern s16 music_primary_track[];
extern s32 snd_queue_command_50();
extern void flush_cache_syscall();
extern void sound_reset();
extern void stream_stop_all();
extern void fade_to_black();
extern s32 func_003A1140();
/* Stops sound and stores the parameters of the next movie (sector, size, table entry, language
   and a special flag), then changes to mode 4 of `fade_to_black`. */
void set_queued_movie(s32 movie_sector, s32 movie_size, s32 movie_entry, s32 language, s32 special) {
    sound_slots_base[0x43] |= 8;
    snd_queue_command_50(2, 0, 0, 0, 0);
    flush_cache_syscall(0);
    sound_reset();
    stream_stop_all();
    queued_movie_sector = movie_sector;
    movie_resume_music_track = music_primary_track[0];
    queued_movie_size = movie_size;
    queued_movie_entry = movie_entry;
    queued_movie_language = language;
    queued_movie_special = special;
    fade_to_black(4);
    func_003A1140();
}
/* localdecomp:end func_003A8D38 */

/* localdecomp:start func_003A8E10 */
extern s32 movie_play_flags;
extern void *movie_resume_music_track_003A8E10;
extern void (*movie_done_callback)(s32);
extern s32 D_00227460[];
extern s32 movie_done_callback_arg;
extern void music_restart_track(void *, s32, s32);
extern void stream_resume(void);
/* Cleans up after movie playback: restarts the audio track that was playing before, restores the
   display buffers, and runs the pending callback `movie_done_callback` once if nothing else is waiting. */
void finish_movie_playback(void) {
    if (movie_play_flags == 0) { movie_play_flags = 1; }
    fade_to_black(4);
    music_restart_track(movie_resume_music_track_003A8E10, 1, 0x400);
    stream_resume();
    sound_slots_base[0x43] |= 0x10;
    packet_buffers_reset();
    if (movie_done_callback != 0 && D_00227460[0] == 0 && game_mode_pending != 2 && game_mode_pending != 1) {
        movie_done_callback(movie_done_callback_arg);
        movie_done_callback = 0;
        movie_done_callback_arg = 0;
    }
}
/* localdecomp:end func_003A8E10 */
