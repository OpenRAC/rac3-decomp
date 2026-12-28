#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_11.h"
#include "names/us/levels/shared.h"
#include "pvars/obani_moons.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `flying_enemy_glow_draw` in
 * src/levels/11_obani_moons/enemies/flying_enemy_glow_draw.c. Constants changed from PAL to
 * NTSC-U: 0.167552 -> 0.139626; 0.904 -> 0.92.
 */
/* localdecomp:start func_L11_003A2550 */
extern s32 colour_pulse_step(void *, s32, s32, f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern void moby_point_position_us(void *, s32, void *);
extern void fx_billboard_us(void *, int, int, int, float, float, float);

/* Picks a collision or hit mask by the moby's byte 0x95 and state, stores the result of
 * `colour_pulse_step`, blends the moby's colour toward it, and draws an effect at joint 0. */
void flying_enemy_glow_draw_us(struct Moby *a0)
{
    struct FlyingEnemyGlowVars *v = a0->pvar;
    u8 buf[0x10];
    u8 st;

    if (a0->behavior == 0) {
        v->color = colour_pulse_step(v->phase, 0x40108010, 0x40042004, DEG_TO_RAD(480.0f) * NTSC_FRAME_TIME);
    } else if (a0->behavior == 2) {
        st = a0->state;
        if (st == 6 || st == 8 || st == 7) {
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
/* localdecomp:end func_L11_003A2550 */
