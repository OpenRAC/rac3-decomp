#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_moby.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "common.h"

/* localdecomp:start func_L03_003B06A0 */
#include "vu0.h"

extern struct Hero hero_us;
extern u8 hero_pickup_point_us[];
extern f32 vec_distance_xy_us(void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern f32 vec_length_us(void *);
extern s32 timer_tick_us(void *);
extern f32 angle_sub_us(f32, f32);
extern f32 vec_length_xy_us(void *);
extern void joint_layer_drive(void *, void *, s32, f32, f32);

/* PROVISIONAL, VU0 j-constraint form. Both paths share the vector subtraction. */
static __inline__ void aim_load_target_003B2158(vu0_q *x, vu0_q *y, const void *a, const void *b) {
    __asm__("lqc2 %1, %3\n\tlqc2 %0, %2"
            : "=j"(*x), "=j"(*y) : "m"(*(const vu0_v4 *)a), "m"(*(const vu0_v4 *)b));
}

static __inline__ void aim_load_adjusted_003B2158(vu0_q *x, vu0_q *y, const void *a, const void *b) {
    __asm__("lqc2 %0, %2\n\tlqc2 %1, %3"
            : "=j"(*x), "=j"(*y) : "m"(*(const vu0_v4 *)a), "m"(*(const vu0_v4 *)b));
}

/* Turns the character's head and neck toward a look target: the point in pvars if forced, else
   the hero while he has recently moved close in front, else straight ahead. Yaw is limited to 70
   degrees and pitch to 30. */
void moby_look_at_hero_us(void *arg) {
    struct Moby *s = arg;
    struct MobyLookAtHeroVars *t;
    f32 k1;
    f32 k2;
    f32 dir[4];
    f32 tgt[4];
    f32 pos[4];
    f32 ang;
    f32 yaw;
    f32 pitch;

    t = s->pvar;
    k1 = 0.02f;
    k2 = 0.3f;
    if (s->prev_seq == 2) {
        yaw = 0.0f;
        pitch = yaw;
    } else {
        vu0_q x, y, result;
        if (t->unk_128 != 0) {
            aim_load_target_003B2158(&x, &y, &t->unk_100, &s->position);
        } else {
            if (vec_distance_xy_us(&s->position, &hero_us.pos) < 8.0f) {
                ang = fast_atan2_us(hero_us.pickup_point.x - s->position.x, hero_us.pickup_point.y - s->position.y);
                if (angle_between_us(s->rotation.z, ang) < DEG_TO_RAD(90.0f)) {
                    if (vec_length_us(&hero_us.vel) > 0.01f) {
                        t->timer = 120;
                    } else {
                        timer_tick_us(&t->timer);
                    }
                    goto timer;
                }
            }
            if (t->timer != 0) {
                t->timer = 0;
                *(vu0_q *)&t->unk_100 = *(vu0_q *)hero_pickup_point_us;
            }
        timer:
            if (timer_tick_us(t->unk_118)) {
                vec_add_ab(&t->unk_100, &s->position, s->matrix);
            }
            if (t->timer != 0) {
                k1 = 0.04f;
                k2 = 0.3f;
                *(vu0_q *)tgt = *(vu0_q *)hero_pickup_point_us;
            } else {
                *(vu0_q *)tgt = *(vu0_q *)&t->unk_100;
            }
            *(vu0_q *)pos = *(vu0_q *)&s->position;
            pos[2] += 2.0f;
            aim_load_adjusted_003B2158(&x, &y, tgt, pos);
        }
        __asm__("vsub.xyz %0, %1, %2" : "=j"(result) : "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)dir) : "j"(result));
        yaw = angle_sub_us(fast_atan2_us(dir[0], dir[1]), s->rotation.z);
        pitch = -fast_atan2_us(vec_length_xy_us(dir), dir[2]);
    }
    if (yaw > DEG_TO_RAD(70.0f)) {
        yaw = DEG_TO_RAD(70.0f);
    } else if (yaw < -DEG_TO_RAD(70.0f)) {
        yaw = -DEG_TO_RAD(70.0f);
    }
    if (pitch > DEG_TO_RAD(30.0f)) {
        pitch = DEG_TO_RAD(30.0f);
    } else if (pitch < -DEG_TO_RAD(30.0f)) {
        pitch = -DEG_TO_RAD(30.0f);
    }
    t->layer_0.target.z = yaw * 0.8f;
    t->layer_80.target.z = yaw * 0.2f;
    t->layer_0.target.y = pitch;
    joint_layer_drive(s, t, 0, k1, k2);
    joint_layer_drive(s, &t->layer_80, 1, k1, k2);
}
/* localdecomp:end func_L03_003B06A0 */
