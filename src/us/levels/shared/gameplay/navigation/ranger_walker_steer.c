#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"

#include "vu0.h"
extern f32 vec_length_us(void *v);
extern f32 vec_distance_xy_us(void *a, void *b);
extern f32 fast_atan2_us(f32 x, f32 y);
extern f32 angle_between_us(f32 a, f32 b);
extern void vec_scale_us(void *d, void *s, f32 k);
extern void angle_approach(void *a0, f32 f12, f32 f13, f32 f14, f32 f15, void *a1, s32 a2);
extern f32 vec_length_xy_us(void *v);

/* localdecomp:start func_L40_0040D0E8 */
extern f32 vec3_dot_us(void *a, void *b);
extern void approach_eased_speed_us(void *p, f32 target, f32 a, f32 b, f32 c);

/* Steer the walker towards `yaw` and the path (pVar+0x310), and keep it on the ground. */
void ranger_walker_steer_us(struct Moby *m, struct WalkerRecord *w, void *target, f32 yaw, vu0_v4 *a, vu0_v4 *b) {
    struct RangerVars *v = m->pvar;
    vu0_v4 z;
    vu0_v4 d;
    f32 diff;
    f32 dist;
    f32 h;

    if (!(w->flags & 0x10)) {
        angle_approach(&m->rotation.z, yaw, w->turn_accel, w->turn_brake, w->max_turn_speed, &w->turn_speed, 0);
    }
    diff = angle_between_us(m->rotation.z, yaw);
    if (!(w->flags & 0x10) && diff > w->turn_limit) {
        qzero(&z);
        if (diff - w->turn_limit > w->turn_speed * 30.0f) {
            w->state |= 2;
        }
    }
    dist = vec_distance_xy_us(&m->position, &v->unk_330);
    vec_sub_ba(&d, &v->target, &m->position);
    *(s32 *)&d.z = 0;
    vec_scale_us(&d, &d, 0.04f);
    vec_sub_ab(&d, &d, &v->unk_110);
    if (dist > 1.29999995f) {
        vec_scale_us(&d, &d, 0.13f);
    } else {
        vec_scale_us(&d, &d, 0.25f);
    }
    d.z *= 0.9f;
    vec_add_ab(&v->unk_110, &v->unk_110, &d);
    if (w->flags & 0x400) {
        w->speed = vec_length_us(&w->velocity);
    } else {
        w->speed = vec_length_xy_us(&w->velocity);
    }
    if (w->flags & 4) {
        return;
    }
    if (w->ground_z < m->position.z) {
        if (w->air_frames < 2) {
            if (m->position.z - w->ground_z < 0.150000006f) {
                if (fast_atan2_us(w->ground_normal.z, vec_length_xy_us(&w->ground_normal)) > DEG_TO_RAD(5.0f)) {
                    if (-vec3_dot_us(&w->velocity, &w->ground_normal) < w->velocity.z) {
                        w->velocity.z = -vec3_dot_us(&w->velocity, &w->ground_normal);
                    }
                }
            }
        }
        w->velocity.z -= w->gravity;
        if (w->ground_frames == 0) {
            w->status |= 0x20;
        }
    } else {
        h = w->ground_z - m->position.z;
        if (h < w->velocity.z) {
            w->velocity.z = h;
        } else if (w->velocity.z < 0.0f) {
            w->velocity.z = 0.0f;
        }
        approach_eased_speed_us(&w->velocity.z, w->ground_z - m->position.z, 0.011111111f, 0.011111111f, 1.0f);
    }
}
/* localdecomp:end func_L40_0040D0E8 */
