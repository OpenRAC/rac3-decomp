#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/math_types.h"
#include "structs/moby.h"


/* localdecomp:start func_L23_003B22B0 */
extern f32 D_L23_001DE328_003B22B0[] __attribute__((section(".sdata")));
__asm__(".extern D_L23_001DE328_003B22B0, 4");
extern f32 D_L23_001DE338_003B22B0[] __attribute__((section(".sdata")));
__asm__(".extern D_L23_001DE338_003B22B0, 4");
extern f32 holostar_boss_turn_speeds_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L23_001DE348, 4");
extern f32 holostar_boss_turn_accelerations_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L23_001DE358, 4");
extern void walker_set_params(void *, f32, f32, f32, f32);
extern f32 approach_eased_us(f32 *, void *, f32, f32, f32, f32);
extern s32 holostar_boss_pick_path_goal(u8 *, s32, f32 *, void *, void *, s32);
extern void walker_step(void *, void *, f32);
extern s32 walker_turn_towards(void *, f32);
extern f32 dist2_xy(void *a, void *b);
extern void walker_step_in_place_yaw(void *, f32);
extern void walker_step_facing_point(void *, void *);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern f32 vec_length_us(f32 *);
extern void vec_scale_us(void *, void *, f32);
extern f32 angle_approach(u8 *a0, u8 *a1, f32 f12, f32 f13, f32 f14, f32 f15, s32 a2);

/* Moves the boss towards target in one of four movement modes, facing yaw. Mode 3 flies with a
   slowly changing height and routes around obstacles along a path; the other modes walk on the
   ground. Mode 0 turns in place. */
void holostar_boss_move_us(struct Moby *m, vu0_v4 *target, s32 mode, f32 speed)
{
    HolostarBossMoveVars *v = m->pvar;
    vu0_v4 t;
    f32 d;

    v->unk_300 = mode;
    walker_set_params(m, D_L23_001DE338_003B22B0[mode], D_L23_001DE328_003B22B0[mode], holostar_boss_turn_accelerations_us[mode], holostar_boss_turn_speeds_us[mode]);
    if (v->unk_300 == 3) {
        v->walker.flags |= 0x514;
        v->walker.step_up = 20.0f;
        v->walker.gravity = 0.0f;
        v->walker.step_down = 20.0f;
        v->walker.max_slope = DEG_TO_RAD(90.0f);
        v->vel_x -= 0.0027222224f;
        approach_eased_us(&v->pos_x, &v->vel_x, v->target, 0.0055555557f, 0.0055555557f, 0.33333334f);
        target->z = v->unk_378 + v->pos_x;
    } else {
        v->walker.flags &= ~0x514;
        v->walker.gravity = 0.0027222224f;
        v->walker.step_up = 1.5f;
        v->walker.step_down = 1.5f;
        v->walker.max_slope = DEG_TO_RAD(80.0f);
    }
    t = *target;
    if (v->unk_300 == 3) {
        holostar_boss_pick_path_goal((u8 *)m, v->path_index, &t.x, v->saved_goal, v->saved_node, 0);
        walker_step(m, &t, speed);
        walker_turn_towards(m, speed);
    } else {
        if (mode == 0 || dist2_xy(&m->position, target) < v->walker.stop_distance * v->walker.stop_distance) {
            walker_step_in_place_yaw(m, speed);
        } else {
            walker_step_facing_point(m, &t);
        }
        if (0.0f < v->walker.velocity.z) {
            v->walker.velocity.z = 0.0f;
        }
        m->position.z = raycast_down_height_us(&m->position, 0, 0, 0.5f);
        d = vec_length_us(&v->walker.velocity.x);
        if (D_L23_001DE328_003B22B0[v->unk_300] < d) {
            vec_scale_us(&v->walker.velocity.x, &v->walker.velocity.x, D_L23_001DE328_003B22B0[v->unk_300] / d);
        }
    }
    if (mode == 3) {
        if (v->unk_334 != 0) {
            angle_approach((u8 *)&*(s32 *)&m->rotation.y, (u8 *)&v->rate, v->goal, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME, 0);
        } else {
            angle_approach((u8 *)&*(s32 *)&m->rotation.y, (u8 *)&v->rate, 0.0f, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME, 0);
        }
    } else {
        v->rate = 0;
        *(s32 *)&m->rotation.y = 0;
    }
}
/* localdecomp:end func_L23_003B22B0 */
