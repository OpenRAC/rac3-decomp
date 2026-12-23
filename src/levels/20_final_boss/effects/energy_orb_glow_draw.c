#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L20_003F3FF8 */
#include "vu0.h"

typedef int q_003F3FF8 __attribute__((mode(TI)));

extern f32 fast_sin(f32);
extern s32 colour_lerp(s32, s32, f32);
extern f32 rand_range(f32, f32);
extern f32 angle_add(f32, f32);
extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);
extern f32 rand_angle(void);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern void fx_beam(void *, void *, s32, s32, f32, f32, f32, u32, u32, u32, u32);
extern f32 final_boss_camera_position[];
__asm__(".extern D_L20_001E2E00, 16");
__asm__(".extern D_L20_001DF410, 4");
__asm__(".extern D_L20_001DF414, 4");
__asm__(".extern D_L20_001DF418, 4");
__asm__(".extern D_L20_001DF41C, 4");
__asm__(".extern D_L20_001DF420, 4");
__asm__(".extern D_L20_001DF424, 4");
__asm__(".extern D_L20_001DF428, 4");
__asm__(".extern D_L20_001DF42C, 4");
extern s32 energy_orb_glow_color_a;
extern s32 energy_orb_glow_color_b;
extern f32 energy_orb_glow_pulse_angle;
extern f32 energy_orb_glow_pulse_rate_min;
extern f32 energy_orb_glow_pulse_rate_max;
extern f32 energy_orb_beam_width;
extern u32 energy_orb_beam_tip_color;
extern u32 energy_orb_beam_center_color;

typedef struct {
    u8 p0[0x20];
    f32 x20;
    f32 x24;
    u8 p28[0x4C - 0x28];
    f32 x4C;
    u8 p50[0xC70 - 0x50];
    f32 xC70[12][4];
    f32 xD30[12];
    f32 xD60;
} EnergyOrbGlowVars;

/* Draws the orb's glow: several camera-facing quads in a pulsing color, and twelve beams from
   its center to ray ends that turn and grow to length 2.5. */
void energy_orb_glow_draw(u8 *moby) {
    EnergyOrbGlowVars *pvars = *(EnergyOrbGlowVars **)(moby + 0x68);
    f32 axis[4] __attribute__((aligned(16)));
    f32 beam_end[4] __attribute__((aligned(16)));
    f32 beam_start[4] __attribute__((aligned(16)));
    u32 color;
    s32 i;

    color = colour_lerp(energy_orb_glow_color_a, energy_orb_glow_color_b, fast_sin(energy_orb_glow_pulse_angle) * 0.5f + 0.5f);
    energy_orb_glow_pulse_angle = angle_add(energy_orb_glow_pulse_angle, rand_range(energy_orb_glow_pulse_rate_min, energy_orb_glow_pulse_rate_max) * 0.017453292f * 0.020000001f);
    fx_billboard(moby + 0x10, 0x43, color, 1, 2.25f, -0.1f, pvars->x20);
    fx_billboard(moby + 0x10, 0x4B, 0x7FFFFFFF, 3, 2.0f, 0.025f, -pvars->x20);
    fx_billboard(moby + 0x10, 0x31, 0x7FFFFFFF, 3, 4.0f, 0.0f, -pvars->x24);
    fx_billboard(moby + 0x10, 0x31, 0x4FFFFFFF, 1, 4.0f, 0.08f, pvars->x24);
    fx_billboard(moby + 0x10, 0x31, 0x7FFFFFFF, 3, 4.0f, 0.0f, rand_angle());
    fx_billboard(moby + 0x10, 0x31, 0x4FFFFFFF, 1, 4.0f, 0.0f, rand_angle());
    for (i = 0; i < 12; i++) {
        vec_sub_ab(axis, final_boss_camera_position, moby + 0x10);
        vec_rotate_axis(pvars->xC70[i], pvars->xC70[i], axis, pvars->xD30[i]);
        pvars->x4C = pvars->x4C + 0.03f;
        if (2.5f < pvars->x4C) {
            pvars->x4C = 2.5f;
        }
        vec_set_length(pvars->xC70[i], pvars->xC70[i], pvars->x4C);
        vec_add_ab(beam_end, pvars->xC70[i], moby + 0x10);
        *(q_003F3FF8 *)beam_start = *(q_003F3FF8 *)(moby + 0x10);
        fx_beam(beam_end, beam_start, 0x12, 1, energy_orb_beam_width, 3.0f, pvars->xD60, energy_orb_beam_tip_color, energy_orb_beam_tip_color, energy_orb_beam_center_color, energy_orb_beam_center_color);
    }
    pvars->xD60 = pvars->xD60 - rand_range(0.025f, 0.035f);
    if (pvars->xD60 <= -8.0f) {
        pvars->xD60 = pvars->xD60 + 8.0f;
    }
}
/* localdecomp:end func_L20_003F3FF8 */
