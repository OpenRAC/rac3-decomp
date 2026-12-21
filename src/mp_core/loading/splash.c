#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_update_loading_splash */
typedef struct {
    s32 state;
    s32 timer;
    s32 sceneArg;
    s32 initialValue;
    s32 backgroundTexture;
    f32 fade;
} SplashState;
extern SplashState mp_splash_state __attribute__((section(".sdata")));
extern s32 mp_menu_load_state[] __attribute__((section(".sdata")));
extern s32 mp_match_loading_timer[];
extern s32 mp_transition_buffer_ready(void);
extern s32 func_00280088(s32 *);
extern void mp_set_transition_fade(f32);

/* mp_update_loading_splash: Run the opening fade, hold and closing delay. Return the loader
   readiness flag once the final timer expires, or zero while waiting. */
s32 mp_update_loading_splash(s32 assetsReady)
{
    s32 finished = 0;

    if (mp_transition_buffer_ready() != 0)
        mp_menu_load_state[1] = 0;
    switch (mp_splash_state.state) {
    case 0:
        if (func_00280088(&mp_splash_state.timer) != 0) {
            mp_splash_state.state = 1;
            mp_splash_state.timer = 75;
        } else {
            mp_splash_state.fade = (f32)mp_splash_state.timer / 75.0f;
        }
        break;
    case 1:
        if (func_00280088(&mp_splash_state.timer) != 0) {
            mp_splash_state.state = 2;
            mp_splash_state.timer = 25;
        }
        mp_splash_state.fade = 0.0f;
        break;
    case 2:
        finished = 0;
        if (func_00280088(&mp_splash_state.timer) != 0)
            finished = assetsReady;
        /* The closing opacity reads the match screen timer at 0x24E7D0. */
        mp_splash_state.fade = 1.0f - (f32)mp_match_loading_timer[0] / 25.0f;
        break;
    }
    /* The backdrop handles its own fade. Leave the full-screen overlay clear. */
    mp_set_transition_fade(0.0f);
    return finished;
}
/* localdecomp:end mp_update_loading_splash */

/* localdecomp:start mp_draw_loading_splash */
extern void mp_begin_texture_chain(s32);
extern void mp_draw_splash_backdrop(void);
extern void mp_draw_splash_caption(void);
extern void mp_link_texture_chain(void);
/* mp_draw_loading_splash: Draw the moving background, spinner and localized loading text in one
   texture chain. */
void mp_draw_loading_splash(void) {
    mp_begin_texture_chain(1);
    mp_draw_splash_backdrop();
    mp_draw_splash_caption();
    mp_link_texture_chain();
}
/* localdecomp:end mp_draw_loading_splash */
