#include "common.h"
#include "version.h"
#include "names/us/mp_core.h"

/* NTSC-U version of func_00296C40 (src/mp_core/loading/match_screen.c): 25 -> 30 (also 25.0f -> 30.0f); 250 -> 300 */

void mp_load_transition_scene_us(s32, s32);
#include "vu0.h"
#include "structs/moby.h"
#include "structs/mp_loading_types.h"
/* localdecomp:start func_U_00296C30 */
#ifdef VERSION_ASIA
extern u8 font_color_codes_locked;
__asm__(".extern font_color_codes_locked, 16");
extern void font_color_codes_set(s32);
extern s32 timer_tick_us(void *);
extern void screen_fade_set_us(f32);
extern MpLoadingFade D_L39_00352DE0_00296C30;

s32 mp_update_match_loading_screen_us(s32 a0) {
    MpLoadingFade *d = &D_L39_00352DE0_00296C30;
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
                font_color_codes_locked = 0;
                font_color_codes_set(1);
            }
        }
        screen_fade_set_us(1.0f - (f32)ASIA_OR(D_L39_00352DE0_00296C30.timer, d->timer) / 30.0f);
        break;
    }
    return r;
}
#else
extern s32 func_U_002800C8(void *);
extern void func_U_00295CA0(f32);
extern MpLoadingFade D_U_0024E9C0_00296C40;

/* Advance the initial delay, 30-frame fade in and 300-frame hold. Count down the fade out only
   when assets are ready. Return 1 when finished, otherwise 0. */
s32 mp_update_match_loading_screen_us(s32 a0) {
    struct Moby *d = &D_U_0024E9C0_00296C40;
    s32 r = 0;
    switch (*(s32 *)&d->position.y) {
    case 0:
        if (func_U_002800C8(&*(s32 *)&d->position.x)) {
            *(s32 *)&d->position.y = 1;
            *(s32 *)&d->position.x = 30;
        }
        func_U_00295CA0(1.0f);
        break;
    case 1:
        if (func_U_002800C8(&*(s32 *)&d->position.x)) {
            *(s32 *)&d->position.y = 2;
            *(s32 *)&d->position.x = 300;
        }
        func_U_00295CA0((f32)*(s32 *)&d->position.x / 30.0f);
        break;
    case 2:
        if (func_U_002800C8(&*(s32 *)&d->position.x)) {
            *(s32 *)&d->position.y = 3;
            *(s32 *)&d->position.x = 30;
        }
        func_U_00295CA0(0.0f);
        break;
    case 3:
        if (a0 != 0) {
            if (func_U_002800C8(&*(s32 *)&d->position.x)) {
                r = 1;
            }
        }
        func_U_00295CA0(1.0f - (f32)*(s32 *)&d->position.x / 30.0f);
        break;
    }
    return r;
}
#endif
/* localdecomp:end func_U_00296C30 */
