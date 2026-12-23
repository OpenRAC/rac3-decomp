#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005E9FA0 (src/levels/shared/L39_005E9FA0.c) */
/* localdecomp:start func_L39_005E7A30 */
typedef struct { s32 cur; s32 reset; s32 max; } CameraOptionValue;
typedef struct {
    u8 pad0[0x14];
    s32 x14[3][4];
    s32 x44[3][4];
    s32 x74[3][4];
    u8 pada4[0xAE - 0xA4];
    u8 xae[16];
} CameraPlayerSettings;
extern s32 gui_context_index(void);
extern s32 *func_003B46F0(s32);
extern s32 func_003B4778(s32 *);
extern s32 level_sound_play_mp(s32, s32, s32);
extern void camera_options_load_values_us(void);
extern u8 *hero_local_get(s32);
extern CameraOptionValue camera_option_values_us[][4];
extern s32 camera_options_mode_us[] __attribute__((section(".sdata")));
extern CameraPlayerSettings mp_player_settings_us;
extern s32 net_camera_invert_y_us[][8];
extern s32 net_camera_invert_x_us[][8];
extern s32 net_camera_speeds_us[][8];
extern s32 D_001D856C_sda;
__asm__(".extern D_001D856C_sda, 4");

void camera_options_step_value_us(s32 arg) {
    s32 s = 0;
    s32 a = 0;
    s32 j;

    switch (gui_context_index()) {
    case 0: s = 0; break;
    case 1: s = 1; break;
    case 2: s = 2; break;
    case 3: s = 3; break;
    default: break;
    }
    a = gui_context_index();
    s = func_003B4778(func_003B46F0(s));
    level_sound_play_mp(3, 0, 0);
    if (s != 3) {
        camera_option_values_us[s][a].cur++;
        if (camera_option_values_us[s][a].max < camera_option_values_us[s][a].cur) {
            camera_option_values_us[s][a].cur = camera_option_values_us[s][a].reset;
        }
    }
    switch (camera_option_values_us[0][a].cur) {
    case 0: camera_options_mode_us[a] = 0; break;
    case 1: camera_options_mode_us[a] = 2; break;
    case 2: camera_options_mode_us[a] = 1; break;
    }
    if (s == 0) {
        camera_options_load_values_us();
    }
    mp_player_settings_us.x14[camera_options_mode_us[a]][a] = camera_option_values_us[1][a].cur;
    mp_player_settings_us.x44[camera_options_mode_us[a]][a] = camera_option_values_us[2][a].cur;
    mp_player_settings_us.xae[D_001D856C_sda] = *(u8 *)&camera_option_values_us[4][a];
    mp_player_settings_us.xae[8] = *(u8 *)&camera_option_values_us[5][a];
    j = *(s32 *)(hero_local_get(a) + 0x2544);
    net_camera_invert_y_us[camera_options_mode_us[a]][j] = mp_player_settings_us.x14[camera_options_mode_us[a]][a];
    net_camera_invert_x_us[camera_options_mode_us[a]][j] = mp_player_settings_us.x44[camera_options_mode_us[a]][a];
    net_camera_speeds_us[camera_options_mode_us[a]][j] = mp_player_settings_us.x74[camera_options_mode_us[a]][a];
}
/* localdecomp:end func_L39_005E7A30 */
