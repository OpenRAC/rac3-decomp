#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/update_loading_splash_mp.h"

/* localdecomp:start func_L39_00677D78 */
typedef struct {
    u8 pad0[0x10];
    s32 f10;
} LoadingSplashFadeTimerMp;
extern s32 level_load_past_step_2(void);
extern s32 timer_tick(void *);
extern void screen_fade_set(f32);
extern s32 level_load_state_mp;
extern s32 mp_loading_splash_phase;
extern f32 mp_loading_splash_background;
extern LoadingSplashFadeTimerMp D_L39_00352CE0_00677D78;

/* Per-frame update of the loading splash: fades in over 75 frames, holds until the timer ends,
   then fades out over 25 frames. Returns the given value once the last timer has expired and 0
   before that. */
s32 update_loading_splash_mp(s32 result_when_done) {
    s32 result = 0;
    if (level_load_past_step_2() != 0) {
        (&level_load_state_mp)[1] = 0;
    }
    switch (mp_loading_splash_phase) {
    case 0:
        if (timer_tick(&(&mp_loading_splash_phase)[1]) != 0) {
            mp_loading_splash_phase = 1;
            (&mp_loading_splash_phase)[1] = 0x4B;
        } else {
            (&mp_loading_splash_background)[1] = (f32)(&mp_loading_splash_phase)[1] / 75.0f;
        }
        break;
    case 1:
        if (timer_tick(&(&mp_loading_splash_phase)[1]) != 0) {
            mp_loading_splash_phase = 2;
            (&mp_loading_splash_phase)[1] = 0x19;
        }
        (&mp_loading_splash_background)[1] = 0.0f;
        break;
    case 2:
        if (timer_tick(&(&mp_loading_splash_phase)[1]) != 0) {
            result = result_when_done;
        }
        (&mp_loading_splash_background)[1] = 1.0f - (f32)D_L39_00352CE0_00677D78.f10 / 25.0f;
        break;
    }
    screen_fade_set(0.0f);
    return result;
}
/* localdecomp:end func_L39_00677D78 */
