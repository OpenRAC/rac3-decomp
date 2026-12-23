#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"

/* declared by functions of L03_003B11C8.c, which this file was cut from */
extern s32 timer_tick(void *);
extern f32 rand_range(f32, f32);
extern void crew_member_look_at(void *);

/* localdecomp:start func_L03_003B1520 */
#include "vu0.h"

extern u8 hero[];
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
    u8 *moby = moby_ptr;
    u8 *pvars;
    f32 spring = 0.02f;
    f32 max_step = 0.3f;
    f32 yaw;
    f32 pitch;
    vu0_v4 to_target;
    vu0_q qt, qp, qd;
    vu0_v4 target;
    vu0_v4 pos;

    pvars = *(u8 **)(moby + 0x68);
    if (moby[0x42] == 1) {
        yaw = 0.0f;
        pitch = yaw;
    } else {
        if (*(s32 *)(pvars + 0x124) != 0) {
            __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(*(vu0_v4 *)(moby + 0x10)));
            __asm__("lqc2 %0, %1" : "=j"(qt) : "m"(*(vu0_v4 *)(pvars + 0x100)));
        } else {
            if (vec_distance_xy(moby + 0x10, hero + 0x80) < 8.0f) {
                u8 *ratchet = hero;
                f32 ang = fast_atan2(*(f32 *)(ratchet + 0xE0) - *(f32 *)(moby + 0x10),
                                        *(f32 *)(ratchet + 0xE4) - *(f32 *)(moby + 0x14));
                if (angle_between(*(f32 *)(moby + 0xF8), ang) < 1.5707964f) {
                    if (vec_length(hero + 0x110) > 0.01f) {
                        *(s32 *)(pvars + 0x114) = 100;
                    } else {
                        timer_tick(pvars + 0x114);
                    }
                    goto timer;
                }
            }
            if (*(s32 *)(pvars + 0x114) != 0) {
                *(s32 *)(pvars + 0x114) = 0;
                *(vu0_q *)(pvars + 0x100) = *(vu0_q *)(hero + 0xE0);
            }
        timer:
            if (timer_tick(pvars + 0x118)) {
                f32 r = 6.0f;
                f32 h;
                f32 p;
                *(s32 *)(pvars + 0x118) = (rand_range(180.0f, 300.0f) * 5.0f + 2.0f) / r;
                h = angle_add(*(f32 *)(moby + 0xF8), rand_range(-90.0f, 90.0f) * 0.017453292f);
                p = rand_range(0.0f, 30.0f) * 0.017453292f;
                dir_from_angles(pvars + 0x100, r, h, p);
                vec_add_ab(pvars + 0x100, pvars + 0x100, moby + 0x10);
            }
            if (*(s32 *)(pvars + 0x114) != 0) {
                spring = 0.04f;
                max_step = 0.3f;
                *(vu0_q *)&target = *(vu0_q *)(hero + 0xE0);
            } else {
                *(vu0_q *)&target = *(vu0_q *)(pvars + 0x100);
            }
            *(vu0_q *)&pos = *(vu0_q *)(moby + 0x10);
            pos.z += 2.0f;
            __asm__("lqc2 %0, %1" : "=j"(qt) : "m"(target));
            __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(pos));
        }
        __asm__("vsub.xyz %0, %1, %2" : "=j"(qd) : "j"(qt), "j"(qp));
        __asm__("sqc2 %1, %0" : "=m"(to_target) : "j"(qd));
        yaw = angle_sub(fast_atan2(to_target.x, to_target.y), *(f32 *)(moby + 0xF8));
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
    *(f32 *)(pvars + 0x68) = yaw * 0.8f;
    *(f32 *)(pvars + 0xE8) = yaw * 0.2f;
    *(f32 *)(pvars + 0x64) = pitch;
    joint_layer_drive(moby, pvars, 0, spring * 1.44f, max_step * 1.44f);
    joint_layer_drive(moby, pvars + 0x80, 1, spring * 1.44f, max_step * 1.44f);
}
/* localdecomp:end func_L03_003B1520 */
