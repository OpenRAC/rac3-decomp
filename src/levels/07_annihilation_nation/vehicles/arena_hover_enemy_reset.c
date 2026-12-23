#include "common.h"
#include "names/levels/data_07.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L07_003AECA8 */
void arena_enemy_deactivate();
void arena_hover_enemy_set_state(s32, s32);

/* Reset callback of the hovering enemy: resets the shared enemy data and returns it to state 1. */
void arena_hover_enemy_reset(s32 moby) {
    arena_enemy_deactivate();
    arena_hover_enemy_set_state(moby, 1);
}
/* localdecomp:end func_L07_003AECA8 */

/* localdecomp:start func_L07_003AECD8 */
extern void arena_enemy_activate(int *);
void arena_hover_enemy_set_state(int, int);
/* Activate callback of the hovering enemy: restores its class scale, sets pvars +0x108 to -1,
   switches it on and puts it in state 2. */
void arena_hover_enemy_activate(int *moby)
{
    int *pvars;
    *(float *)((char *)moby + 0x2C) = *(float *)(*(char **)((char *)moby + 0x24) + 0x24);
    pvars = (int *)moby[0x68/4];
    pvars[0x108/4] = -1;
    arena_enemy_activate(moby);
    arena_hover_enemy_set_state((int)moby, 2);
}
/* localdecomp:end func_L07_003AECD8 */

/* localdecomp:start func_L07_003AED20 */
s32 enemy_group_token_take(s32, s32);
void arena_group_token_give_back(s32, s32);
void arena_hover_enemy_set_state(s32, s32);

/* Returns 1 while the hovering enemy holds the group's attack token. Otherwise gives the token
   back, sends it to state 6 to circle again and returns 0. */
s32 arena_hover_enemy_check_token(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    if (enemy_group_token_take(*(s32 *)(pvars + 0x240), (s32)moby) != 0) {
        return 1;
    }
    arena_group_token_give_back(*(s32 *)(pvars + 0x240), (s32)moby);
    arena_hover_enemy_set_state((s32)moby, 6);
    return 0;
}
/* localdecomp:end func_L07_003AED20 */

/* localdecomp:start func_L07_003AED80 */
#include "vu0.h"
extern vu0_v4 world_up_vector __attribute__((section(".sdata")));
extern void func_L01_003B2DC8();
/* Flies the hovering enemy around the controller towards its chosen bearing, radius and height,
   turning to face the controller; picks a new spot once it is close. */
void arena_hover_enemy_circle(u8 *moby) {
    extern float fast_atan2(float, float);
    extern float vec_length(void *);
    extern float angle_sub(float, float);
    extern void vec3_cross(void *, void *, void *);
    extern void vec_set_length(void *, void *, float);
    extern float lensq_cc2e8(void *);
    extern void arena_hover_enemy_pick_circle_spot(u8 *);
    extern void angle_approach(void *, void *, s32, f32, f32, f32, f32);
    extern void arena_hover_enemy_move(u8 *, vu0_q *, void (*)(void *, void *));
    vu0_v4 to_center, step;
    vu0_v4 *step_arg;
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *controller = *(u8 **)(pvars + 0x240);
    float angle, distance, turn, step_length_sq, height;
    vec_sub_ba(&to_center, controller + 0x10, moby + 0x10);
    angle = fast_atan2(to_center.x, to_center.y);
    distance = vec_length(&to_center);
    turn = angle_sub(angle, *(float *)(pvars + 0x260));
    if (turn > 0.0f) {
        vec3_cross((step_arg = &step), &to_center, &world_up_vector);
    } else {
        vec3_cross((step_arg = &step), &world_up_vector, &to_center);
    }
    step.z = 0.0f;
    vec_set_length(step_arg, step_arg, fabs_asm(distance * turn));
    vec_set_length(&to_center, &to_center, distance - *(float *)(pvars + 0x264));
    height = *(float *)(moby + 0x18);
    vec_add_ab(&step, &step, &to_center);
    step.z = *(float *)(pvars + 0x268) - (height - *(float *)(*(u8 **)(pvars + 0x240)+0x18));
    step_length_sq = lensq_cc2e8(step_arg);
    if (step_length_sq > 25.0f) {
        vec_set_length(step_arg, step_arg, 5.0f);
    } else if (step_length_sq < 0.25f) {
        arena_hover_enemy_pick_circle_spot(moby);
    }
    vec_add_ba(&step, moby + 0x10, &step);
    angle_approach(moby + 0xF8, pvars + 0xE4, 0, angle, *(f32 *)(pvars + 0x44),
                      *(f32 *)(pvars + 0x48), *(f32 *)(pvars + 0x4C));
    arena_hover_enemy_move(moby, (vu0_q *)step_arg, func_L01_003B2DC8);
}
/* localdecomp:end func_L07_003AED80 */
