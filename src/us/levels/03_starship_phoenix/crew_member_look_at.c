#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vu0.h"

extern s32 timer_tick_us(s32 *);
extern f32 rand_range_us(f32, f32);
extern void crew_member_look_at_us(struct Moby *);

/* localdecomp:start func_L03_003AFB08 */
extern struct Hero hero_us;
extern f32 vec_distance_xy_us(void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern f32 vec_length_us(void *);
extern f32 angle_add_us(f32, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern f32 angle_sub_us(f32, f32);
extern f32 vec_length_xy_us(void *);
extern void joint_layer_drive(void *, void *, s32, f32, f32);

/* Aims a moby's head: picks a target (hero when close and in front, else a stored or random point),
 * computes yaw and pitch clamped to 70 and 30 degrees, and drives two joint layers with
 * joint_layer_drive. */
void crew_member_look_at_us(struct Moby *s) {
    struct CrewVars *t = s->pvar;
    f32 k1 = 0.02f;
    f32 k2 = 0.3f;
    f32 dir[4];
    f32 tgt[4];
    f32 pos[4];
    struct Hero *h;
    f32 ang;
    f32 pitch;
    f32 yaw;
    f32 dyaw;
    f32 dpitch;
    if (s->prev_seq == 1) {
        pitch = 0.0f;
        yaw = pitch;
        goto clamp;
    } else if (t->unk_124) {
        __asm__("lqc2 $vf2, %0\n\tlqc2 $vf1, %1" : : "m"(*(Vec4f *)&s->position), "m"(*(Vec4f *)&t->target) : "vf1","vf2");
    } else {
        if (vec_distance_xy_us(&s->position, &hero_us.pos) < 8.0f) {
            h = &hero_us;
            ang = fast_atan2_us(h->pickup_point.x - s->position.x, h->pickup_point.y - s->position.y);
            if (angle_between_us(s->rotation.z, ang) < DEG_TO_RAD(90.0f)) {
                if (vec_length_us(&hero_us.vel) > 0.01f) {
                    t->timer_114 = 120;
                } else {
                    timer_tick_us(&t->timer_114);
                }
                goto timer;
            }
        }
        if (t->timer_114 != 0) {
            t->timer_114 = 0;
            *(vu0_q *)&t->target = *(vu0_q *)&hero_us.pickup_point;
        }
    timer:
        if (timer_tick_us(&t->timer_118)) {
            t->timer_118 = (s32)rand_range_us(180.0f, 300.0f);
            dyaw = angle_add_us(s->rotation.z, rand_range_us(-90.0f, 90.0f) * DEG_TO_RAD(1.0f));
            dpitch = rand_range_us(0.0f, 30.0f) * DEG_TO_RAD(1.0f);
            dir_from_angles_us(&t->target, 6.0f, dyaw, dpitch);
            __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(*(Vec4f *)&t->target) : "m"(*(Vec4f *)&t->target), "m"(*(Vec4f *)&s->position) : "vf1","vf2");
        }
        if (t->timer_114 != 0) {
            k1 = 0.04f;
            *(vu0_q *)tgt = *(vu0_q *)&hero_us.pickup_point;
        } else {
            *(vu0_q *)tgt = *(vu0_q *)&t->target;
        }

        *(vu0_q *)pos = *(vu0_q *)&s->position;
        pos[2] += 2.0f;
        __asm__("lqc2 $vf1, %0\n\tlqc2 $vf2, %1" : : "m"(*(Vec4f *)tgt), "m"(*(Vec4f *)pos) : "vf1","vf2");
    }
    __asm__("vsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(*(Vec4f *)dir) : : "vf1","vf2");
        yaw = angle_sub_us(fast_atan2_us(dir[0], dir[1]), s->rotation.z);
        pitch = -fast_atan2_us(vec_length_xy_us(dir), dir[2]);
clamp:
        if (yaw > DEG_TO_RAD(70.0f)) yaw = DEG_TO_RAD(70.0f);
        else if (yaw < -DEG_TO_RAD(70.0f)) yaw = -DEG_TO_RAD(70.0f);
        if (pitch > DEG_TO_RAD(30.0f)) pitch = DEG_TO_RAD(30.0f);
        else if (pitch < -DEG_TO_RAD(30.0f)) pitch = -DEG_TO_RAD(30.0f);
        t->layer_0.target.z = yaw * 0.8f;
        t->layer_80.target.z = yaw * 0.2f;
        t->layer_0.target.y = pitch;
    joint_layer_drive(s, t, 0, k1, k2);
    joint_layer_drive(s, &t->layer_80, 1, k1, k2);
}
/* localdecomp:end func_L03_003AFB08 */
