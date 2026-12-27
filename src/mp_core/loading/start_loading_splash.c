#include "common.h"
#include "structs/globals_gameplay.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_start_loading_splash */
extern struct MpSplashState mp_splash_state __attribute__((section(".sdata")));
extern s32 mp_random_integer(s32, s32);
extern void mp_load_transition_scene(s32, s32);

/*
 * Save the scene argument, choose a background texture and load the splash scene. Start its
 * 75-frame opening fade and return 1.
 */
s32 mp_start_loading_splash(s32 sceneArg) {
    mp_splash_state.scene_arg = sceneArg;
    mp_splash_state.unk_14 = 1.0f;
    mp_splash_state.timer = 75;
    mp_splash_state.state = 0;
    mp_splash_state.initial_value = 0;
    mp_splash_state.background_texture = mp_random_integer(0x1A, 0x23);
    mp_load_transition_scene(0, 0);
    return 1;
}
/* localdecomp:end mp_start_loading_splash */
