#include "common.h"
#include "names/levels/data_24.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L24_003A4E60 */
#include "vu0.h"
extern u8 collision_result[];
extern f32 collision_hit_point[];
extern f32 mover_ground_follow_rate;
__asm__(".extern D_L24_001DE268, 4");
extern f32 vec_length(void *);
extern f32 vec3_dot(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 approach_eased(f32 *, f32, void *, f32, f32, f32);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern s32 mover_collides_with(void *, void *, u8);
extern f32 fast_atan2(f32, f32);
extern s32 ground_probe(void *, s32, s32, f32, f32);
extern f32 angle_approach(void *, void *, s32, f32, f32, f32, f32);
extern f32 angle_wrap_front(f32);

/* Moves a moby one frame towards a target point with its mover block: eases the speed, pushes it
   out of walls, keeps it on the ground or lets it fall, and turns it to face the way it goes (or
   the given angle if it is above -1e12). Returns flags: 4 arrived, 1 moving, 0x10 stopped, 2
   pushed by an obstacle, 8 no ground. */
s32 mover_step(u8 *mover, u8 *moby, f32 *target, f32 facing_yaw) {
    f32 to_target[4] __attribute__((aligned(16)));
    f32 new_pos[4] __attribute__((aligned(16)));
    f32 t1[4] __attribute__((aligned(16)));
    f32 t2[4] __attribute__((aligned(16)));
    f32 push[4] __attribute__((aligned(16)));
    f32 w[4] __attribute__((aligned(16)));
    f32 step[2];
    s32 flags = 0;
    f32 old_vz;
    f32 distance;
    f32 speed;
    f32 s;
    f32 face_yaw;
    f32 zero;

    old_vz = *(f32 *)(mover + 0x8);
    *(f32 *)(mover + 0x8) = 0.0f;
    vec_sub_ab(to_target, target, moby + 0x10);
    to_target[2] = 0.0f;
    if (fabs_asm(to_target[0]) < *(f32 *)(mover + 0x54) && fabs_asm(to_target[1]) < *(f32 *)(mover + 0x54)) {
        *(f32 *)(mover + 0x4C) = 0.0f;
        return 4;
    }
    distance = vec_length(to_target);
    speed = vec_length(mover);
    vec_set_length(to_target, to_target, 1.0f);
    step[1] = speed * *(f32 *)(mover + 0x58) + vec3_dot(mover, to_target) * (1.0f - *(f32 *)(mover + 0x58));
    step[0] = 0.0f;
    approach_eased(&step[0], distance, &step[1], *(f32 *)(mover + 0x14), *(f32 *)(mover + 0x18), *(f32 *)(mover + 0x10));
    if (distance < *(f32 *)(mover + 0x10) ? distance < step[0] : *(f32 *)(mover + 0x10) < step[0]) {
        step[0] = distance < *(f32 *)(mover + 0x10) ? distance : *(f32 *)(mover + 0x10);
    }
    qzero(push);
    *(f32 *)(mover + 0x4C) = step[0];
    vec_set_length(mover, to_target, step[1]);
    vec_add_ab(new_pos, moby + 0x10, mover);
    zero = 0.0f;
    if (zero < *(f32 *)(mover + 0x30)) {
        *(vu0_q *)t1 = *(vu0_q *)new_pos;
        t1[2] += *(f32 *)(mover + 0x34);
        if (coll_sphere_push(t1, 0x10, moby, *(f32 *)(mover + 0x30)) != 0) {
            u8 *g = collision_result;
            if (mover_collides_with(*(void **)(g + 0x18), *(void **)(mover + 0x50), mover[0x5C]) != 0) {
                vec_sub_ba(push, g + 0x30, new_pos);
                push[2] = zero;
                vec_add_ab(new_pos, new_pos, push);
            }
        }
    }
    /* A second body sphere at another height, tested the same way. */
    if (0.0f < *(f32 *)(mover + 0x38)) {
        *(vu0_q *)t2 = *(vu0_q *)new_pos;
        t2[2] += *(f32 *)(mover + 0x3C);
        if (coll_sphere_push(t2, 0x10, moby, *(f32 *)(mover + 0x38)) != 0) {
            u8 *g = collision_result;
            if (mover_collides_with(*(void **)(g + 0x18), *(void **)(mover + 0x50), mover[0x5C]) != 0) {
                vec_sub_ba(w, g + 0x30, new_pos);
                w[2] = zero;
                vec_add_ba(push, push, w);
                vec_add_ab(new_pos, new_pos, w);
            }
        }
    }
    if (fabs_asm(push[0]) >= *(f32 *)(mover + 0x54) || fabs_asm(push[1]) >= *(f32 *)(mover + 0x54)) {
        flags = 2;
        *(f32 *)(mover + 0x48) = fast_atan2(push[0], push[1]);
    }
    if (ground_probe(new_pos, 0, 0, *(f32 *)(mover + 0x40), *(f32 *)(mover + 0x44)) != 0 || mover[0x5D] != 0) {
        new_pos[2] = *(f32 *)(moby + 0x18) + (collision_hit_point[2] - *(f32 *)(moby + 0x18)) * mover_ground_follow_rate;
        vec_sub_ba(w, new_pos, moby + 0x10);
        w[2] = 0.0f;
        vec_set_length(w, w, 1.0f);
        s = vec3_dot(w, mover);
        if (fabs_asm(step[1]) < s) {
            s = fabs_asm(step[1]);
        } else if (s < -fabs_asm(step[1])) {
            s = -fabs_asm(step[1]);
        }
        vec_set_length(mover, mover, s);
        if (fabs_asm(s) < *(f32 *)(mover + 0x54)) {
            flags |= 0x10;
        } else {
            flags |= 1;
        }
        if (facing_yaw <= -1.0e12f) {
            if (fabs_asm(*(f32 *)(mover + 0x0)) >= *(f32 *)(mover + 0x54) || fabs_asm(*(f32 *)(mover + 0x4)) >= *(f32 *)(mover + 0x54)) {
                face_yaw = fast_atan2(*(f32 *)(mover + 0x0), *(f32 *)(mover + 0x4));
            } else {
                face_yaw = fast_atan2(to_target[0], to_target[1]);
            }
        } else {
            face_yaw = angle_wrap_front(facing_yaw);
        }
        if (fabs_asm(*(f32 *)(mover + 0x24)) >= *(f32 *)(mover + 0x54)) {
            angle_approach(moby + 0xF8, mover + 0x20, 0, face_yaw, *(f32 *)(mover + 0x28), *(f32 *)(mover + 0x2C), *(f32 *)(mover + 0x24));
        } else {
            *(f32 *)(mover + 0x20) = 0.0f;
        }
        *(vu0_q *)(moby + 0x10) = *(vu0_q *)new_pos;
    } else {
        if (ground_probe(moby + 0x10, 0, 0, *(f32 *)(mover + 0x40), *(f32 *)(mover + 0x44)) == 0) {
            *(f32 *)(mover + 0x8) = old_vz - *(f32 *)(mover + 0x1C);
            vec_add_ba(moby + 0x10, moby + 0x10, mover);
        }
        flags |= 8;
    }
    return flags;
}
/* localdecomp:end func_L24_003A4E60 */
