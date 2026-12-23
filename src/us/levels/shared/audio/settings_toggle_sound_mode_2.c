#include "common.h"
#include "names/us/levels/shared.h"

typedef struct {
    u8 pad0[0xC];
    s32 first;
    s32 second;
} MpPlayerVolumeSettings;

/* localdecomp:start func_L39_005E3A78 */
extern MpPlayerVolumeSettings mp_player_settings_us;
extern void level_sound_play_mp(s32, s32, s32);

/* Lowers or raises a value in `mp_player_settings_us` by 30 (clamped to 0 and 0x400) when flags bit 0x8000 or
 * 0x2000 is set, then calls `level_sound_play_mp`(3, 0, 0). */
void settings_music_volume_adjust_mp_us(s32 flags) {
    if ((flags & 0x8000) != 0) {
        s32 value = mp_player_settings_us.first - 30;
        if (value < 0) {
            value = 0;
        }
        mp_player_settings_us.first = value;
        goto send;
    }
    if ((flags & 0x2000) != 0) {
        s32 value = mp_player_settings_us.first + 30;
        s32 limit = 0x400;
        if (value < limit + 1) {
            limit = value;
        }
        mp_player_settings_us.first = limit;
    }
send:
    level_sound_play_mp(3, 0, 0);
}
/* localdecomp:end func_L39_005E3A78 */
