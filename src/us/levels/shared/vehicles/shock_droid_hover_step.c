#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_network.h"
#include "structs/moby.h"

/* localdecomp:start func_L40_003F4E20 */
#include "vu0.h"
extern f32 vec_length_us(void *v);
extern void vec_set_length_us(void *, void *, f32);
extern f32 angle_add_us(f32, f32);
extern f32 fast_sin_us(f32);
extern s32 coll_sphere_push(void *, s32, struct Moby *, f32);
extern s32 vec3_within_ten(f32 *v);
extern vu0_v4 coll_probe_result_point_l40_us;

/* Moves a moby along its velocity with a speed that is damped and capped, bobs its height with a
 * sine of an angle, clamps the vertical step, and pushes it out of the hero with coll_sphere_push. */
void shock_droid_hover_step_us(struct Moby *m) {
    struct ShockDroidNetVars *v = m->pvar;
    vu0_v4 tmp;
    f32 len;
    f32 z;

    len = vec_length_us(&v->unk_2B0) - 0.00166666671f;
    if (len > 0.1333333403f) {
        len = 0.1333333403f;
    } else if (len < 0.0f) {
        len = 0.0f;
    }
    vec_set_length_us(&v->unk_2B0, &v->unk_2B0, len);
    vec_add_ba(&m->position, &m->position, &v->unk_2B0);
    v->angle = angle_add_us(v->angle, v->angle2);
    z = v->unk_1F0.z + v->unk_238 * fast_sin_us(v->angle);
    if (v->unk_246 != 0) {
        z += v->unk_230;
    }
    z -= m->position.z;
    if (z > 0.05000000447f) {
        z = 0.05000000447f;
    } else if (z < -0.05000000447f) {
        z = -0.05000000447f;
    }
    v->unk_2B0.z = z;
    tmp = m->position;
    tmp.z += 0.8f;
    if (coll_sphere_push(&tmp, 0, m, 0.8f) != 0) {
        vec_sub_ba(&tmp, &coll_probe_result_point_l40_us, &m->position);
        if (vec3_within_ten(&tmp.x) != 0) {
            if (tmp.z > 0.05000000447f) {
                tmp.z = 0.05000000447f;
            } else if (tmp.z < -0.05000000447f) {
                tmp.z = -0.05000000447f;
            }
            vec_add_ab(&m->position, &m->position, &tmp);
        }
    }
}
/* localdecomp:end func_L40_003F4E20 */
