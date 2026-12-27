#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "vu0.h"
extern struct Hero hero_us;
extern s32 hero_low_health(void);
#include "vu0.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/hero_types.h"
extern s32 D_L01_001DFBC0_004DCC10;


/* localdecomp:start func_L01_004DCC10 */
extern u8 cheat_big_clank_us;
extern f32 big_clank_scale_us __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DBD7C, 4");
extern f32 approach_float_us(f32 *, f32, f32);
extern s32 timer_tick_short_us(void *);
extern f32 fast_sin_us(f32);
extern s32 rand_int_us(s32, s32);

/* hero_glow_color: the hero's moby colour, red 0x38 (0x88 at low health) and a green and blue that
   pulse with a 92-frame sine; while `fade` (0x20E) runs, the colour fades in over its first 17
   and out over its last 4 of 37 frames. Then the flash timer (0x116C/0x116E) in sequence 1. */
void hero_glow_colour_get_us(void) {
    struct Moby *moby;
    s32 period;
    s32 wave_r;
    s32 wave_g;
    s32 red;
    s32 green;
    s32 blue;
    s32 alpha;
    s32 dr;
    f32 s;
    f32 f;
    s32 fade;
    s32 len;
    s32 in;
    s32 out;

    if (cheat_big_clank_us) {
        approach_float_us(&big_clank_scale_us, 1.8f, 0.05f);
    } else {
        approach_float_us(&big_clank_scale_us, 1.0f, 0.05f);
    }
    if ((u8)(hero_us.body_kind - 1) < 2) {
        moby = hero_us.body_moby;
    } else if (hero_us.pack_moves_locked != 0) {
        return;
    } else {
        moby = (*(HeroGlowColorState *)&(*(struct Hero *)&hero_us)).other;
    }
    if (moby == 0) {
        return;
    }
    moby->mode_flags |= 0x10;
    alpha = 0x80;
    red = 0x38;
    green = 0x88;
    if (hero_low_health()) {
        red = 0x88;
    }
    period = 110;
    s = fast_sin_us((f32)(D_L01_001DFBC0_004DCC10 % period) / (f32)period * 2.0f * 3.14159274f + -3.14159274f);
    wave_r = (s32)(s * 24.0f) + 12;
    wave_g = (s32)(s * 48.0f) + 24;
    red += wave_r;
    blue = wave_r + 64;
    green += wave_g;
    fade = (*(HeroGlowColorState *)&(*(struct Hero *)&hero_us)).fade;
    if (fade != 0) {
        len = 45;
        in = 20;
        out = 5;
        f = 1.0f;
        if (fade > len - out) {
            f = (f32)(len - fade) / (f32)out;
        }
        if (fade < in) {
            f = (f32)fade / (f32)in;
        }
        dr = (s32)((f32)wave_r * f);
        red -= dr;
        green -= (s32)((f32)wave_g * f);
        blue -= dr;
        red += (s32)(f * 112.0f);
        green -= (s32)(f * 72.0f);
    }
    moby->glow_color = (alpha << 24) | (blue << 16) | (green << 8) | red;
    if (hero_us.body_kind != 0) {
        return;
    }
    if (hero_us.state == 0x81) {
        return;
    }
    if (timer_tick_short_us(&hero_us.clank_blink_delay)) {
        if (moby->cur_seq == 1) {
            (*(HeroGlowColorState *)&(*(struct Hero *)&hero_us)).timer = rand_int_us(50, 200);
            (*(HeroGlowColorState *)&(*(struct Hero *)&hero_us)).flash = 1;
        }
    }
    if ((*(HeroGlowColorState *)&(*(struct Hero *)&hero_us)).flash != 0) {
        if (++(*(HeroGlowColorState *)&(*(struct Hero *)&hero_us)).flash >= 22) {
            (*(HeroGlowColorState *)&(*(struct Hero *)&hero_us)).flash = 0;
        }
    }
}
/* localdecomp:end func_L01_004DCC10 */
