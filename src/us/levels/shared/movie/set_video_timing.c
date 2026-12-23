#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005BA0F8 (src/levels/shared/L39_005BA0F8.c) */
/* localdecomp:start func_L39_005B8140 */
extern s32 mp_player_settings_us[];
extern f32 frame_time_scale_mp_us;
extern f32 frame_time_scale_squared_mp_us;
extern f32 frame_time_scale_inverse_mp_us;
extern f32 video_frame_seconds_us;
extern f32 frame_seconds_squared_mp_us;
extern f32 frame_seconds_cubed_mp_us;
extern s32 D_L39_00241318;
extern f32 D_L39_0024131C;

/* Probably sets video timing globals: for 0 stores 1.0 scales and a 1/60 frame time, otherwise 1.2
 * style scales and a 1/50 frame time, and records the choice in `mp_player_settings_us`[0]. */
void func_L39_005B8140(s32 a0) {
    if (a0 == 0) {
        mp_player_settings_us[0] = 0;
        frame_time_scale_mp_us = 1.0f;
        frame_time_scale_squared_mp_us = 1.0f;
        frame_time_scale_inverse_mp_us = 1.0f;
        video_frame_seconds_us = 0.0166666675f;
        frame_seconds_squared_mp_us = 0.000277777785f;
        frame_seconds_cubed_mp_us = 4.62962953e-06f;
        D_L39_00241318 = 5;
        D_L39_0024131C = 0.0166666675f;
    } else {
        mp_player_settings_us[0] = 1;
        frame_time_scale_mp_us = 1.20000005f;
        frame_time_scale_squared_mp_us = 1.44000006f;
        frame_time_scale_inverse_mp_us = 0.833333313f;
        video_frame_seconds_us = 0.0200000014f;
        frame_seconds_squared_mp_us = 0.000400000019f;
        frame_seconds_cubed_mp_us = 7.99999998e-06f;
        D_L39_00241318 = 6;
        D_L39_0024131C = 0.0199999996f;
    }
}
/* localdecomp:end func_L39_005B8140 */
