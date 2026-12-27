#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/hero_types.h"
#include "structs/moby_types.h"

typedef unsigned long u64l;


/* declared by functions of L01_004DF428.c, which this file was cut from */
extern struct Hero hero;
extern s32 frame_counter;
extern f32 fast_sin(f32);

/* localdecomp:start func_L01_004E27A8 */
extern s32 colour_lerp(s32, s32, f32);

/* pulses the moby colour: each channel waves by its amplitude around base + amplitude / 2, over a
   period of frames * 5 / 6 (PAL), then fades the moby's colour (0x78) toward it */
void moby_color_pulse(struct Moby *obj, s32 red, s32 green, s32 blue, s32 alpha, s32 wave_r, s32 wave_g,
                       s32 wave_b, s32 frames) {
    s32 period;
    f32 s;
    f32 speed;
    s32 color;

    period = (frames * 5 + 2) / 6;
    s = fast_sin((f32)(frame_counter % period) / (f32)period * 2.0f * 3.14159274f + -3.14159274f);
    blue += (s32)(s * wave_b) + wave_b / 2;
    green += (s32)(s * wave_g) + wave_g / 2;
    red += (s32)(s * wave_r) + wave_r / 2;
    if (blue > 255) blue = 255;
    if (green > 255) green = 255;
    if (red > 255) red = 255;
    color = (alpha << 24) | (blue << 16) | (green << 8) | red;
    speed = 0.07f;
    if ((*(struct Hero *)&(*(struct Hero *)&hero)).unk_20E) speed = 0.037f;
    obj->glow_color = colour_lerp(obj->glow_color, color, speed * 1.2f);
}
/* localdecomp:end func_L01_004E27A8 */
