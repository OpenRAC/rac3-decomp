#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00677D08 */
s32 rand_int_mp(s32, s32);
void transition_scene_load_mp(s32, s32);
extern s32 mp_loading_splash_phase[];
extern s32 mp_loading_splash_timer[];
extern s32 mp_loading_splash_scene[];
extern s32 D_L39_0024D034[];
extern s32 mp_loading_splash_background[];
extern f32 mp_backdrop_fade[];

/* Starts the loading splash: stores the scene number, sets the fade to 1.0, the timer to 75
   frames and the phase to 0, and picks a random background from 0x1A to 0x23. Returns 1. */
s32 start_loading_splash_mp(s32 scene) {
    mp_loading_splash_scene[0] = scene;
    mp_backdrop_fade[0] = 1.0f;
    mp_loading_splash_timer[0] = 0x4B;
    mp_loading_splash_phase[0] = 0;
    D_L39_0024D034[0] = 0;
    mp_loading_splash_background[0] = rand_int_mp(0x1A, 0x23);
    transition_scene_load_mp(0, 0);
    return 1;
}
/* localdecomp:end func_L39_00677D08 */
