#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/shared_enemies_records.h"
#include "structs/shared_gameplay_records.h"

/*
 * NTSC-U version of `walker_frame_steer` in src/levels/shared/vehicles/walker_frame_step.c.
 * Constants changed from PAL to NTSC-U: 0.016 -> 0.0111111.
 */
#include "vu0.h"
extern void walker_frame_steer_us(u8 *, struct WalkerRecord *, struct GoalRecord *, s32, void *, void *, void *);
extern void vec_set_length_us(f32, void *, void *);
extern f32 vec3_dot_us(void *, void *);
#include "vu0.h"

/* localdecomp:start func_L01_0045A480 */

extern f32 func_L01_0045AD08_0045A480(char *, char *, vu0_v4 *, int);
extern f32 func_L01_0044E4B8_0045A480(u8 *, void *, void *);
extern f32 vec_distance_us(void *, void *);
extern void func_L01_0044DDA0_0045A480(u8 *, void *, f32);
extern void func_L01_0044DE28_0045A480(u8 *, void *, void *, f32, void *);
extern void vec_clamp_length_us(void *, f32);
extern f32 func_L01_0044DE78_0045A480(u8 *, void *, void *);
extern void func_L01_0044E108_0045A480(u8 *, void *, void *, f32);
extern f32 vec_moby_space_z_us(u8 *, u8 *, void *);
extern void approach_eased_speed_us(f32 *, f32, f32, f32, f32);

/* Steering for a walker in its own frame: turns towards direction, sets the wanted velocity
   (stopping short of goal), accelerates or brakes towards it and applies gravity or the landing.
   e and f are unused. */
void walker_frame_steer_us(u8 *a, struct WalkerRecord *o, struct GoalRecord *b, s32 c, void *e, void *f, void *mp) {
    vu0_v4 t;
    vu0_v4 u;
    f32 w;
    f32 d;
    f32 s;

    if (!(o->flags & 0x10)) {
        func_L01_0045AD08_0045A480(a, (char *)o, (vu0_v4 *)c, (int)mp);
    }
    d = 0.0f;
    if (!(o->flags & 0x10)) {
        d = func_L01_0044E4B8_0045A480(a, (void *)c, mp);
    }
    if (o->turn_limit < d) {
        qzero(&t);
        o->unk_9C |= 2;
    } else {
        o->unk_9C &= ~2;
        o->goal_distance = vec_distance_us(a + 0x10, b);
        if (o->goal_distance <= o->stop_distance) {
            qzero(&t);
        } else {
            s = sqrt_asm((o->goal_distance - o->stop_distance) * 2.0f * o->max_length2);
            if (o->max_speed < s) {
                s = o->max_speed;
            }
            func_L01_0044DDA0_0045A480(a, &t, s);
        }
        if (o->flags & 0x10) {
            vec_set_length_us(sqrt_asm((o->goal_distance - o->stop_distance) * 2.0f * o->max_length2), &t, (void *)c);
        }
    }
    vec_sub_ab(&u, &t, &o->height);
    func_L01_0044DE28_0045A480(a, &u, &u, 0.0f, mp);
    if (0.0f < vec3_dot_us(&t, &o->height)) {
        vec_clamp_length_us(&u, o->max_length);
    } else {
        vec_clamp_length_us(&u, o->max_length2);
    }
    vec_add_ab(&o->height, &o->height, &u);
    o->moved = func_L01_0044DE78_0045A480(a, &o->height, mp);
    if (!(o->flags & 4)) {
        if (o->ground_z < 0.0f) {
            func_L01_0044E108_0045A480(a, &o->height, &o->height, o->unk_2C);
            if (o->counter == 0) {
                o->unk_94 |= 0x20;
            }
        } else {
            w = vec_moby_space_z_us(a, &o->height, mp);
            if (o->ground_z < w) {
                w = o->ground_z;
            } else if (w < 0.0f) {
                w = 0.0f;
            }
            approach_eased_speed_us(&w, o->ground_z, 0.0111111114f, 0.0111111114f, 1.0f);
            func_L01_0044DE28_0045A480(a, &o->height, &o->height, w, mp);
        }
    }
}
/* localdecomp:end func_L01_0045A480 */
