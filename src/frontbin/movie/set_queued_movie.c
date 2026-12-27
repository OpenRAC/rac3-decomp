#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/movie/set_queued_movie.h"
#include "structs/globals_movie.h"
#include "structs/globals_render.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void finish_movie_playback(void);
extern void set_queued_movie(s32, s32, s32, s32, s32);


/* localdecomp:start func_003A8980 */
extern s32 queued_movie_size;

extern u8 sound_slots_base_003A8980[];
extern s32 queued_movie_sector;
extern s32 queued_movie_entry;
extern s32 queued_movie_language;
extern s32 queued_movie_special;
extern s32 front_movie_saved_music_track_003A8980;
extern s16 music_primary_track[];
extern s32 snd_queue_command_50();
extern void flush_cache_syscall();
extern void sound_reset();
extern void stream_stop_all();
extern void fade_to_black_003A8980();
extern s32 func_003A0D40_003A8980();
/* Stops sound, stores the parameters of the next movie (sector, size, table entry, language and
   a special flag), then fades to black and calls func_003A0D40 (probably switching to movie
   playback). */
void set_queued_movie(s32 movie_sector, s32 movie_size, s32 movie_entry, s32 language, s32 special) {
    sound_slots_base_003A8980[0x43] |= 8;
    snd_queue_command_50(2, 0, 0, 0, 0);
    flush_cache_syscall(0);
    sound_reset();
    stream_stop_all();
    queued_movie_sector = movie_sector;
    front_movie_saved_music_track_003A8980 = music_primary_track[0];
    queued_movie_size = movie_size;
    queued_movie_entry = movie_entry;
    queued_movie_language = language;
    queued_movie_special = special;
    fade_to_black_003A8980(4);
    func_003A0D40_003A8980();
}
/* localdecomp:end func_003A8980 */

/* localdecomp:start func_003A8A58 */
extern s32 movie_play_flags;
extern void *front_movie_saved_music_track_003A8A58_003A8A58;
extern u8 sound_slots_base_003A8A58[];
extern void (*front_movie_done_callback)(s32);
extern s32 D_00227460_003A8A58[];
extern s32 game_mode_pending;
extern s32 front_movie_done_callback_arg;
extern void fade_to_black_003A8A58(s32);
extern void music_restart_track(void *, s32, s32);
extern void stream_resume(void);
extern void packet_buffers_reset(void);
/* Cleans up after movie playback: restarts the audio track that was playing before, resets the
   packet buffers, and runs the pending callback `front_movie_done_callback` once if nothing else is waiting. */
void finish_movie_playback(void) {
    if (movie_play_flags == 0) { movie_play_flags = 1; }
    fade_to_black_003A8A58(4);
    music_restart_track(front_movie_saved_music_track_003A8A58_003A8A58, 1, 0x400);
    stream_resume();
    sound_slots_base_003A8A58[0x43] |= 0x10;
    packet_buffers_reset();
    if (front_movie_done_callback != 0 && D_00227460_003A8A58[0] == 0 && game_mode_pending != 2 && game_mode_pending != 1) {
        front_movie_done_callback(front_movie_done_callback_arg);
        front_movie_done_callback = 0;
        front_movie_done_callback_arg = 0;
    }
}
/* localdecomp:end func_003A8A58 */
