#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_audio_records.h"

extern s32 movie_sector_size_mp_us;
extern void mp_movie_mode_enter_us(s32, s32, s32, s32, s32);

/* localdecomp:start func_L39_005F9038 */
extern s32  movie_sector_mp_us;
extern s32  movie_saved_music_track_mp_us;
extern s32  movie_toc_entry_mp_us;
extern s32  movie_audio_channel_mp_us;
extern s32 D_L39_0024CBC0 __attribute__((section(".sdata")));
extern u8 mp_sound_state_us[];
extern s16 mp_playing_track_us[];
extern void mp_flush_cache_us(s32 a);
extern void sound_set_reverb_us(s32 a, s32 b, s32 c, s32 d, s32 e);
extern void fade_to_black_mp_us(s32 a);
extern void mp_pending_entry_clear_us(void);
extern void stream_reset_mp_us(void);
extern void sound_stop_all_mp_us(void);

/* from rac2-decomp's func_002F5E20 */
/* Sets a flag bit on a global record, calls `sound_set_reverb_us` and `mp_flush_cache_us` and two helpers, stores
 * five arguments in globals and starts a fade to black (probably FadeToBlack) before calling
 * `mp_pending_entry_clear_us`. */
void mp_movie_mode_enter_us(s32 start_sector, s32 size, s32 arg2, s32 audio_channel, s32 flag)
{
    struct MpSoundStateRecord *p;
    p = mp_sound_state_us;
    p->unk_43 = p->unk_43 | 8;
    sound_set_reverb_us(2, 0, 0, 0, 0);
    mp_flush_cache_us(0);
    sound_stop_all_mp_us();
    stream_reset_mp_us();
    movie_sector_mp_us = start_sector;
    movie_saved_music_track_mp_us = mp_playing_track_us[0];
    movie_sector_size_mp_us = size;
    movie_toc_entry_mp_us = arg2;
    movie_audio_channel_mp_us = audio_channel;
    D_L39_0024CBC0 = flag;
    fade_to_black_mp_us(4);
    mp_pending_entry_clear_us();
}
/* localdecomp:end func_L39_005F9038 */
