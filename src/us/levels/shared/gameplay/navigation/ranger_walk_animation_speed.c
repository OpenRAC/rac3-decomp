#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

#include "vu0.h"
extern f32 vec_length_us(void *v);
extern f32 vec_distance_xy_us(void *a, void *b);

/* localdecomp:start func_L40_0040B548 */
extern f32 game_spring(void *a0, void *a1, f32 t, f32 a, f32 b, f32 c);

/* Scales a vector's length by 0.1 clamped between 0.7 and 1.1, passes it to game_spring on the
 * moby's field +0x48, and calls vec_distance_xy once the spring value reaches 0. */
void ranger_walk_animation_speed_us(struct Moby *m) {
    struct RangerVars *v = m->pvar;
    f32 t;

    t = vec_length_us(&v->unk_110) / 0.10000001f;
    if (t > 1.1f) {
        t = 1.1f;
    } else if (t < 0.0f) {
        t = 0.0f;
    }
    if (t < 0.7f) {
        t = 0.7f;
    }
    game_spring(&m->anim_speed, v->rate, t, 0.1f, 0.1f, 0.0f);
    if (m->anim_speed == 0.0f) {
        vec_distance_xy_us(&m->position, &v->target);
    }
}
/* localdecomp:end func_L40_0040B548 */
