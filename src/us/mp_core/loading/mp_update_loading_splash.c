#include "common.h"
#include "names/us/mp_core.h"
#include "structs/mp_loading_types.h"

/* NTSC-U counterpart of func_002960C0 (src/mp_core/loading/splash.c), which config/us/map.tsv does not pair: 75 -> 90, 25 -> 30 (75.0f -> 90.0f, 25.0f -> 30.0f) */

/* localdecomp:start func_U_002960B0 */
extern MpUpdateLoadingSplashMpSplashState mp_splash_state_us __attribute__((section(".sdata")));
extern s32 mp_menu_load_state_us[] __attribute__((section(".sdata")));
extern s32 mp_match_loading_timer_us[];
extern s32 func_U_00295BC8(void);
extern s32 func_U_002800C8(s32 *);
extern void func_U_00295CA0(f32);

/* Run the opening fade, hold and closing delay. Return the loader readiness flag once the final
   timer expires, or zero while waiting. */
s32 mp_update_loading_splash_us(s32 a0)
{
    s32 r = 0;

    if (func_U_00295BC8() != 0)
        mp_menu_load_state_us[1] = 0;
    switch (mp_splash_state_us.state) {
    case 0:
        if (func_U_002800C8(&mp_splash_state_us.timer) != 0) {
            mp_splash_state_us.state = 1;
            mp_splash_state_us.timer = 90;
        } else {
            mp_splash_state_us.fade = (f32)mp_splash_state_us.timer / 90.0f;
        }
        break;
    case 1:
        if (func_U_002800C8(&mp_splash_state_us.timer) != 0) {
            mp_splash_state_us.state = 2;
            mp_splash_state_us.timer = 30;
        }
        mp_splash_state_us.fade = 0.0f;
        break;
    case 2:
        r = 0;
        if (func_U_002800C8(&mp_splash_state_us.timer) != 0)
            r = a0;
        mp_splash_state_us.fade = 1.0f - (f32)mp_match_loading_timer_us[0] / 30.0f;
        break;
    }
    func_U_00295CA0(0.0f);
    return r;
}
/* localdecomp:end func_U_002960B0 */
