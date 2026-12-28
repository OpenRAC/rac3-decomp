#include "common.h"
#include "version.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_005E3B68 */
extern u8 mp_player_settings_us[];
extern void level_sound_play_mp(s32, s32, s32);

/* On a confirm-style button press (mask 0xA040) plays menu sound 4 and toggles the flag at index 5
 * of a settings array. */
void settings_toggle_help_messages_mp_us(s32 flags) {
    if ((flags & (0xA000 | PAD_CONFIRM)) != 0) {
        level_sound_play_mp(4, 0, 0);
        mp_player_settings_us[5] = mp_player_settings_us[5] == 0;
    }
}
/* localdecomp:end func_L39_005E3B68 */
