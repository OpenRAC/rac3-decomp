#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"
#include "structs/shared_gameplay_records.h"

#include "vu0.h"

/* localdecomp:start func_L01_00458F98 */
extern struct WalkerRecord *moby_get_walker(struct Moby *);
extern f32 fast_atan2_us(f32, f32);
extern f32 moby_anim_frame_number(void *);
extern void walker_turn_towards(void *, f32);
extern void walker_move_by(struct Moby *, void *);
extern s32 quadratic_solve(f32 *, f32 *, f32, f32, f32);
extern void walker_step_in_place_yaw(void *, f32);

extern s32 D_L01_001DFBC0_00458F98;

/* Runs a walker's jump against its animation: between the two outer frames it moves and falls,
   and sets the animation speed so the middle frame meets the apex and the last one the landing.
   Returns 1 and stops it once the animation's end bit is set. */
s32 walker_jump_step_us(struct Moby *a0, f32 a, f32 b, f32 c) {
    struct WalkerRecord *s;
    f32 ang;
    f32 cur;
    f32 t;
    f32 v;
    f32 out[2];
    s32 r;

    s = moby_get_walker(a0);
    if (s == 0) {
        return 0;
    }
    ang = fast_atan2_us(s->velocity.x, s->velocity.y);
    cur = moby_anim_frame_number(a0);
    if (a0->prev_seq == a0->cur_seq && a <= cur && cur <= c) {
        if (!(s->flags & 0x10)) {
            walker_turn_towards(a0, ang);
        }
        s->velocity.z = s->velocity.z - s->gravity;
        walker_move_by(a0, &s->velocity);
        if (0.0f < s->velocity.z) {
            a0->anim_speed = (b - cur) * 2.0f / (s->velocity.z / s->gravity);
        } else if (a0->position.z > s->ground_z) {
            r = quadratic_solve(&out[0], &out[1], s->gravity * -0.5f,
                                  s->velocity.z - s->gravity * -0.5f,
                                  a0->position.z - s->ground_z);
            t = 600.0f;
            if (r > 0) {
                v = out[0];
                if (0.0f < v && v < 60.0f) {
                    t = v;
                }
            }
            a0->anim_speed = (c - cur) * 2.0f / t;
        } else {
            a0->position.z = s->ground_z;
            a0->anim_speed = 1.0f;
        }
        if (a0->anim_speed > 5.0f) {
            a0->anim_speed = 5.0f;
        } else if (a0->anim_speed < 0.0f) {
            a0->anim_speed = 0.0f;
        }
    } else if (a <= 0.0f || a < cur) {
        walker_step_in_place_yaw(a0, ang);
        a0->anim_speed = 1.0f;
    }
    s->last_frame = D_L01_001DFBC0_00458F98;
    if (a0->anim_flags & 2) {
        qzero(&s->velocity);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00458F98 */
