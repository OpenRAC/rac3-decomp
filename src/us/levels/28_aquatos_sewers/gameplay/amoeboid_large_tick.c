#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_28.h"
#include "names/us/levels/shared.h"
#include "pvars/aquatos_sewers.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `amoeboid_large_tick` in
 * src/levels/28_aquatos_sewers/gameplay/amoeboid_large_update.c. Constants changed from PAL to
 * NTSC-U: 0.153589 -> 0.127991.
 */
/* localdecomp:start func_L28_0039ED48 */
extern u8 D_L28_001E1540_0039ED48[];
extern void draw_callback2_add(void *, void *);
extern void splitter_small_glows_draw(void *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern f32 angle_add_us(f32, f32);
extern f32 fast_sin_us(f32);
extern s32 colour_lerp_us(f32, u32, u32);

/* Per-frame update of a moby: counts up a u16 timer, registers a draw callback while visible, makes
 * a nearby moby (within 32 units) do something via `moby_ground_probe`, and pulses its colour with a
 * sine. */
void amoeboid_large_tick_us(struct Moby *a0) {
    struct AmoeboidLargeVars *d = a0->pvar;
    f32 t;
    if (a0->state_time <= 0xFFFE) a0->state_time = a0->state_time + 1;
    if (a0->state != 1 && a0->in_view != 0) draw_callback2_add(splitter_small_glows_draw, a0);
    if (a0->in_view != 0) {
        if (vec_distance_squared(D_L28_001E1540_0039ED48, &a0->position) < 1024.0f) {
            moby_ground_probe(a0);
            a0->shadow_range = 0x1E;
        }
    }
    t = angle_add_us(d->pulse_phase, DEG_TO_RAD(440.0f) * NTSC_FRAME_TIME);
    d->pulse_phase = t;
    a0->glow_color = colour_lerp_us((fast_sin_us(t) + 1.0f) * 0.5f, 0x8000A0A0, 0x80005050);
}
/* localdecomp:end func_L28_0039ED48 */
