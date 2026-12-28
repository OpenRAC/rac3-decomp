#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"

#include "vu0.h"

/* localdecomp:start func_L01_004577D0 */

extern f32 D_L01_001D7DD0_45AAD8;
__asm__(".extern D_L01_001D7DD0_45AAD8, 4");
extern void angle_approach(void *, f32, f32, f32, f32, void *, s32);
extern f32 angle_between_us(f32, f32);
extern f32 vec_distance_us(void *, void *);
extern f32 vec_distance_xy_us(void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 vec3_dot_us(void *, void *);
extern void vec_clamp_length_us(void *, f32);
extern f32 vec_length_us(void *);
extern f32 vec_length_xy_us(void *);
extern void approach_eased_speed_us(void *, f32, f32, f32, f32);

/* Steers a walker towards goal: turns the moby to the yaw, accelerates or brakes its velocity
   towards the wanted speed (stopping short of the goal, and standing still while facing too far
   away), then applies gravity and landing. */
void walker_move_to_us(struct Moby *self, struct WalkerRecord *d, f32 *tgt, f32 ang) {
    f32 v0[4];
    f32 v1[4];
    f32 gap;
    f32 a;
    f32 yw;
    f32 sp;
    f32 lim;
    f32 *pos;

    if ((d->flags & 0x10) == 0) {
        angle_approach(&self->rotation.z, ang, d->turn_accel, d->turn_brake, d->max_turn_speed, &d->turn_speed, 0);
    }
    gap = angle_between_us(self->rotation.z, ang);
    if ((d->flags & 0x10) == 0 && d->turn_limit < gap) {
        qzero(v0);
        if (d->turn_speed * 30.0f < gap - d->turn_limit) {
            d->state |= 2;
        }
    } else {
        d->state &= -3;
        if (d->flags & 0x400) {
            d->goal_distance = vec_distance_us(&self->position, tgt);
        } else {
            d->goal_distance = vec_distance_xy_us(&self->position, tgt);
        }
        if (d->goal_distance <= d->stop_distance) {
            qzero(v0);
        } else {
            sp = sqrt_asm((d->goal_distance - d->stop_distance) * 2.0f * d->brake);
            lim = d->max_speed;
            if (lim < sp) sp = lim;
            if (d->blocked_frames != 0 && self->oclass != 0x16BD) {
                a = fast_atan2_us(d->contact.x - self->position.x, d->contact.y - self->position.y);
                yw = angle_add_us(a, 3.14159012f);
                ang = angle_sub_us(ang, yw);
                if (D_L01_001D7DD0_45AAD8 < ang) ang = D_L01_001D7DD0_45AAD8;
                else if (ang < -D_L01_001D7DD0_45AAD8) ang = -D_L01_001D7DD0_45AAD8;
                ang = angle_add_us(ang, yw);
            }
            if (d->flags & 0x400) {
                vec_sub_ab(v0, tgt, &self->position);
                vec_set_length_us(v0, v0, sp);
            } else {
                v0[0] = fast_cos_us(ang) * sp;
                v0[1] = fast_sin_us(ang) * sp;
                *(s32 *)&v0[2] = 0;
            }
        }
    }
    vec_sub_ab(v1, v0, &d->velocity);
    pos = &d->velocity.x;
    if ((d->flags & 0x400) == 0) *(s32 *)&v1[2] = 0;
    if (vec3_dot_us(v0, pos) > 0.0f) {
        vec_clamp_length_us(v1, d->accel);
    } else {
        vec_clamp_length_us(v1, d->brake);
    }
    vec_add_ab(&d->velocity, &d->velocity, v1);
    if (d->flags & 0x400) {
        d->speed = vec_length_us(pos);
    } else {
        d->speed = vec_length_xy_us(pos);
    }
    if ((d->flags & 4) == 0) {
        f32 h0 = d->ground_z;
        f32 h1 = self->position.z;
        if (h0 < h1) {
            if (d->air_frames < 2) {
                if (h1 - h0 < 0.15f) {
                    u8 *w = &d->ground_normal;
                    a = fast_atan2_us(d->ground_normal.z, vec_length_xy_us(w));
                    if (DEG_TO_RAD(5.0f) < a) {
                        if (-vec3_dot_us(pos, w) < d->velocity.z) {
                            d->velocity.z = -vec3_dot_us(pos, w);
                        }
                    }
                }
            }
            d->velocity.z = d->velocity.z - d->gravity;
            if (d->ground_frames == 0) {
                d->status |= 0x20;
            }
        } else {
            f32 e = h0 - h1;
            if (e < d->velocity.z) d->velocity.z = e;
            else if (d->velocity.z < 0.0f) d->velocity.z = 0.0f;
            approach_eased_speed_us(&d->velocity.z, d->ground_z - self->position.z, 0.011111111f, 0.011111111f, 1.0f);
        }
    }
}
/* localdecomp:end func_L01_004577D0 */
