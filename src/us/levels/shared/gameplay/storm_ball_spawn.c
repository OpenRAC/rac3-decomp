#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"

/*
 * NTSC-U version of `storm_ball_spawn` in src/levels/shared/gameplay/lava_pools_update.c.
 * Constants changed from PAL to NTSC-U: 100 -> 120.
 */
extern f32 rand_angle_us(void);

/* localdecomp:start func_L01_003098F8 */
typedef struct {
    vu0_q velocity; /* u a frame */
    u8 pad10[0x10];
    vu0_q start_velocity;
    u8 pad30[4];
    s32 fly_ticks;          /* 0x34 */
    u8 pad38[8];
    s32 level;              /* 0x40 */
    s32 gun_class;          /* 0x44 */
    u8 pad48[4];
    f32 unk_4C;
    s32 unk_50;
    s32 unk_54;
    s32 unk_58;
    s32 light;              /* 0x5C */
} StormBallVars;

__asm__(".extern D_L01_001DC670, 4");
extern s32 storm_ball_count_us;
extern struct Hero hero_us;
extern struct Moby *moby_spawn_us(s32, s32);
extern f32 vec_length_us(void *);
extern void aim_bend_to_point(f32 speed, f32 range, f32 max_angle, void *out, void *from);
extern s32 projectile_curve_acquire(struct Moby *ball, s32 a1, f32 x, f32 y, f32 z);
extern s32 light_add_floats(void *pos, f32 radius, f32 x, f32 r, f32 g, f32 b);
extern void mat3_from_euler_vu0_us(void *matrix, void *rotation);

/*
 * Throws the Plasma Storm's ball (class 0x9A9) from pos at velocity (1/3 u a frame along the aim),
 * for 120 frames (120 at 60 Hz); in the aiming camera modes the velocity is bent toward the aim
 * point. A light and a random spin go with it.
 */
struct Moby *storm_ball_spawn_us(struct Moby *gun, s32 level, vu0_q *pos, vu0_q *velocity)
{
    struct Moby *ball = moby_spawn_us(0x9A9, 0x80);
    struct StormBallVars *vars;
    f32 one;
    f32 zero;

    if (ball != 0) {
        ball->update_dist = 0xFF;
        ball->draw_dist = 0x1FF;
        ball->mode_flags |= 0x100;
        vars = ball->pvar;
        vars->gun_class = gun->oclass;
        vars->level = level;
        vars->fly_ticks = 120;
        vars->radius = 0.01f;
        *(vu0_q *)&ball->position = *pos;
        /* the hero's camera mode (hero + 0x16B0): not the follow camera */
        if (hero_us.look_cam_mode != 0) {
            /* within 35 u, turned at most 80 degrees */
            aim_bend_to_point(vec_length_us(velocity), 35.0f, DEG_TO_RAD(80.0f), velocity, &ball->position);
        }
        *(vu0_q *)&vars->velocity = *velocity;
        one = 1.0f;
        zero = 0.0f;
        *(vu0_q *)&vars->start_velocity = *velocity;
        vars->curve = projectile_curve_acquire(ball, 0, one, one, one);
        vars->arc_count = 0;
        vars->bolt_count = 0;
        ball->state = 0;
        storm_ball_count_us++;
        /* a light in (0.25, 0.14, 1.0) */
        vars->light = light_add_floats(&ball->position, zero, zero, 0.25f, 0.14f, one);
        ball->rotation.x = rand_angle_us();
        ball->rotation.y = rand_angle_us();
        ball->rotation.z = rand_angle_us();
        ball->rotation.w = zero;
        mat3_from_euler_vu0_us(ball->matrix, &ball->rotation);
    }
    return ball;
}
/* localdecomp:end func_L01_003098F8 */
