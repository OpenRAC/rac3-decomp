#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/mp_loading_types.h"
#include "structs/hero.h"

/* localdecomp:start func_L39_00675390 */
extern s32 level_load_past_step_2_us(void);
extern s32 timer_tick_us(void *);
extern void screen_fade_set_us(f32);
extern s32 D_L39_00240408_00675390;
extern s32 D_L39_0024D128_00675390;
extern f32 D_L39_0024D138_00675390;
extern MpLoadingFade D_L39_00352DE0_00675390;

/* Per-frame update of the loading splash: fades in over 90 frames, holds until the timer ends,
   then fades out over 30 frames. Returns the given value once the last timer has expired and 0
   before that. */
s32 update_loading_splash_mp_us(s32 a0) {
    s32 r = 0;
    if (level_load_past_step_2_us() != 0) {
        (&D_L39_00240408_00675390)[1] = 0;
    }
    switch (D_L39_0024D128_00675390) {
    case 0:
        if (timer_tick_us(&(&D_L39_0024D128_00675390)[1]) != 0) {
            D_L39_0024D128_00675390 = 1;
            (&D_L39_0024D128_00675390)[1] = 0x5A;
        } else {
            (&D_L39_0024D138_00675390)[1] = (f32)(&D_L39_0024D128_00675390)[1] / 90.0f;
        }
        break;
    case 1:
        if (timer_tick_us(&(&D_L39_0024D128_00675390)[1]) != 0) {
            D_L39_0024D128_00675390 = 2;
            (&D_L39_0024D128_00675390)[1] = 0x1E;
        }
        (&D_L39_0024D138_00675390)[1] = 0.0f;
        break;
    case 2:
        if (timer_tick_us(&(&D_L39_0024D128_00675390)[1]) != 0) {
            r = a0;
        }
        (&D_L39_0024D138_00675390)[1] = 1.0f - (f32)D_L39_00352DE0_00675390.unk_10 / 30.0f;
        break;
    }
    screen_fade_set_us(0.0f);
    return r;
}
/* localdecomp:end func_L39_00675390 */
