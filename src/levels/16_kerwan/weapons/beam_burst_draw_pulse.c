#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_16.h"

/* declared by functions of L16_003E91B0.c, which this file was cut from */
extern void axis_beam_draw(void *a0, void *a1, f32 f0, f32 f1, f32 f2, f32 f3, f32 f4, s32 a2, s32 a3, u8 a4, u8 a5, s32 a6);

/* localdecomp:start func_L16_003E92B8 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_003E92B8;

extern void vec_scale(void *, void *, f32);
__asm__(".extern D_L16_001DF63C, 4");
extern f32 beam_burst_age_base;
__asm__(".extern D_L16_001DF640, 4");
extern f32 beam_burst_lifetime;
__asm__(".extern D_L16_001DF650, 1");
extern u8 beam_burst_pulse_alpha;

/* Draws a pulsing beam: widens it a little each frame, fades its alpha in and out over its life
   and draws it offset slightly along the axis. */
void beam_burst_draw_pulse(void *moby, u8 *point, f32 *tex_offset) {
    V_003E92B8 *beam = (V_003E92B8 *)point;
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);
    V_003E92B8 center;
    V_003E92B8 offset;
    f32 age, half_life, scroll;
    u8 alpha;

    beam->w += 0.01f;
    age = beam->w - beam_burst_age_base;
    half_life = beam_burst_lifetime * 0.5f;
    alpha = (s32)(beam_burst_pulse_alpha * (half_life - fabs_asm(age - half_life)) / half_life);
    scroll = *tex_offset - age * 4.0f;
    center = *beam;
    vec_scale(&offset, pvars + 0x40, *(f32 *)(pvars + 0x64) * 0.2f);
    vec_add_ba(&center, &offset, beam);
    ((void (*)(void *, void *, f32, f32, f32, f32, s32, s32, u8, u8, s32, f32))axis_beam_draw)(
        &center, pvars + 0x40, 0.0f, beam->w, 1.0f, scroll, 0x3ED8FF, 0x446876, alpha, alpha, pvars[0x6F] + 1, 0.0f);
}
/* localdecomp:end func_L16_003E92B8 */
