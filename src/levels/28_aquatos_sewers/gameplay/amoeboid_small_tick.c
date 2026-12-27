#include "common.h"
#include "names/levels/data_28.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_28.h"
#include "names/levels/shared.h"
#include "pvars/aquatos_sewers.h"
#include "structs/moby.h"

/* localdecomp:start func_L28_0039D280 */
extern u8 camera_position[];
extern void draw_callback2_add(void *, void *);
extern void triple_beam_joint_glows_draw(void *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern s32 colour_lerp(f32, u32, u32);
/*
 * Per-frame upkeep of the small amoeboid: counts frames in the state, probes the ground when
 * visible and within 32 units of the point at `camera_position` (probably the camera), queues its
 * extra draw callback unless dormant, and pulses its color.
 */
void amoeboid_small_tick(struct Moby *moby) {
    struct AmoeboidSmallVars *pvars = moby->pvar;
    f32 pulse_phase;
    if (moby->state_time <= 0xFFFE) moby->state_time = moby->state_time + 1;
    if (moby->in_view != 0) {
        if (vec_distance_squared(camera_position, &moby->position) < 1024.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 0x1E;
        }
    }
    if (moby->state != 1 && moby->in_view != 0) draw_callback2_add(triple_beam_joint_glows_draw, moby);
    pulse_phase = angle_add(pvars->pulse_phase, 0.15358898f);
    pvars->pulse_phase = pulse_phase;
    moby->glow_color = colour_lerp((fast_sin(pulse_phase) + 1.0f) * 0.5f, 0x8000A0A0, 0x80005050);
}
/* localdecomp:end func_L28_0039D280 */
