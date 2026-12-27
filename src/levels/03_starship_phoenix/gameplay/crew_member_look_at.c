#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "pvars/starship_phoenix.h"
#include "structs/hero.h"
#include "structs/moby.h"

/* declared by functions of L03_003B11C8.c, which this file was cut from */
extern s32 timer_tick(void *);
extern f32 rand_range(f32, f32);
extern void crew_member_look_at(void *);

/* localdecomp:start func_L03_003B1520 */
#include "vu0.h"

extern struct Hero hero;
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 vec_length(void *);
extern f32 angle_add(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 vec_length_xy(void *);
extern void joint_layer_drive(void *, void *, s32, f32, f32);

/* Turns the character's head and upper body towards a forced point, the hero when close and in
   front, or a random point picked every few seconds, within angle limits. */
void crew_member_look_at(void *moby_ptr) {
    struct Moby *moby = moby_ptr;
    struct CrewMemberLookVars *pvars;
    f32 spring = 0.02f;
    f32 max_step = 0.3f;
    f32 yaw;
    f32 pitch;
    vu0_v4 to_target;
    vu0_q qt, qp, qd;
    vu0_v4 target;
    vu0_v4 pos;

    pvars = moby->pvar;
    if (moby->prev_seq == 1) {
        yaw = 0.0f;
        pitch = yaw;
    } else {
        if (pvars->unk_124 != 0) {
            __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(moby->position));
            __asm__("lqc2 %0, %1" : "=j"(qt) : "m"(pvars->target));
        } else {
            if (vec_distance_xy(&moby->position, &hero.pos) < 8.0f) {
                struct Hero *ratchet = &hero;
                f32 ang = fast_atan2(ratchet->pickup_point.x - moby->position.x,
                                        ratchet->pickup_point.y - moby->position.y);
                if (angle_between(moby->rotation.z, ang) < 1.5707964f) {
                    if (vec_length(&hero.vel) > 0.01f) {
                        pvars->timer_114 = 100;
                    } else {
                        timer_tick(&pvars->timer_114);
                    }
                    goto timer;
                }
            }
            if (pvars->timer_114 != 0) {
                pvars->timer_114 = 0;
                *(vu0_q *)&pvars->target = *(vu0_q *)&hero.pickup_point;
            }
        timer:
            if (timer_tick(&pvars->timer_118)) {
                f32 r = 6.0f;
                f32 h;
                f32 p;
                pvars->timer_118 = (rand_range(180.0f, 300.0f) * 5.0f + 2.0f) / r;
                h = angle_add(moby->rotation.z, rand_range(-90.0f, 90.0f) * 0.017453292f);
                p = rand_range(0.0f, 30.0f) * 0.017453292f;
                dir_from_angles(&pvars->target, r, h, p);
                vec_add_ab(&pvars->target, &pvars->target, &moby->position);
            }
            if (pvars->timer_114 != 0) {
                spring = 0.04f;
                max_step = 0.3f;
                *(vu0_q *)&target = *(vu0_q *)&hero.pickup_point;
            } else {
                target = pvars->target;
            }
            pos = moby->position;
            pos.z += 2.0f;
            __asm__("lqc2 %0, %1" : "=j"(qt) : "m"(target));
            __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(pos));
        }
        __asm__("vsub.xyz %0, %1, %2" : "=j"(qd) : "j"(qt), "j"(qp));
        __asm__("sqc2 %1, %0" : "=m"(to_target) : "j"(qd));
        yaw = angle_sub(fast_atan2(to_target.x, to_target.y), moby->rotation.z);
        pitch = -fast_atan2(vec_length_xy(&to_target), to_target.z);
    }
    if (yaw > 1.2217305f) {
        yaw = 1.2217305f;
    } else if (yaw < -1.2217305f) {
        yaw = -1.2217305f;
    }
    if (pitch > 0.5235988f) {
        pitch = 0.5235988f;
    } else if (pitch < -0.5235988f) {
        pitch = -0.5235988f;
    }
    pvars->layer_0.target.z = yaw * 0.8f;
    pvars->layer_80.target.z = yaw * 0.2f;
    pvars->layer_0.target.y = pitch;
    joint_layer_drive(moby, pvars, 0, spring * 1.44f, max_step * 1.44f);
    joint_layer_drive(moby, &pvars->layer_80, 1, spring * 1.44f, max_step * 1.44f);
}
/* localdecomp:end func_L03_003B1520 */
