#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_start_loading_splash */
typedef struct {
    s32 state;
    s32 timer;
    s32 sceneArg;
    s32 initialValue;
    s32 backgroundTexture;
    f32 fade;
} SplashState;
extern SplashState mp_splash_state __attribute__((section(".sdata")));
extern s32 mp_random_integer(s32, s32);
extern void mp_load_transition_scene(s32, s32);

/* mp_start_loading_splash: Save the scene argument, choose a background texture and load the
   splash scene. Start its 75-frame opening fade and return 1. */
s32 mp_start_loading_splash(s32 sceneArg) {
    mp_splash_state.sceneArg = sceneArg;
    mp_splash_state.fade = 1.0f;
    mp_splash_state.timer = 75;
    mp_splash_state.state = 0;
    mp_splash_state.initialValue = 0;
    mp_splash_state.backgroundTexture = mp_random_integer(0x1A, 0x23);
    mp_load_transition_scene(0, 0);
    return 1;
}
/* localdecomp:end mp_start_loading_splash */
