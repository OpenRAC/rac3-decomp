#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
extern void mp_finish_movie_playback(void);
extern void mp_prepare_movie_playback(s32, s32, s32, s32, s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_prepare_movie_playback */
extern u8 mp_sound_state[];
extern s32 mp_movie_sector;
extern s32 mp_movie_sector_count;
extern s32 mp_movie_record;
extern s32 mp_movie_language;
extern s32 mp_special_movie_flag;
extern s32 mp_pre_movie_music;
extern s16 mp_playing_track[];
extern s32 sound_set_reverb();
extern void func_001264E0();
extern void mp_reset_sounds();
extern void mp_stop_streams();
extern void mp_fade_out();
extern void mp_mode_hook_stub(void);
/* mp_prepare_movie_playback: Silence the scene and save the music track for later. Store the
   movie sector, length, directory entry, language and special playback flag, then fade out. */
void mp_prepare_movie_playback(s32 sector, s32 sectorCount, s32 record, s32 language, s32 specialMovie) {
    mp_sound_state[0x43] |= 8;
    sound_set_reverb(2, 0, 0, 0, 0);
    func_001264E0(0);
    mp_reset_sounds();
    mp_stop_streams();
    mp_movie_sector = sector;
    mp_pre_movie_music = mp_playing_track[0];
    mp_movie_sector_count = sectorCount;
    mp_movie_record = record;
    mp_movie_language = language;
    mp_special_movie_flag = specialMovie;
    mp_fade_out(4);
    mp_mode_hook_stub();
}
/* localdecomp:end mp_prepare_movie_playback */

/* localdecomp:start mp_finish_movie_playback */
extern s32 D_00240468;
extern void *mp_pre_movie_music_00298C78;
extern u8 mp_sound_state[];
extern void (*mp_after_movie_callback)(s32);
extern s32 mp_block_movie_callback[];
extern s32 mp_pending_mode;
extern s32 mp_after_movie_argument;
extern void mp_fade_out(s32);
extern void mp_restart_music_pair(void *, s32, s32);
extern void mp_begin_stream_fades(void);
extern void mp_reset_packet_buffers(void);
/* mp_finish_movie_playback: Fade out, resume the saved music and reset the packet buffers. Run
   the deferred callback once if no intervening mode blocks it. */
void mp_finish_movie_playback(void) {
    if (D_00240468 == 0) { D_00240468 = 1; }
    mp_fade_out(4);
    mp_restart_music_pair(mp_pre_movie_music_00298C78, 1, 0x400);
    mp_begin_stream_fades();
    mp_sound_state[0x43] |= 0x10;
    mp_reset_packet_buffers();
    if (mp_after_movie_callback != 0 && mp_block_movie_callback[0] == 0 && mp_pending_mode != 2 && mp_pending_mode != 1) {
        mp_after_movie_callback(mp_after_movie_argument);
        mp_after_movie_callback = 0;
        mp_after_movie_argument = 0;
    }
}
/* localdecomp:end mp_finish_movie_playback */
