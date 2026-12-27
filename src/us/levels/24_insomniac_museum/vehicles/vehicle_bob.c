#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `vehicle_bob` in src/levels/24_insomniac_museum/vehicles/vehicle_seat_hero.c.
 * Constants changed from PAL to NTSC-U: 0.02 -> 0.0166667.
 */
#include "vu0.h"
#include "vu0.h"

/* localdecomp:start func_L24_0034E5F0 */
#include "vu0.h"
extern f32 angle_add_us(f32, f32);
extern f32 fast_sin_us(f32);
extern void moby_wobble(void *, void *, void *, f32, f32, f32);
__asm__(".extern D_L24_001DD4B4, 4");
__asm__(".extern D_L24_001DD4B8, 4");
__asm__(".extern D_L24_001DD4BC, 4");
__asm__(".extern D_L24_001DD4C0, 4");
__asm__(".extern D_L24_001DD4C4, 4");
extern f32 museum_hover_bob_height_us;
extern f32 museum_hover_bob_rate_us;
extern f32 museum_hover_wobble_angle_us;
extern f32 museum_hover_wobble_accel_us;
extern f32 museum_hover_wobble_max_speed_us;

/* Advances a bobbing motion: steps a phase angle with angle_add, sets the moby's height from the
 * sine of the phase, calls `moby_wobble` for a tilt, and adds an offset vector to the moby's
 * rotation. */
void vehicle_bob_us(struct Moby *obj) {
    struct VehicleL24Vars *s = obj->pvar;
    f32 v;
    f32 y;
    f32 w;
    f32 u;
    f32 a;
    f32 b;
    f32 c;

    w = museum_hover_bob_rate_us * 0.017453292f * 0.0166666675f;
    y = obj->position.z;
    w = w * s->unk_154;
    u = s->old_phase;
    s->last_z = y;
    v = angle_add_us(u, w);
    s->old_phase = v;
    v = fast_sin_us(v);
    b = museum_hover_wobble_accel_us * 0.017453292f * 0.0166666675f;
    c = museum_hover_wobble_max_speed_us * 0.017453292f * 0.0166666675f;
    a = museum_hover_wobble_angle_us * 0.017453292f;
    s->unk_134 = v * museum_hover_bob_height_us * s->unk_154;
    obj->position.z = obj->position.z + s->unk_134 * s->unk_154;
    moby_wobble(obj, s->phase, s->turn, a, b * s->unk_154, c * s->unk_154);
    vec_add_ab(&obj->rotation, &obj->rotation, &s->unk_120);
}
/* localdecomp:end func_L24_0034E5F0 */
