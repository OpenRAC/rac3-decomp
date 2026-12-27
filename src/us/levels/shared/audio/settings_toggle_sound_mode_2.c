#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/globals_movie.h"


/* localdecomp:start func_L39_005E3A78 */
extern struct MpPlayerSettings mp_player_settings_us;
extern void level_sound_play_mp(s32, s32, s32);

/* Lowers or raises a value in `mp_player_settings_us` by 30 (clamped to 0 and 0x400) when flags bit 0x8000 or
 * 0x2000 is set, then calls `level_sound_play_mp`(3, 0, 0). */
void settings_music_volume_adjust_mp_us(s32 flags) {
    if ((flags & 0x8000) != 0) {
        s32 value = mp_player_settings_us.group_one_volume - 30;
        if (value < 0) {
            value = 0;
        }
        mp_player_settings_us.group_one_volume = value;
        goto send;
    }
    if ((flags & 0x2000) != 0) {
        s32 value = mp_player_settings_us.group_one_volume + 30;
        s32 limit = 0x400;
        if (value < limit + 1) {
            limit = value;
        }
        mp_player_settings_us.group_one_volume = limit;
    }
send:
    level_sound_play_mp(3, 0, 0);
}
/* localdecomp:end func_L39_005E3A78 */
