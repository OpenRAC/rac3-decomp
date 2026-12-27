#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "vu0.h"

typedef struct {
    /* 0x000 */ u8 pad[0x240];
    /* 0x240 */ s32 controller;
    /* 0x244 */ u8 pad2[0xC];
    /* 0x250 */ f32 angle;
    /* 0x254 */ f32 angle2;
} S_003AEF78;

/* localdecomp:start func_L07_003AEF78 */
extern s32 annihilation_frame_counter[1];
extern f32 angle_sub(f32, f32);
extern s32 walker_step_weaving(void *, f32 *, f32);
extern void arena_group_spread_angle(s32, void *, s32, s32, f32);

/* Movement step used while charging: weaves towards the point and, one frame in 16, updates the
   spacing data against the other group members. */
void arena_hover_enemy_charge_step(struct Moby *moby, f32 *point) {
    S_003AEF78 *pvars = moby->pvar;
    f32 angle_error = angle_sub(pvars->angle, pvars->angle2);
    s32 frame_slot;
    s32 moby_slot;
    walker_step_weaving(moby, point, angle_error * 0.4f);
    frame_slot = annihilation_frame_counter[0] & 0xF;
    moby_slot = ((s32)moby >> 8) & 0xF;
    if (frame_slot == moby_slot) {
        arena_group_spread_angle(pvars->controller, moby, 0, 0, 8.0f);
    }
}
/* localdecomp:end func_L07_003AEF78 */

/* localdecomp:start func_L07_003AF010 */

extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern void hover_tilt_by_velocity(struct Moby *, void *, f32);

/* Moves the hovering enemy for a frame with the given movement function, keeping a sine bob of
   0.2 units on its height and tilting it with its velocity. */
void arena_hover_enemy_move(struct Moby *moby, vu0_q *goal, void (*move)(void *, void *)) {
    struct ArenaHoverEnemyL07Vars *pvars = moby->pvar;
    vu0_q goal_copy;

    moby->position.z = moby->position.z - pvars->unk_27C;
    goal_copy = *goal;
    move(moby, &goal_copy);
    pvars->angle2 = angle_add(pvars->angle2, 0.12566371f);
    pvars->unk_27C = fast_sin(pvars->angle2) * 0.2f;
    moby->position.z = moby->position.z + pvars->unk_27C;
    hover_tilt_by_velocity(moby, &pvars->velocity, pvars->turn_speed);
}
/* localdecomp:end func_L07_003AF010 */

/* localdecomp:start func_L07_003AF0B0 */

extern f32 vec3_dot(void *, void *);

/*
 * Eases the moby's roll and pitch towards angles of up to 20 degrees set by its velocity across
 * its side and forward axes; the turn speed adds extra roll.
 */
void hover_tilt_by_velocity(struct Moby *moby, void *velocity, f32 turn_speed) {
    struct Moby *rotation = moby;
    u8 *moby_bytes = (u8 *)moby;
    f32 turn_roll = turn_speed * 6.0f * 0.03f;
    f32 goal_angle;

    rotation->rotation.x = rotation->rotation.x - turn_roll;
    if (vec3_dot(velocity, moby_bytes + 0xD0) / 0.6f < 1.0f) {
        goal_angle = vec3_dot(velocity, moby_bytes + 0xD0) / 0.6f * -0.34906584f;
    } else {
        goal_angle = -0.34906584f;
    }
    rotation->rotation.x = rotation->rotation.x * 0.97f + goal_angle * 0.03f;
    if (vec3_dot(velocity, moby_bytes + 0xC0) / 0.6f < 1.0f) {
        goal_angle = vec3_dot(velocity, moby_bytes + 0xC0) / 0.6f * 0.34906584f;
    } else {
        goal_angle = 0.34906584f;
    }
    rotation->rotation.y = rotation->rotation.y * 0.97f + goal_angle * 0.03f;
}
/* localdecomp:end func_L07_003AF0B0 */

/* localdecomp:start func_L07_003AF240 */
typedef struct {
    u8 pad[0x240];
    void *controller;
    u8 pad2[0x1C];
    f32 circle_bearing;
    f32 circle_radius;
    f32 circle_height;
} S_3AF240;

extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern s32 arena_first_six_spawners_busy(u8 *);

/* Picks a new random place for the hovering enemy to circle to: a bearing, a radius from 15 (up
   to 24.8 while `arena_first_six_spawners_busy` is true of the controller, else 30) and a height from 0.5 to
   6. */
void arena_hover_enemy_pick_circle_spot(struct Moby *moby) {
    S_3AF240 *pvars = moby->pvar;
    s32 tighter;

    pvars->circle_bearing = rand_angle();
    tighter = arena_first_six_spawners_busy(pvars->controller);
    pvars->circle_radius = rand_range(15.0f, tighter ? 24.8f : 30.0f);
    pvars->circle_height = rand_range(0.5f, 6.0f);
}
/* localdecomp:end func_L07_003AF240 */

/* localdecomp:start func_L07_003AF2B8 */
/* Damages everything in a small ball just above the moby, optionally moved along its forward
   axis by offset, using the damage byte pvars +0x134 + index. Returns 1 when something is hit. */
s32 arena_hover_enemy_ball_hit(struct Moby *moby, u8 index, f32 offset) {
    extern void vec_set_length(void *, void *, f32);
    extern s32 ball_damage_pushed(void *, void *, s32, s32, s32, s32, f32, f32, f32);
    vu0_v4 center, forward;
    u8 *pvars = moby->pvar;
    center = moby->position;
    center.z += 0.15f;
    if (offset != 0.0f) {
        vec_set_length(&forward, moby->matrix, offset);
        __asm__("lqc2 $vf1, %1
	lqc2 $vf2, %2
	vadd.xyz $vf1, $vf1, $vf2
	sqc2 $vf1, %0"
            : "=m"(center) : "m"(center), "m"(forward) : "vf1", "vf2");
    }
    return ball_damage_pushed(moby, &center, pvars[0x14F] ? 0x10001 : 1, 0, 1, 0,
                             0.9f, (f32)*(pvars + index + 0x134), 1.0f) != 0;
}
/* localdecomp:end func_L07_003AF2B8 */
