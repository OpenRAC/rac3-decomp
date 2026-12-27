#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

#include "vu0.h"

/* The Siege Ranger (Galactic Ranger), legs class 0x109F with its torso 0x109E: moby update,
   network create / think / update callbacks and its walking and fighting. A moby's pVar is at
   +0x68. */

/* The front end's vector helpers */
extern f32 vec_length_us(void *v);                 /* length of a vector */
extern f32 fast_atan2_us(f32 x, f32 y);            /* the angle of (x, y) */

extern s32 net_time_us[];

/* localdecomp:start func_L40_0040A9A0 */
__asm__(".extern D_L40_002473D0, 4");
extern f32 ranger_hop_duration_us;
extern void vec_scale_us(void *d, void *s, f32 k);
extern void ranger_anim_blend_both(struct Moby *a0, s32 a1, s32 a2, s32 a3);
extern s32 ranger_walk_step_stop_short(struct Moby *m, void *target, s32 mode, f32 yaw);

/* Moves a Siege Ranger toward its target point: computes a step vector over a frame count taken
 * from the clock, starts the walk via `ranger_anim_blend_both` and turns it toward the target, and
 * decrements a counter. */
void ranger_hop_velocity_us(struct Moby *m) {
    struct RangerVars *v = m->pvar;
    vu0_v4 d;
    s32 n;
    f32 len;

    vec_sub_ba(&d, &v->position, &m->position);
    n = (s32)((v->hop_frame + (s32)ranger_hop_duration_us - net_time_us[0]) * 0.06f);
    if (n < 0) {
        n = 0;
    }
    vec_scale_us(&v->unk_110, &d, 1.0f / (n + 1));
    len = vec_length_us(&v->unk_110);
    if (len > 0.0f) {
        ranger_anim_blend_both(m, 10, 0, 0x14);
        ((struct Moby *)v->torso)->rotation.z = m->rotation.z;
    }
    if (len == 0.0f) {
        v->timer -= 1;
    } else {
        ranger_walk_step_stop_short(m, &v->position, 0, fast_atan2_us(v->position.x - m->position.x, v->position.y - m->position.y));
        v->timer -= 1;
    }
}
/* localdecomp:end func_L40_0040A9A0 */
