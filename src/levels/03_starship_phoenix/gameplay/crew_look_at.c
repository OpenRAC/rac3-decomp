#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"


/* localdecomp:start func_L03_003AF848 */
#include "vu0.h"
#include "structs/hero.h"
extern struct Hero hero;
f32 vec_distance_xy(void *, void *);
f32 fast_atan2(f32, f32);
f32 angle_between(f32, f32);
f32 vec_length(void *);
void timer_tick();
f32 rand_range(f32, f32);
f32 angle_add(f32, f32);
f32 angle_sub(f32, f32);
f32 vec_length_xy(void *);
void dir_from_angles(void *, f32, f32, f32);
void joint_layer_drive(void *, void *, s32, f32, f32);

/* Turns the character's head and upper body. It looks at a forced point, at the hero when he is
   close and in front, or at a random point picked every few seconds, within angle limits. */
void crew_look_at(struct Moby *moby_ptr) {
    struct Moby *moby = moby_ptr;
    CrewHeadPvars *pvars = moby->pvar;
    vu0_v4 to_target;
    vu0_q qa, qb;
    vu0_v4 target;
    vu0_v4 eye_pos;
    f32 pitch, yaw, rand_yaw, rand_pitch;
    f32 spring = 0.02f;
    f32 max_step = 0.3f;

    if (moby->prev_seq == 1) {
        pitch = 0.0f;
        yaw = pitch;
    } else {
        if (pvars->unk_144 != 0) {
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(moby->position));
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(pvars->unk_100));
        } else {
            if (vec_distance_xy(&moby->position, &hero.pos) < 8.0f &&
                angle_between(moby->rotation.z, fast_atan2(hero.pickup_point.x - moby->position.x, hero.pickup_point.y - moby->position.y)) < 1.5707964f) {
                if (0.01f < vec_length(&hero.vel)) {
                    pvars->unk_114 = 100;
                } else {
                    timer_tick(&pvars->unk_114);
                }
            } else if (pvars->unk_114 != 0) {
                pvars->unk_114 = 0;
                pvars->unk_100 = *(vu0_v4 *)&hero.pickup_point;
            }
            if (((s32 (*)(s32 *))timer_tick)(&pvars->unk_118)) {
                pvars->unk_118 = (rand_range(180.0f, 300.0f) * 5.0f + 2.0f) / 6.0f;
                rand_yaw = angle_add(moby->rotation.z, rand_range(-90.0f, 90.0f) * 0.017453292f);
                rand_pitch = rand_range(0.0f, 30.0f) * 0.017453292f;
                dir_from_angles(&pvars->unk_100, 6.0f, rand_yaw, rand_pitch);
                vec_add_ab(&pvars->unk_100, &pvars->unk_100, &moby->position);
            }
            if (pvars->unk_114 != 0) {
                spring = 0.04f;
                max_step = 0.3f;
                target = *(vu0_v4 *)&hero.pickup_point;
            } else {
                target = pvars->unk_100;
            }
            eye_pos = moby->position;
            eye_pos.z += 2.0f;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(target));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(eye_pos));
        }
        __asm__("vsub.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(to_target) : "j"(qa));
        yaw = angle_sub(fast_atan2(to_target.x, to_target.y), moby->rotation.z);
        pitch = -fast_atan2(vec_length_xy(&to_target), to_target.z);
    }
    if (yaw > 1.2217305f) {
        yaw = 1.2217305f;
    } else if (yaw < -1.2217305f) {
        yaw = -1.2217305f;
    }
    if (pitch > 0.08726646f) {
        pitch = 0.08726646f;
    } else if (pitch < -0.5235988f) {
        pitch = -0.5235988f;
    }
    pvars->unk_68 = yaw * 0.8f;
    pvars->unk_E8 = yaw * 0.2f;
    pvars->pitch = pitch;
    joint_layer_drive(moby, pvars, 0, spring * 1.44f, max_step * 1.44f);
    joint_layer_drive(moby, pvars->layer, 1, spring * 1.44f, max_step * 1.44f);
}
/* localdecomp:end func_L03_003AF848 */


