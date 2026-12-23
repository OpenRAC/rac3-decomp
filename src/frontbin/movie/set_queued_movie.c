#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/movie/set_queued_movie.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void finish_movie_playback(void);
extern void set_queued_movie(s32, s32, s32, s32, s32);


extern u8 sound_slots_base[];
extern s32 queued_movie_sector;
extern s32 queued_movie_size;
extern s32 queued_movie_entry;
extern s32 queued_movie_language;
extern s32 queued_movie_special;
extern s32 front_movie_saved_music_track;
extern s16 music_primary_track[];
extern s32 snd_queue_command_50();
extern void flush_cache_syscall();
extern void stream_stop_all();
extern void fade_to_black();
extern s32 func_003A0D40();
/* localdecomp:start func_003A8980 */
extern u8 *particle_pool_slots_003A8980;
extern s32 func_0038DFB8(s32, s32, f32);
extern f32 func_0038DE98(f32, f32);
extern f32 func_003828C0(f32, f32);
extern void func_0038D200(f32 *, void *, f32);
extern s32 func_0038CEB0(void *);
typedef struct { u8 pad0[0x24]; f32 f24; f32 f28; u8 pad2C[4]; s32 f30; u8 pad34[4]; s32 f38; s32 f3C; u8 pad40[8]; s32 f48; s32 f4C; } E_3A3028_003A8980;
extern E_3A3028_003A8980 *particle_pool_slots_003A8850;
extern f32 screen_particle_alpha_scale;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; } E_3A3128_003A8980;
extern s32 iop_upload_base;
extern s32 iop_upload_size;
extern s32 iop_upload_cursor;
extern s32 iop_upload_record_count;
extern E_3A3128_003A8980 iop_upload_records[];
extern s32 sif_set_dma_syscall();
extern u8 movie_id_bases;
extern s32 front_movie_ring_first_base;
extern s32 front_movie_ring_first_size_003A8980;
extern s32 front_movie_ring_second_base;
extern s32 front_movie_ring_second_size;
extern s32 front_movie_ring_offset_003A8980;
extern void func_0038CFA8(s32, s32);
extern u32 front_movie_ring_offset_003A8BE8;
extern u32 front_movie_ring_first_size_003A8BE8;
extern s32 front_movie_ring_first_base;
extern s32 front_movie_ring_second_base;
extern s32 func_003A8B28(s32);
extern s32 queued_movie_size_003A8980;
extern u8 movie_seen_flags[];
extern s32 popup_queue[];
extern u8 current_language[];
extern u8 disc_toc[];
extern void func_00392F98(s32 *);

extern u8 sound_slots_base_003A8980[];
extern s32 queued_movie_sector_003A8980;
extern s32 queued_movie_size_003A8980;
extern s32 queued_movie_entry_003A8980;
extern s32 queued_movie_language_003A8980;
extern s32 queued_movie_special_003A8980;
extern s32 front_movie_saved_music_track_003A8980;
extern s16 music_primary_track_003A8980[];
extern s32 snd_queue_command_50_003A8980();
extern void flush_cache_syscall_003A8980();
extern void sound_reset();
extern void stream_stop_all_003A8980();
extern void fade_to_black_003A8980();
extern s32 func_003A0D40_003A8980();
/* Stops sound, stores the parameters of the next movie (sector, size, table entry, language and
   a special flag), then fades to black and calls func_003A0D40 (probably switching to movie
   playback). */
void set_queued_movie(s32 movie_sector, s32 movie_size, s32 movie_entry, s32 language, s32 special) {
    sound_slots_base_003A8980[0x43] |= 8;
    snd_queue_command_50_003A8980(2, 0, 0, 0, 0);
    flush_cache_syscall_003A8980(0);
    sound_reset();
    stream_stop_all_003A8980();
    queued_movie_sector_003A8980 = movie_sector;
    front_movie_saved_music_track_003A8980 = music_primary_track_003A8980[0];
    queued_movie_size_003A8980 = movie_size;
    queued_movie_entry_003A8980 = movie_entry;
    queued_movie_language_003A8980 = language;
    queued_movie_special_003A8980 = special;
    fade_to_black_003A8980(4);
    func_003A0D40_003A8980();
}
/* localdecomp:end func_003A8980 */

extern s32 movie_play_flags;
extern void *front_movie_saved_music_track_003A8A58;
extern u8 sound_slots_base[];
extern void (*front_movie_done_callback)(s32);
extern s32 D_00227460[];
extern s32 game_mode_pending;
extern s32 front_movie_done_callback_arg;
extern void fade_to_black(s32);
extern void music_restart_track(void *, s32, s32);
extern void stream_resume(void);
extern void packet_buffers_reset(void);
/* localdecomp:start func_003A8A58 */
extern s32 movie_play_flags_003A8A58;
extern void *front_movie_saved_music_track_003A8A58_003A8A58;
extern u8 sound_slots_base_003A8A58[];
extern void (*front_movie_done_callback_003A8A58)(s32);
extern s32 D_00227460_003A8A58[];
extern s32 game_mode_pending_003A8A58;
extern s32 front_movie_done_callback_arg_003A8A58;
extern void fade_to_black_003A8A58(s32);
extern void music_restart_track_003A8A58(void *, s32, s32);
extern void stream_resume_003A8A58(void);
extern void packet_buffers_reset_003A8A58(void);
/* Cleans up after movie playback: restarts the audio track that was playing before, resets the
   packet buffers, and runs the pending callback `front_movie_done_callback` once if nothing else is waiting. */
void finish_movie_playback(void) {
    if (movie_play_flags_003A8A58 == 0) { movie_play_flags_003A8A58 = 1; }
    fade_to_black_003A8A58(4);
    music_restart_track_003A8A58(front_movie_saved_music_track_003A8A58_003A8A58, 1, 0x400);
    stream_resume_003A8A58();
    sound_slots_base_003A8A58[0x43] |= 0x10;
    packet_buffers_reset_003A8A58();
    if (front_movie_done_callback_003A8A58 != 0 && D_00227460_003A8A58[0] == 0 && game_mode_pending_003A8A58 != 2 && game_mode_pending_003A8A58 != 1) {
        front_movie_done_callback_003A8A58(front_movie_done_callback_arg_003A8A58);
        front_movie_done_callback_003A8A58 = 0;
        front_movie_done_callback_arg_003A8A58 = 0;
    }
}
/* localdecomp:end func_003A8A58 */
