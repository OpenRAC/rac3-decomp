#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/globals_movie.h"


/* localdecomp:start func_L39_005E3AF0 */
extern struct MpPlayerSettings mp_player_settings_us;
extern void level_sound_play_mp(s32, s32, s32);

/* Moves a second value of `mp_player_settings_us` by 30 down (when bit 0x8000 is set) or up (bit 0x2000, capped
 * at 0x400), then calls `level_sound_play_mp` with 3. */
void settings_effects_volume_adjust_mp_us(s32 flags) {
    if ((flags & 0x8000) != 0) {
        s32 value = mp_player_settings_us.effects_volume - 30;
        if (value < 0) {
            value = 0;
        }
        mp_player_settings_us.effects_volume = value;
        goto send;
    }
    if ((flags & 0x2000) != 0) {
        s32 value = mp_player_settings_us.effects_volume + 30;
        s32 limit = 0x400;
        if (value < limit + 1) {
            limit = value;
        }
        mp_player_settings_us.effects_volume = limit;
    }
send:
    level_sound_play_mp(3, 0, 0);
}
/* localdecomp:end func_L39_005E3AF0 */
