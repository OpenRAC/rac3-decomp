#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"

typedef struct { u8 pad[0x240]; s32 f240; u8 pad2[0xC]; f32 f250; f32 f254; } S_003AEF78;
typedef struct { u8 pad[0x68]; S_003AEF78 *s68; } ArenaHoverEnemyMoby;

/* localdecomp:start func_L07_003AEF78 */
extern s32 annihilation_frame_counter[1];
extern f32 angle_sub(f32, f32);
extern s32 walker_step_weaving(void *, f32 *, f32);
extern void arena_group_spread_angle(s32, void *, s32, s32, f32);

/* Movement step used while charging: weaves towards the point and, one frame in 16, updates the
   spacing data against the other group members. */
void arena_hover_enemy_charge_step(ArenaHoverEnemyMoby *moby, f32 *point) {
    S_003AEF78 *pvars = moby->s68;
    f32 angle_error = angle_sub(pvars->f250, pvars->f254);
    s32 frame_slot;
    s32 moby_slot;
    walker_step_weaving(moby, point, angle_error * 0.4f);
    frame_slot = annihilation_frame_counter[0] & 0xF;
    moby_slot = ((s32)moby >> 8) & 0xF;
    if (frame_slot == moby_slot) {
        arena_group_spread_angle(pvars->f240, moby, 0, 0, 8.0f);
    }
}
/* localdecomp:end func_L07_003AEF78 */

/* localdecomp:start func_L07_003AF010 */
typedef int Quad_003AF010 __attribute__((mode(TI)));

extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern void hover_tilt_by_velocity(void *, void *, f32);

/* Moves the hovering enemy for a frame with the given movement function, keeping a sine bob of
   0.2 units on its height and tilting it with its velocity. */
void arena_hover_enemy_move(u8 *moby, Quad_003AF010 *goal, void (*move)(void *, void *)) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    Quad_003AF010 goal_copy;

    *(f32 *)(moby + 0x18) = *(f32 *)(moby + 0x18) - *(f32 *)(pvars + 0x27C);
    goal_copy = *goal;
    move(moby, &goal_copy);
    *(f32 *)(pvars + 0x278) = angle_add(*(f32 *)(pvars + 0x278), 0.12566371f);
    *(f32 *)(pvars + 0x27C) = fast_sin(*(f32 *)(pvars + 0x278)) * 0.2f;
    *(f32 *)(moby + 0x18) = *(f32 *)(moby + 0x18) + *(f32 *)(pvars + 0x27C);
    hover_tilt_by_velocity(moby, pvars + 0xD0, *(f32 *)(pvars + 0xE4));
}
/* localdecomp:end func_L07_003AF010 */

/* localdecomp:start func_L07_003AF0B0 */
typedef struct {
    u8 pad[0xF0];
    f32 f0F0;
    f32 f0F4;
} HoverEnemyTiltMoby;

extern f32 vec3_dot(void *, void *);

/* Eases the moby's roll and pitch (+0xF0, +0xF4) towards angles of up to 20 degrees set by its
   velocity across its side and forward axes; the turn speed adds extra roll. */
void hover_tilt_by_velocity(void *moby, void *velocity, f32 turn_speed) {
    HoverEnemyTiltMoby *rotation = (HoverEnemyTiltMoby *)moby;
    u8 *moby_bytes = (u8 *)moby;
    f32 turn_roll = turn_speed * 6.0f * 0.03f;
    f32 goal_angle;

    rotation->f0F0 = rotation->f0F0 - turn_roll;
    if (vec3_dot(velocity, moby_bytes + 0xD0) / 0.6f < 1.0f) {
        goal_angle = vec3_dot(velocity, moby_bytes + 0xD0) / 0.6f * -0.34906584f;
    } else {
        goal_angle = -0.34906584f;
    }
    rotation->f0F0 = rotation->f0F0 * 0.97f + goal_angle * 0.03f;
    if (vec3_dot(velocity, moby_bytes + 0xC0) / 0.6f < 1.0f) {
        goal_angle = vec3_dot(velocity, moby_bytes + 0xC0) / 0.6f * 0.34906584f;
    } else {
        goal_angle = 0.34906584f;
    }
    rotation->f0F4 = rotation->f0F4 * 0.97f + goal_angle * 0.03f;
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
typedef struct { u8 pad[0x68]; S_3AF240 *s68; } O_3AF240;

extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern s32 arena_first_six_spawners_busy(u8 *);

/* Picks a new random place for the hovering enemy to circle to: a bearing, a radius from 15 (up
   to 24.8 while `arena_first_six_spawners_busy` is true of the controller, else 30) and a height from 0.5 to
   6. */
void arena_hover_enemy_pick_circle_spot(O_3AF240 *moby) {
    S_3AF240 *pvars = moby->s68;
    s32 tighter;

    pvars->circle_bearing = rand_angle();
    tighter = arena_first_six_spawners_busy(pvars->controller);
    pvars->circle_radius = rand_range(15.0f, tighter ? 24.8f : 30.0f);
    pvars->circle_height = rand_range(0.5f, 6.0f);
}
/* localdecomp:end func_L07_003AF240 */

/* localdecomp:start func_L07_003AF2B8 */
typedef int Q_003AF2B8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003AF2B8;
/* Damages everything in a small ball just above the moby, optionally moved along its forward
   axis by offset, using the damage byte pvars +0x134 + index. Returns 1 when something is hit. */
s32 arena_hover_enemy_ball_hit(u8 *moby, u8 index, f32 offset) {
    extern void vec_set_length(void *, void *, f32);
    extern s32 ball_damage_pushed(void *, void *, s32, s32, s32, s32, f32, f32, f32);
    V_003AF2B8 center, forward;
    u8 *pvars = *(u8 **)(moby + 0x68);
    *(Q_003AF2B8 *)&center = *(Q_003AF2B8 *)(moby + 0x10);
    center.z += 0.15f;
    if (offset != 0.0f) {
        vec_set_length(&forward, moby + 0xC0, offset);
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
