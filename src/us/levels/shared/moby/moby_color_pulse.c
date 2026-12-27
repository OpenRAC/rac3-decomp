#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/hero_types.h"
#include "structs/moby_types.h"

extern struct Hero hero_us;
extern s32 D_L01_001DFBC0_004DEA08;
extern f32 fast_sin_us(f32);

/* localdecomp:start func_L01_004DEA08 */
extern s32 colour_lerp_us(s32, s32, f32);

/* pulses the moby colour: each channel waves by its amplitude around base + amplitude / 2, over a
   period of frames * 5 / 6 (PAL), then fades the moby's colour (0x78) toward it */
void moby_color_pulse_us(struct Moby *obj, s32 red, s32 green, s32 blue, s32 alpha, s32 wave_r, s32 wave_g,
                       s32 wave_b, s32 frames) {
    s32 period;
    f32 s;
    f32 speed;
    s32 color;

    period = frames;
    s = fast_sin_us((f32)(D_L01_001DFBC0_004DEA08 % period) / (f32)period * 2.0f * 3.14159274f + -3.14159274f);
    blue += (s32)(s * wave_b) + wave_b / 2;
    green += (s32)(s * wave_g) + wave_g / 2;
    red += (s32)(s * wave_r) + wave_r / 2;
    if (blue > 255) blue = 255;
    if (green > 255) green = 255;
    if (red > 255) red = 255;
    color = (alpha << 24) | (blue << 16) | (green << 8) | red;
    speed = 0.07f;
    if ((*(struct Hero *)&(*(struct Hero *)&hero_us)).unk_20E) speed = 0.037f;
    obj->glow_color = colour_lerp_us(obj->glow_color, color, speed);
}
/* localdecomp:end func_L01_004DEA08 */
