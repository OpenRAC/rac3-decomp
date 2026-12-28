#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"

extern struct Hero hero_us;
extern f32 fast_sin_us(f32);

/* localdecomp:start func_L01_004C7588 */
typedef struct {
    u8 pad0[0x15F0];
    f32 look_cam_weight;
    u8 pad15F4[0x16D4 - 0x15F4];
    f32 crosshair_pulse;
    s32 crosshair_fade;
} HeroCrosshairView;
extern f32 angle_add_us(f32 angle, f32 step);
extern f32 fast_sin_us(f32 angle);
extern u32 colour_lerp_us(u32 from, u32 to, f32 t);

/*
 * Fades in over 20 counts (5 alpha a count) and pulses between green and white, the phase moving
 * deg_per_s; solid red while the free-look target's weight is above the threshold.
 */
u32 crosshair_colour_us(f32 threshold, f32 deg_per_s) {
    u32 alpha;
    u32 colour;
    (*(HeroCrosshairView *)&(*(struct Hero *)&hero_us)).crosshair_fade++;
    if ((*(HeroCrosshairView *)&(*(struct Hero *)&hero_us)).crosshair_fade > 20) {
        (*(HeroCrosshairView *)&(*(struct Hero *)&hero_us)).crosshair_fade = 20;
    }
    /* degrees a second to radians a frame */
    (*(HeroCrosshairView *)&(*(struct Hero *)&hero_us)).crosshair_pulse =
        angle_add_us((*(HeroCrosshairView *)&(*(struct Hero *)&hero_us)).crosshair_pulse, deg_per_s * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
    alpha = ((*(HeroCrosshairView *)&(*(struct Hero *)&hero_us)).crosshair_fade * 5) << 24;
    /* green (0x0F, 0xFF, 0x00) to white, by 0.5 + 0.5 sin */
    colour = colour_lerp_us(alpha | 0xFF0F, alpha | 0xFFFFFF,
                           fast_sin_us((*(HeroCrosshairView *)&(*(struct Hero *)&hero_us)).crosshair_pulse) * 0.5f + 0.5f);
    if (threshold < hero_us.look_cam_weight) {
        colour = 0x600000FF; /* red */
    }
    return colour;
}
/* localdecomp:end func_L01_004C7588 */
