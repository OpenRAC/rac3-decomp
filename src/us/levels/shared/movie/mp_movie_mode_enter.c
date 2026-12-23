#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005FB7D0 (src/levels/shared/L39_005FB708.c) */
extern s32 movie_sector_size_mp_us;
extern void mp_movie_mode_enter_us(s32, s32, s32, s32, s32);

/* localdecomp:start func_L39_005F9038 */
extern s32  movie_sector_mp_us;
extern s32  movie_saved_music_track_mp_us;
extern s32  movie_sector_size_mp_us;
extern s32  movie_toc_entry_mp_us;
extern s32  movie_audio_channel_mp_us;
extern s32 D_L39_0024CBC0 __attribute__((section(".sdata")));
extern u8 mp_sound_state_us[];
extern s16 mp_playing_track_us[];
extern void func_001264E0(s32 a);
extern void func_00194CB8(s32 a, s32 b, s32 c, s32 d, s32 e);
extern void fade_to_black_mp(s32 a);
extern void func_L39_005994D8(void);
extern void stream_reset_mp_us(void);
extern void sound_stop_all_mp_us(void);

/* from rac2-decomp's func_002F5E20 */
/* Sets a flag bit on a global record, calls func_00194CB8 and func_001264E0 and two helpers, stores
 * five arguments in globals and starts a fade to black (probably FadeToBlack) before calling
 * func_L39_005994D8. */
void mp_movie_mode_enter_us(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    u8 *p;
    p = mp_sound_state_us;
    p[0x43] = p[0x43] | 8;
    func_00194CB8(2, 0, 0, 0, 0);
    func_001264E0(0);
    sound_stop_all_mp_us();
    stream_reset_mp_us();
    movie_sector_mp_us = arg0;
    movie_saved_music_track_mp_us = (s32) mp_playing_track_us[0];
    movie_sector_size_mp_us = arg1;
    movie_toc_entry_mp_us = arg2;
    movie_audio_channel_mp_us = arg3;
    D_L39_0024CBC0 = arg4;
    fade_to_black_mp(4);
    func_L39_005994D8();
}
/* localdecomp:end func_L39_005F9038 */
