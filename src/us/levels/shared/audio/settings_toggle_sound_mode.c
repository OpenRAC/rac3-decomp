#include "common.h"
#include "version.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_005E3A30 */
extern s32 mp_player_settings_us[];
extern int level_sound_play_mp(s32, s32, s32);
extern void sound_set_playback_mode_us(s32);

/* On a confirm-style button press (mask 0xA040) plays menu sound 4 and toggles the flag at index 2
 * of a settings array, passing its new state to `sound_set_playback_mode_us`. */
void settings_toggle_sound_mode_us(s32 a0) {
    if (a0 & (0xA000 | PAD_CONFIRM)) {
        s32 *p;
        level_sound_play_mp(4, 0, 0);
        p = mp_player_settings_us;
        p[2] = p[2] == 0;
        sound_set_playback_mode_us(p[2] == 0);
    }
}
/* localdecomp:end func_L39_005E3A30 */
