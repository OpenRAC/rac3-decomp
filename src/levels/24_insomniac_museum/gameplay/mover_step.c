#include "common.h"
#include "names/levels/data_24.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"
#include "structs/insomniac_museum_records.h"
#include "structs/moby.h"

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
extern s32 func_L24_0042C1C8(void *, s32, s32, f32, f32);
extern f32 angle_approach(void *, void *, s32, f32, f32, f32, f32);
extern f32 angle_wrap_front(f32);

/* Moves a moby one frame towards a target point with its mover block: eases the speed, pushes it
   out of walls, keeps it on the ground or lets it fall, and turns it to face the way it goes (or
   the given angle if it is above -1e12). Returns flags: 4 arrived, 1 moving, 0x10 stopped, 2
   pushed by an obstacle, 8 no ground. */
s32 mover_step(struct MoverStepRecord *mover, struct Moby *moby, f32 *target, f32 facing_yaw) {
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

    old_vz = mover->unk_00.z;
    mover->unk_00.z = 0.0f;
    vec_sub_ab(to_target, target, &moby->position);
    to_target[2] = 0.0f;
    if (fabs_asm(to_target[0]) < mover->unk_54 && fabs_asm(to_target[1]) < mover->unk_54) {
        mover->unk_4C = 0.0f;
        return 4;
    }
    distance = vec_length(to_target);
    speed = vec_length(mover);
    vec_set_length(to_target, to_target, 1.0f);
    step[1] = speed * mover->unk_58 + vec3_dot(mover, to_target) * (1.0f - mover->unk_58);
    step[0] = 0.0f;
    approach_eased(&step[0], distance, &step[1], mover->accel2, mover->decel, mover->max_speed);
    if (distance < mover->max_speed ? distance < step[0] : mover->max_speed < step[0]) {
        step[0] = distance < mover->max_speed ? distance : mover->max_speed;
    }
    qzero(push);
    mover->unk_4C = step[0];
    vec_set_length(mover, to_target, step[1]);
    vec_add_ab(new_pos, &moby->position, mover);
    zero = 0.0f;
    if (zero < mover->unk_30) {
        *(vu0_q *)t1 = *(vu0_q *)new_pos;
        t1[2] += mover->unk_34;
        if (coll_sphere_push(t1, 0x10, moby, mover->unk_30) != 0) {
            struct HomingMissileHit *g = collision_result;
            if (mover_collides_with(g->touched, mover->ignored, mover->mode2) != 0) {
                vec_sub_ba(push, &g->unk_30, new_pos);
                push[2] = zero;
                vec_add_ab(new_pos, new_pos, push);
            }
        }
    }
    /* A second body sphere at another height, tested the same way. */
    if (0.0f < mover->unk_38) {
        *(vu0_q *)t2 = *(vu0_q *)new_pos;
        t2[2] += mover->unk_3C;
        if (coll_sphere_push(t2, 0x10, moby, mover->unk_38) != 0) {
            struct HomingMissileHit *g = collision_result;
            if (mover_collides_with(g->touched, mover->ignored, mover->mode2) != 0) {
                vec_sub_ba(w, &g->unk_30, new_pos);
                w[2] = zero;
                vec_add_ba(push, push, w);
                vec_add_ab(new_pos, new_pos, w);
            }
        }
    }
    if (fabs_asm(push[0]) >= mover->unk_54 || fabs_asm(push[1]) >= mover->unk_54) {
        flags = 2;
        mover->angle = fast_atan2(push[0], push[1]);
    }
    if (func_L24_0042C1C8(new_pos, 0, 0, mover->above, mover->below) != 0 || mover->unk_5D != 0) {
        new_pos[2] = moby->position.z + (collision_hit_point[2] - moby->position.z) * mover_ground_follow_rate;
        vec_sub_ba(w, new_pos, &moby->position);
        w[2] = 0.0f;
        vec_set_length(w, w, 1.0f);
        s = vec3_dot(w, mover);
        if (fabs_asm(step[1]) < s) {
            s = fabs_asm(step[1]);
        } else if (s < -fabs_asm(step[1])) {
            s = -fabs_asm(step[1]);
        }
        vec_set_length(mover, mover, s);
        if (fabs_asm(s) < mover->unk_54) {
            flags |= 0x10;
        } else {
            flags |= 1;
        }
        if (facing_yaw <= -1.0e12f) {
            if (fabs_asm(mover->unk_00.x) >= mover->unk_54 || fabs_asm(mover->unk_00.y) >= mover->unk_54) {
                face_yaw = fast_atan2(mover->unk_00.x, mover->unk_00.y);
            } else {
                face_yaw = fast_atan2(to_target[0], to_target[1]);
            }
        } else {
            face_yaw = angle_wrap_front(facing_yaw);
        }
        if (fabs_asm(mover->mode) >= mover->unk_54) {
            angle_approach(&moby->rotation.z, &mover->rate, 0, face_yaw, mover->accel, mover->top, mover->mode);
        } else {
            mover->rate = 0.0f;
        }
        *(vu0_q *)&moby->position = *(vu0_q *)new_pos;
    } else {
        if (func_L24_0042C1C8(&moby->position, 0, 0, mover->above, mover->below) == 0) {
            mover->unk_00.z = old_vz - mover->unk_1C;
            vec_add_ba(&moby->position, &moby->position, mover);
        }
        flags |= 8;
    }
    return flags;
}
/* localdecomp:end func_L24_003A4E60 */
