#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_00675320 */
extern s32 mp_loading_splash_phase_us[];
extern s32 mp_loading_splash_timer_us[];
extern s32 mp_loading_splash_scene_us[];
extern s32 D_L39_0024D134[];
extern s32 mp_loading_splash_background_us[];
extern f32 mp_backdrop_fade_us[];
extern s32 rand_int_mp_us(s32, s32);
extern void transition_scene_load_mp_us(s32, s32);

/* Sets up a UI entry in the D_L39_0024D12x arrays with the given value, a scale of 1.0, a countdown
 * of 0x5A and a random 0x1A-0x23 field, calls `transition_scene_load_mp_us`, and returns 1. */
s32 start_loading_splash_mp_us(s32 value) {
    mp_loading_splash_scene_us[0] = value;
    mp_backdrop_fade_us[0] = 1.0f;
    mp_loading_splash_timer_us[0] = 0x5A;
    mp_loading_splash_phase_us[0] = 0;
    D_L39_0024D134[0] = 0;
    mp_loading_splash_background_us[0] = rand_int_mp_us(0x1A, 0x23);
    transition_scene_load_mp_us(0, 0);
    return 1;
}
/* localdecomp:end func_L39_00675320 */
