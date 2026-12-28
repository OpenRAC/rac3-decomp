#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `zapper_glow_draw`. Constants changed from PAL to NTSC-U: 0.167552 ->
 * 0.139626; 0.904 -> 0.92.
 */
#include "vu0.h"

/* localdecomp:start func_L05_003C0480 */
extern s32 colour_pulse_step(void *, s32, s32, f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern void moby_point_position_us(void *, s32, void *);
extern void fx_billboard_us(void *, int, int, int, float, float, float);

/* Draw callback for the zapper enemy: eases its color toward a pulsing color chosen by its mode
   and state, and draws a glow at joint point 0. */
void zapper_glow_draw_us(struct Moby *a0)
{
    struct ZapperGlowVars *v = a0->pvar;
    u8 buf[0x10];
    u8 st;

    if (a0->behavior == 0) {
        v->color = colour_pulse_step(v->phase, 0x40108010, 0x40042004, DEG_TO_RAD(480.0f) * NTSC_FRAME_TIME);
    } else if (a0->behavior == 2) {
        st = a0->state;
        if (st == 7 || st == 9 || st == 8) {
            v->color = colour_pulse_step(v->phase, 0x40101080, 0x40040420, DEG_TO_RAD(480.0f) * NTSC_FRAME_TIME);
        } else {
            v->color = colour_pulse_step(v->phase, 0x40108080, 0x40084040, DEG_TO_RAD(480.0f) * NTSC_FRAME_TIME);
        }
    } else {
        v->color = colour_pulse_step(v->phase, 0x40108080, 0x40084040, DEG_TO_RAD(480.0f) * NTSC_FRAME_TIME);
    }
    a0->glow_color = colour_lerp_us(v->color, a0->glow_color, 0.920000017f);
    moby_point_position_us(a0, 0, buf);
    fx_billboard_us(buf, 0xB, a0->glow_color, 1, 0.25f, 0.08f, 0.0f);
}
/* localdecomp:end func_L05_003C0480 */
