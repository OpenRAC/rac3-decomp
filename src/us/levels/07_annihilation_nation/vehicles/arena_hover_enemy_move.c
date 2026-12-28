#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L07_003AD7B8 */
extern f32 angle_add_us(f32, f32);
extern f32 fast_sin_us(f32);
extern void hover_tilt_by_velocity_us(void *, void *, f32);

/*
 * Moves the moby's y-style field by a bobbing offset: removes the old offset, calls the given
 * callback with a copy of the vector, advances a phase by 0.105 rad, sets a new offset 0.2 *
 * sin(phase), and calls `hover_tilt_by_velocity_us`.
 */
void arena_hover_enemy_move_us(struct Moby *a0, vu0_v4 *a1, void (*a2)(u8 *, void *)) {
    struct ArenaHoverEnemyL07Vars *s = a0->pvar;
    vu0_v4 buf;
    f32 t;
    f32 v;

    a0->position.z -= s->unk_27C;
    buf = *a1;
    a2(a0, &buf);
    t = angle_add_us(s->angle2, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
    s->angle2 = t;
    v = fast_sin_us(t) * 0.2f;
    s->unk_27C = v;
    a0->position.z += v;
    hover_tilt_by_velocity_us(a0, &s->velocity, s->turn_speed);
}
/* localdecomp:end func_L07_003AD7B8 */
