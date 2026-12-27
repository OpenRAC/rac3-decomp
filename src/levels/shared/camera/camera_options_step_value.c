#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/globals_camera.h"
#include "structs/camera_types.h"

/* localdecomp:start func_L39_005E9FA0 */
typedef struct {
    u8 pad0[0x14];
    s32 invert_y[3][4];
    s32 invert_x[3][4];
    s32 speed[3][4];
    u8 pada4[0xAE - 0xA4];
    u8 xae[16];
} CameraPlayerSettings;
extern s32 gui_context_index(void);
extern s32 *list_widget_get(s32);
extern s32 list_widget_selected_row(s32 *);
extern s32 level_sound_play_mp(s32, s32, s32);
extern void camera_options_load_values(void);
extern u8 *hero_local_get(s32);
extern struct CameraOptionValues camera_option_values[][4];
extern s32 camera_options_mode[] __attribute__((section(".sdata")));
extern CameraPlayerSettings mp_player_settings;
extern s32 net_camera_invert_y[][8];
extern s32 net_camera_invert_x[][8];
extern s32 net_camera_speeds[][8];
extern s32 D_001D8584_sda;


__asm__(".extern D_001D8584_sda, 4");

/* Cross, Left or Right on a row: steps that row's value (except the slider row 3), then copies
   all the camera choices into the player settings and the per-slot camera arrays. Changing row
   0, the camera mode, reloads the other rows first. */
void camera_options_step_value(s32 screen) {
    s32 row = 0;
    s32 context = 0;
    s32 player_slot;

    switch (gui_context_index()) {
    case 0: row = 0; break;
    case 1: row = 1; break;
    case 2: row = 2; break;
    case 3: row = 3; break;
    default: break;
    }
    context = gui_context_index();
    row = list_widget_selected_row(list_widget_get(row));
    level_sound_play_mp(3, 0, 0);
    if (row != 3) {
        camera_option_values[row][context].cur++;
        if (camera_option_values[row][context].max < camera_option_values[row][context].cur) {
            camera_option_values[row][context].cur = camera_option_values[row][context].min;
        }
    }
    switch (camera_option_values[0][context].cur) {
    case 0: camera_options_mode[context] = 0; break;
    case 1: camera_options_mode[context] = 2; break;
    case 2: camera_options_mode[context] = 1; break;
    }
    if (row == 0) {
        camera_options_load_values();
    }
    mp_player_settings.invert_y[camera_options_mode[context]][context] = camera_option_values[1][context].cur;
    mp_player_settings.invert_x[camera_options_mode[context]][context] = camera_option_values[2][context].cur;
    mp_player_settings.xae[D_001D8584_sda] = *(u8 *)&camera_option_values[4][context];
    mp_player_settings.xae[8] = *(u8 *)&camera_option_values[5][context];
    player_slot = ((CameraOptionsStepValueContext *)hero_local_get(context))->unk_2544;
    net_camera_invert_y[camera_options_mode[context]][player_slot] = mp_player_settings.invert_y[camera_options_mode[context]][context];
    net_camera_invert_x[camera_options_mode[context]][player_slot] = mp_player_settings.invert_x[camera_options_mode[context]][context];
    net_camera_speeds[camera_options_mode[context]][player_slot] = mp_player_settings.speed[camera_options_mode[context]][context];
}
/* localdecomp:end func_L39_005E9FA0 */
