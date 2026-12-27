#include "common.h"
#include "names/us/mp_core.h"
#include "structs/mp_loading_types.h"

/* NTSC-U version of func_00296050 (src/mp_core/loading/start_loading_splash.c): 75 -> 90 */

/* localdecomp:start func_U_00296040 */
extern MpUpdateLoadingSplashMpSplashState mp_splash_state_us __attribute__((section(".sdata")));
extern s32 func_U_0027BD10(s32, s32);
extern void mp_load_transition_scene_us(s32, s32);

/* Save the scene argument, choose a background texture and load the splash scene. Start its
   90-frame opening fade and return 1. */
s32 mp_start_loading_splash_us(s32 value) {
    mp_splash_state_us.unk_08 = value;
    mp_splash_state_us.fade = 1.0f;
    mp_splash_state_us.timer = 90;
    mp_splash_state_us.state = 0;
    mp_splash_state_us.unk_0C = 0;
    mp_splash_state_us.unk_10 = func_U_0027BD10(0x1A, 0x23);
    mp_load_transition_scene_us(0, 0);
    return 1;
}
/* localdecomp:end func_U_00296040 */
