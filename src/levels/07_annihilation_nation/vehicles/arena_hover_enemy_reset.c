#include "common.h"

/* localdecomp:start func_L07_003AECA8 */
void func_L07_00334740();
void func_L07_003AEAA0(s32, s32);

/* Reset callback of the hovering enemy: resets the shared enemy data and returns it to state 1. */
void func_L07_003AECA8(s32 moby) {
    func_L07_00334740();
    func_L07_003AEAA0(moby, 1);
}
/* localdecomp:end func_L07_003AECA8 */

/* localdecomp:start func_L07_003AECD8 */
extern void func_L07_00334800(int *);
void func_L07_003AEAA0(int, int);
/* Activate callback of the hovering enemy: restores its class scale, sets pvars +0x108 to -1,
   switches it on and puts it in state 2. */
void func_L07_003AECD8(int *moby)
{
    int *pvars;
    *(float *)((char *)moby + 0x2C) = *(float *)(*(char **)((char *)moby + 0x24) + 0x24);
    pvars = (int *)moby[0x68/4];
    pvars[0x108/4] = -1;
    func_L07_00334800(moby);
    func_L07_003AEAA0((int)moby, 2);
}
/* localdecomp:end func_L07_003AECD8 */

/* localdecomp:start func_L07_003AED20 */
s32 func_L07_00331008(s32, s32);
void func_L07_003310E8(s32, s32);
void func_L07_003AEAA0(s32, s32);

/* Returns 1 while the hovering enemy holds the group's attack token. Otherwise gives the token
   back, sends it to state 6 to circle again and returns 0. */
s32 func_L07_003AED20(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    if (func_L07_00331008(*(s32 *)(pvars + 0x240), (s32)moby) != 0) {
        return 1;
    }
    func_L07_003310E8(*(s32 *)(pvars + 0x240), (s32)moby);
    func_L07_003AEAA0((s32)moby, 6);
    return 0;
}
/* localdecomp:end func_L07_003AED20 */

/* localdecomp:start func_L07_003AED80 */
#include "vu0.h"
extern vu0_v4 D_L07_001D9AE0 __attribute__((section(".sdata")));
extern void func_L01_003B2DC8();
/* Flies the hovering enemy around the controller towards its chosen bearing, radius and height,
   turning to face the controller; picks a new spot once it is close. */
void func_L07_003AED80(u8 *moby) {
    extern float func_0038D160(float, float);
    extern float func_0038CEA8(void *);
    extern float func_0038DB00(float, float);
    extern void func_0038CE90(void *, void *, void *);
    extern void func_0038CF68(void *, void *, float);
    extern float func_L01_0040E4C0(void *);
    extern void func_L07_003AF240(u8 *);
    extern void func_L01_00448890(void *, void *, s32, f32, f32, f32, f32);
    extern void func_L07_003AF010(u8 *, vu0_q *, void (*)(void *, void *));
    vu0_v4 to_center, step;
    vu0_v4 *step_arg;
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *controller = *(u8 **)(pvars + 0x240);
    float angle, distance, turn, step_length_sq, height;
    vec_sub_ba(&to_center, controller + 0x10, moby + 0x10);
    angle = func_0038D160(to_center.x, to_center.y);
    distance = func_0038CEA8(&to_center);
    turn = func_0038DB00(angle, *(float *)(pvars + 0x260));
    if (turn > 0.0f) {
        func_0038CE90((step_arg = &step), &to_center, &D_L07_001D9AE0);
    } else {
        func_0038CE90((step_arg = &step), &D_L07_001D9AE0, &to_center);
    }
    step.z = 0.0f;
    func_0038CF68(step_arg, step_arg, fabs_asm(distance * turn));
    func_0038CF68(&to_center, &to_center, distance - *(float *)(pvars + 0x264));
    height = *(float *)(moby + 0x18);
    vec_add_ab(&step, &step, &to_center);
    step.z = *(float *)(pvars + 0x268) - (height - *(float *)(*(u8 **)(pvars + 0x240)+0x18));
    step_length_sq = func_L01_0040E4C0(step_arg);
    if (step_length_sq > 25.0f) {
        func_0038CF68(step_arg, step_arg, 5.0f);
    } else if (step_length_sq < 0.25f) {
        func_L07_003AF240(moby);
    }
    vec_add_ba(&step, moby + 0x10, &step);
    func_L01_00448890(moby + 0xF8, pvars + 0xE4, 0, angle, *(f32 *)(pvars + 0x44),
                      *(f32 *)(pvars + 0x48), *(f32 *)(pvars + 0x4C));
    func_L07_003AF010(moby, (vu0_q *)step_arg, func_L01_003B2DC8);
}
/* localdecomp:end func_L07_003AED80 */
