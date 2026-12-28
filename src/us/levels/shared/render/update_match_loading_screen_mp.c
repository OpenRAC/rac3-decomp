#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/mp_loading_types.h"

/* localdecomp:start func_L39_00675F10 */
extern u8 font_color_codes_locked;
__asm__(".extern font_color_codes_locked, 16");
extern void font_color_codes_set(s32);
extern s32 timer_tick_us(void *);
extern void screen_fade_set_us(f32);
extern MpLoadingFade D_L39_00352DE0_00675F10;

/* Runs a four-phase fade timer (30, 300, 30 frames, then a wait) that passes a fade level to
 * `screen_fade_set_us`; returns 1 once the last phase completes when a0 is non-zero, else 0. */
s32 update_match_loading_screen_mp_us(s32 a0) {
    MpLoadingFade *d = &D_L39_00352DE0_00675F10;
    s32 r = 0;
    switch (d->state) {
    case 0:
        if (timer_tick_us(&d->timer)) {
            d->state = 1;
            d->timer = 30;
        }
        screen_fade_set_us(1.0f);
        break;
    case 1:
        if (timer_tick_us(&d->timer)) {
            d->state = 2;
            d->timer = 300;
        }
        screen_fade_set_us((f32)d->timer / 30.0f);
        break;
    case 2:
        if (timer_tick_us(&d->timer)) {
            d->state = 3;
            d->timer = 30;
        }
        screen_fade_set_us(0.0f);
        break;
    case 3:
        if (a0 != 0) {
            if (timer_tick_us(&d->timer)) {
                r = 1;
#ifdef VERSION_ASIA
                font_color_codes_locked = 0;
                font_color_codes_set(1);
#endif
            }
        }
        screen_fade_set_us(1.0f - (f32)ASIA_OR(D_L39_00352DE0_00675F10.timer, d->timer) / 30.0f);
        break;
    }
    return r;
}
/* localdecomp:end func_L39_00675F10 */
