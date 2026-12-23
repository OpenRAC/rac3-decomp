#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_005E9580 */
extern s32 gui_context_index(void);
extern s32 func_003B46F0(s32);
extern s32 func_003B4778(s32);
extern void level_sound_play_mp(s32, s32, s32);
extern u8 *hero_local_get(s32);
typedef struct { u8 pad[0x74]; s32 values[8][4]; } Settings_005E9580;
extern Settings_005E9580 mp_player_settings_us;
extern s32 camera_options_mode_us[4] __attribute__((section(".sdata")));
extern s32 net_camera_speeds_us[][8];

/* Handles a left or right button press on the settings row selected by the cursor: steps that
 * player's value by 2 within 0 to 100, plays a sound with `level_sound_play_mp`, and copies the value
 * into `net_camera_speeds_us`. */
void camera_options_adjust_speed_us(s32 buttons) {
    s32 mode = 0;
    s32 player;
    s32 selected;
    switch (selected = gui_context_index()) {
        case 0: mode = selected; break;
        case 1: mode = 1; break;
        case 2: mode = 2; break;
        case 3: mode = 3; break;

    }
    player = gui_context_index();
    selected = func_003B4778(func_003B46F0(mode));
    if (selected == 3) {
        if (buttons & 0x8000) {
            s32 value = mp_player_settings_us.values[camera_options_mode_us[player]][player] - 2;
            mp_player_settings_us.values[camera_options_mode_us[player]][player] = value > -1 ? value : 0;
            level_sound_play_mp(3, 0, 0);
        } else if (buttons & 0x2000) {
            s32 value = mp_player_settings_us.values[camera_options_mode_us[player]][player] + 2;
            mp_player_settings_us.values[camera_options_mode_us[player]][player] = value < 101 ? value : 100;
            level_sound_play_mp(3, 0, 0);
        }
        {
            s32 index = *(s32 *)(hero_local_get(player) + 0x2544);
            net_camera_speeds_us[camera_options_mode_us[player]][index] = mp_player_settings_us.values[camera_options_mode_us[player]][player];
        }
    }
}
/* localdecomp:end func_L39_005E9580 */
