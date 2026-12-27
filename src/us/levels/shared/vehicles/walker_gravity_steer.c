#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"

/*
 * NTSC-U version of `walker_gravity_steer`. Constants changed from PAL to NTSC-U: 0.016 ->
 * 0.0111111.
 */
#include "vu0.h"

/* localdecomp:start func_L01_00459208 */
extern void walker_gravity_turn(void *, void *, s32, s32);
extern f32 moby_relative_yaw_abs(void *, s32, s32);
extern f32 vec_distance_us(void *, void *);
extern void moby_axis_vector(void *, void *, f32);
extern void moby_vec_set_vertical(void *, void *, void *, f32, s32);
extern f32 vec3_dot_us(void *, void *);
extern void vec_clamp_length_us(void *, f32);
extern f32 moby_vec_horizontal_length(void *, void *, s32);
extern f32 gravity_height_at(void *);
extern void moby_offset_along_gravity(void *, void *, void *, f32);
extern f32 vec_moby_space_z_us(void *, void *, s32);
extern void approach_eased_speed_us(f32 *, f32, f32, f32, f32);

/* The steering half of the gravity walker: turns towards direction, sets the wanted velocity
   (stopping short of goal) in the moby's gravity frame, accelerates or brakes towards it and
   applies gravity or the landing. t0 and t1 are unused. */
void walker_gravity_steer_us(u8 *self, struct WalkerRecord *p, void *tgt, s32 a3, s32 t0, s32 t1, s32 t2) {
    f32 v0[4] __attribute__((aligned(16)));
    f32 v10[4] __attribute__((aligned(16)));
    f32 h;
    f32 f1;
    f32 lo;
    f32 d;
    f32 r;
    f32 lim;
    f32 top;

    if ((p->flags & 0x10) == 0) {
        walker_gravity_turn(self, p, a3, t2);
    }
    lo = 0.0f;
    if ((p->flags & 0x10) == 0) {
        lo = moby_relative_yaw_abs(self, a3, t2);
    }
    if (p->turn_limit < lo) {
        qzero(v0);
    } else {
        d = vec_distance_us(self + 0x10, tgt);
        p->goal_distance = d;
        lim = p->stop_distance;
        if (d <= lim) {
            qzero(v0);
        } else {
            top = p->max_speed;
            r = sqrt_asm((d - lim + (d - lim)) * p->brake);
            if (top < r) {
                r = top;
            }
            moby_axis_vector(self, v0, r);
        }
    }
    vec_sub_ab(v10, v0, &p->velocity);
    moby_vec_set_vertical(self, v10, v10, 0.0f, t2);
    if (0.0f < vec3_dot_us(v0, &p->velocity)) {
        vec_clamp_length_us(v10, p->accel);
    } else {
        vec_clamp_length_us(v10, p->brake);
    }
    vec_add_ab(&p->velocity, &p->velocity, v10);
    p->speed = moby_vec_horizontal_length(self, &p->velocity, t2);
    if ((p->flags & 4) == 0) {
        f1 = gravity_height_at(self + 0x10);
        if (p->ground_z < f1) {
            moby_offset_along_gravity(self, &p->velocity, &p->velocity, p->gravity);
            if (p->ground_frames == 0) {
                p->status |= 0x20;
            }
        } else {
            h = vec_moby_space_z_us(self, &p->velocity, t2);
            if (p->ground_z - f1 < h) {
                h = p->ground_z - f1;
            } else if (h < 0.0f) {
                h = 0.0f;
            }
            approach_eased_speed_us(&h, p->ground_z - f1, 0.0111111114f, 0.0111111114f, 1.0f);
            moby_vec_set_vertical(self, &p->velocity, &p->velocity, h, t2);
        }
    }
}
/* localdecomp:end func_L01_00459208 */
