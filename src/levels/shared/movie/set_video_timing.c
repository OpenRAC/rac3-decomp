#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005BA0F8 */
typedef struct {
    s32 index;
} VideoStandardFlag;

__asm__(".extern D_L39_00241180, 16");
__asm__(".extern D_L39_00241184, 16");
__asm__(".extern D_L39_00241188, 16");
__asm__(".extern D_L39_0024118C, 16");
__asm__(".extern D_L39_00241190, 16");
__asm__(".extern D_L39_00241194, 16");
__asm__(".extern D_L39_00241198, 16");
__asm__(".extern D_L39_0024119C, 16");

extern VideoStandardFlag mp_player_settings[];
extern f32 frame_time_scale_mp;
extern f32 frame_time_scale_squared_mp;
extern f32 frame_time_scale_inverse_mp;
extern f32 video_frame_seconds;
extern f32 frame_seconds_squared_mp;
extern f32 frame_seconds_cubed_mp;
extern s32 D_L39_00241198;
extern f32 D_L39_0024119C;

/* Sets the video standard (0 for 60 Hz, otherwise 50 Hz) and the frame-time constants: the speed
   scale and its square and inverse, and the frame duration with its square and cube. */
void func_L39_005BA0F8(s32 is_pal) {
    if (is_pal == 0) {
        mp_player_settings[0].index = 0;
        frame_time_scale_mp = 1.0f;
        frame_time_scale_squared_mp = 1.0f;
        frame_time_scale_inverse_mp = 1.0f;
        video_frame_seconds = 0.0166666675f;
        frame_seconds_squared_mp = 0.000277777785f;
        frame_seconds_cubed_mp = 4.62962953e-06f;
        D_L39_00241198 = 5;
        D_L39_0024119C = 0.0166666675f;
    } else {
        mp_player_settings[0].index = 1;
        frame_time_scale_mp = 1.20000005f;
        frame_time_scale_squared_mp = 1.44000006f;
        frame_time_scale_inverse_mp = 0.833333313f;
        video_frame_seconds = 0.0200000014f;
        frame_seconds_squared_mp = 0.000400000019f;
        frame_seconds_cubed_mp = 7.99999998e-06f;
        D_L39_00241198 = 6;
        D_L39_0024119C = 0.0199999996f;
    }
}
/* localdecomp:end func_L39_005BA0F8 */

LINKER_REMNANT("asm/levels", func_L39_005BA218);
