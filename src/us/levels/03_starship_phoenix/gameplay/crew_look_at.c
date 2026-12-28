#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L03_003ADEE8 */
#include "vu0.h"
#include "structs/hero.h"
extern struct Hero hero_us;
f32 vec_distance_xy_us(void *, void *);
f32 fast_atan2_us(f32, f32);
f32 angle_between_us(f32, f32);
f32 vec_length_us(void *);
void timer_tick_us();
f32 rand_range_us(f32, f32);
f32 angle_add_us(f32, f32);
f32 angle_sub_us(f32, f32);
f32 vec_length_xy_us(void *);
void dir_from_angles_us(void *, f32, f32, f32);
void joint_layer_drive(void *, void *, s32, f32, f32);

/* Turns the character's head and upper body. It looks at a forced point, at the hero when he is
   close and in front, or at a random point picked every few seconds, within angle limits. */
void crew_look_at_us(struct Moby *self) {
    struct Moby *a = self;
    CrewHeadPvars *p = a->pvar;
    vu0_v4 d;
    vu0_q qa, qb;
    vu0_v4 tgt;
    vu0_v4 pos;
    f32 pitch, yaw, r, e;
    f32 s1 = 0.02f;
    f32 s2 = 0.3f;

    if (a->prev_seq == 1) {
        pitch = 0.0f;
        yaw = pitch;
    } else {
        if (p->unk_144 != 0) {
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(a->position));
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(p->unk_100));
        } else {
            if (vec_distance_xy_us(&a->position, &hero_us.pos) < 8.0f &&
                angle_between_us(a->rotation.z, fast_atan2_us(hero_us.pickup_point.x - a->position.x, hero_us.pickup_point.y - a->position.y)) < DEG_TO_RAD(90.0f)) {
                if (0.01f < vec_length_us(&hero_us.vel)) {
                    p->timer = 120;
                } else {
                    timer_tick_us(&p->timer);
                }
            } else if (p->timer != 0) {
                p->timer = 0;
                p->unk_100 = *(vu0_v4 *)&hero_us.pickup_point;
            }
            if (((s32 (*)(s32 *))timer_tick_us)(&p->unk_118)) {
                p->unk_118 = rand_range_us(180.0f, 300.0f);
                r = angle_add_us(a->rotation.z, rand_range_us(-90.0f, 90.0f) * DEG_TO_RAD(1.0f));
                e = rand_range_us(0.0f, 30.0f) * DEG_TO_RAD(1.0f);
                dir_from_angles_us(&p->unk_100, 6.0f, r, e);
                vec_add_ab(&p->unk_100, &p->unk_100, &a->position);
            }
            if (p->timer != 0) {
                s1 = 0.04f;
                s2 = 0.3f;
                tgt = *(vu0_v4 *)&hero_us.pickup_point;
            } else {
                tgt = p->unk_100;
            }
            pos = a->position;
            pos.z += 2.0f;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(tgt));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(pos));
        }
        __asm__("vsub.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(d) : "j"(qa));
        yaw = angle_sub_us(fast_atan2_us(d.x, d.y), a->rotation.z);
        pitch = -fast_atan2_us(vec_length_xy_us(&d), d.z);
    }
    if (yaw > DEG_TO_RAD(70.0f)) {
        yaw = DEG_TO_RAD(70.0f);
    } else if (yaw < -DEG_TO_RAD(70.0f)) {
        yaw = -DEG_TO_RAD(70.0f);
    }
    if (pitch > DEG_TO_RAD(5.0f)) {
        pitch = DEG_TO_RAD(5.0f);
    } else if (pitch < -DEG_TO_RAD(30.0f)) {
        pitch = -DEG_TO_RAD(30.0f);
    }
    p->unk_68 = yaw * 0.8f;
    p->unk_E8 = yaw * 0.2f;
    p->pitch = pitch;
    joint_layer_drive(a, p, 0, s1, s2);
    joint_layer_drive(a, p->layer, 1, s1, s2);
}
/* localdecomp:end func_L03_003ADEE8 */
