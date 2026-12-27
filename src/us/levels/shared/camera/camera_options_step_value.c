#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_camera.h"
#include "structs/camera_types.h"

/* localdecomp:start func_L39_005E7A30 */
typedef struct {
    u8 pad0[0x14];
    s32 unk_14[3][4];
    s32 unk_44[3][4];
    s32 unk_74[3][4];
    u8 pada4[0xAE - 0xA4];
    u8 xae[16];
} CameraPlayerSettings;
extern s32 gui_context_index(void);
extern s32 *list_widget_get_us(s32);
extern s32 list_widget_selected_row_us(s32 *);
extern s32 level_sound_play_mp(s32, s32, s32);
extern void camera_options_load_values_us(void);
extern u8 *hero_local_get_us(s32);
extern struct CameraOptionValues camera_option_values_us[][4];
extern s32 camera_options_mode_us[] __attribute__((section(".sdata")));
extern CameraPlayerSettings mp_player_settings_us;
extern s32 net_camera_invert_y_us[][8];
extern s32 net_camera_invert_x_us[][8];
extern s32 net_camera_speeds_us[][8];
extern s32 D_001D856C_sda;


__asm__(".extern D_001D856C_sda, 4");

/* Cross, Left or Right on a row: steps that row's value (except the slider row 3), then copies
   all the camera choices into the player settings and the per-slot camera arrays. Changing row 0,
   the camera mode, reloads the other rows first. */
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
    s = list_widget_selected_row_us(list_widget_get_us(s));
    level_sound_play_mp(3, 0, 0);
    if (s != 3) {
        camera_option_values_us[s][a].cur++;
        if (camera_option_values_us[s][a].max < camera_option_values_us[s][a].cur) {
            camera_option_values_us[s][a].cur = camera_option_values_us[s][a].min;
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
    mp_player_settings_us.unk_14[camera_options_mode_us[a]][a] = camera_option_values_us[1][a].cur;
    mp_player_settings_us.unk_44[camera_options_mode_us[a]][a] = camera_option_values_us[2][a].cur;
    mp_player_settings_us.xae[D_001D856C_sda] = *(u8 *)&camera_option_values_us[4][a];
    mp_player_settings_us.xae[8] = *(u8 *)&camera_option_values_us[5][a];
    j = ((CameraOptionsStepValueContext *)hero_local_get_us(a))->unk_2544;
    net_camera_invert_y_us[camera_options_mode_us[a]][j] = mp_player_settings_us.unk_14[camera_options_mode_us[a]][a];
    net_camera_invert_x_us[camera_options_mode_us[a]][j] = mp_player_settings_us.unk_44[camera_options_mode_us[a]][a];
    net_camera_speeds_us[camera_options_mode_us[a]][j] = mp_player_settings_us.unk_74[camera_options_mode_us[a]][a];
}
/* localdecomp:end func_L39_005E7A30 */
