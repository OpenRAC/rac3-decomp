#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "pvars/daxx.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `orbit_boss_move` in src/levels/05_daxx/enemies/orbit_boss_in_view.c.
 * Constants changed from PAL to NTSC-U: 0.0139626 -> 0.0116355; 0.00010472 -> 7.27221e-05;
 * 0.000139626 -> 9.69627e-05; 0.012 -> 0.00999999; 0.988 -> 0.99; 0.0004 -> 0.000277778; 0.08 ->
 * 0.0666667; 0.1 -> 0.0833333; 0.000418879 -> 0.000290888; 0.000558505 -> 0.000387851; 0.0558505
 * -> 0.0465421.
 */
#include "vu0.h"
extern void vec_set_length_us(void *, void *, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);

/* localdecomp:start func_L05_003AF858 */
extern f32 angle_sub_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern void approach_eased_us(f32 *, void *, f32, f32, f32, f32);
extern s32 orbit_boss_in_view(struct Moby *);
extern void orbit_boss_pick_goal(struct Moby *);
extern vu0_v4 orbit_boss_arena_center_us __attribute__((section(".sdata")));
__asm__(".extern D_L05_001DE7F0, 4");

/* Moves the orbiting boss one frame: turns it around the arena center toward its goal angle,
   eases radius and height, banks it into the turn and faces it at the center. Picks a new goal on
   arrival, or when neither it nor the goal is in view. */
void orbit_boss_move_us(struct Moby *a0) {
    struct OrbitBossVars *q = a0->pvar;
    f32 f;
    vu0_v4 w;
    vu0_v4 v;

    if (q->unk_2BE == 0) {
        if (fabs_asm(angle_sub_us(q->goal_angle_278, q->goal_angle_27C)) < DEG_TO_RAD(2.0f)
            || orbit_boss_in_view(a0) == 0) {
            orbit_boss_pick_goal(a0);
        }
    }
    f = q->turn;
    angle_approach(&q->goal_angle_278, q->goal_angle_27C, &q->turn, (DEG_TO_RAD(0.25f) * NTSC_FRAME_TIME), (DEG_TO_RAD(20.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(40.0f) * NTSC_FRAME_TIME, 0);
    f = angle_sub_us(q->turn, f);
    if (f * q->turn < 0.0f) {
        f32 t = 1.0f - fabs_asm(q->turn) / (DEG_TO_RAD(40.0f) * NTSC_FRAME_TIME);
        f = angle_sub_us(BY_VERSION(((f < 0.0f) ? -t : t) * 0.17453292f, ((f < 0.0f) ? -t : t) * 0.17453292f, t * ((f < 0.0f) ? -0.17453295f : 0.17453295f)), a0->rotation.x);
        a0->rotation.x = angle_add_us(a0->rotation.x, f * 0.00999999046f);
    } else {
        a0->rotation.x *= 0.99000001f;
    }
    approach_eased_us(&q->radius, q->vel2, q->radius2, 0.000277777785f, 0.000277777785f, 0.0666666701f);
    approach_eased_us(&q->pos_x, q->vel, q->target, 0.000277777785f, 0.000277777785f, 0.0833333358f);
    *(vu0_q *)&v = 0;
    v.x = fast_cos_us(q->goal_angle_278);
    v.y = fast_sin_us(q->goal_angle_278);
    w = v;
    vec_set_length_us(&w, &w, q->radius);
    w.z = q->pos_x;
    vec_add_ab(&a0->position, &orbit_boss_arena_center_us, &w);
    if (q->unk_2BF == 0) {
        f = angle_add_us(q->goal_angle_278, 3.1415927f);
        angle_approach(&a0->rotation.z, f, &q->goal, DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME, (DEG_TO_RAD(80.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(160.0f) * NTSC_FRAME_TIME, 0);
    }
}
/* localdecomp:end func_L05_003AF858 */
