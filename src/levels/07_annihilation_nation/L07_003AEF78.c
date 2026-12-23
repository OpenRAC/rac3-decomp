#include "common.h"

typedef struct { u8 pad[0x240]; s32 f240; u8 pad2[0xC]; f32 f250; f32 f254; } S_003AEF78;
typedef struct { u8 pad[0x68]; S_003AEF78 *s68; } O_003AEF78;

/* localdecomp:start func_L07_003AEF78 */
extern s32 D_L07_001DEF40[1];
extern f32 func_0038DB00(f32, f32);
extern s32 func_L01_0045A7A8(void *, f32 *, f32);
extern void func_L07_00333DB8(s32, void *, s32, s32, f32);

/* Movement step used while charging: weaves towards the point and, one frame in 16, updates the
   spacing data against the other group members. */
void func_L07_003AEF78(O_003AEF78 *moby, f32 *point) {
    S_003AEF78 *pvars = moby->s68;
    f32 angle_error = func_0038DB00(pvars->f250, pvars->f254);
    s32 frame_slot;
    s32 moby_slot;
    func_L01_0045A7A8(moby, point, angle_error * 0.4f);
    frame_slot = D_L07_001DEF40[0] & 0xF;
    moby_slot = ((s32)moby >> 8) & 0xF;
    if (frame_slot == moby_slot) {
        func_L07_00333DB8(pvars->f240, moby, 0, 0, 8.0f);
    }
}
/* localdecomp:end func_L07_003AEF78 */

/* localdecomp:start func_L07_003AF010 */
typedef int Quad_003AF010 __attribute__((mode(TI)));

extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D0B0(f32);
extern void func_L07_003AF0B0(void *, void *, f32);

/* Moves the hovering enemy for a frame with the given movement function, keeping a sine bob of
   0.2 units on its height and tilting it with its velocity. */
void func_L07_003AF010(u8 *moby, Quad_003AF010 *goal, void (*move)(void *, void *)) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    Quad_003AF010 goal_copy;

    *(f32 *)(moby + 0x18) = *(f32 *)(moby + 0x18) - *(f32 *)(pvars + 0x27C);
    goal_copy = *goal;
    move(moby, &goal_copy);
    *(f32 *)(pvars + 0x278) = func_0038DAB8(*(f32 *)(pvars + 0x278), 0.12566371f);
    *(f32 *)(pvars + 0x27C) = func_0038D0B0(*(f32 *)(pvars + 0x278)) * 0.2f;
    *(f32 *)(moby + 0x18) = *(f32 *)(moby + 0x18) + *(f32 *)(pvars + 0x27C);
    func_L07_003AF0B0(moby, pvars + 0xD0, *(f32 *)(pvars + 0xE4));
}
/* localdecomp:end func_L07_003AF010 */

/* localdecomp:start func_L07_003AF0B0 */
typedef struct {
    u8 pad[0xF0];
    f32 f0F0;
    f32 f0F4;
} S_003AF0B0;

extern f32 func_0038CE68(void *, void *);

/* Eases the moby's roll and pitch (+0xF0, +0xF4) towards angles of up to 20 degrees set by its
   velocity across its side and forward axes; the turn speed adds extra roll. */
void func_L07_003AF0B0(void *moby, void *velocity, f32 turn_speed) {
    S_003AF0B0 *rotation = (S_003AF0B0 *)moby;
    u8 *moby_bytes = (u8 *)moby;
    f32 turn_roll = turn_speed * 6.0f * 0.03f;
    f32 goal_angle;

    rotation->f0F0 = rotation->f0F0 - turn_roll;
    if (func_0038CE68(velocity, moby_bytes + 0xD0) / 0.6f < 1.0f) {
        goal_angle = func_0038CE68(velocity, moby_bytes + 0xD0) / 0.6f * -0.34906584f;
    } else {
        goal_angle = -0.34906584f;
    }
    rotation->f0F0 = rotation->f0F0 * 0.97f + goal_angle * 0.03f;
    if (func_0038CE68(velocity, moby_bytes + 0xC0) / 0.6f < 1.0f) {
        goal_angle = func_0038CE68(velocity, moby_bytes + 0xC0) / 0.6f * 0.34906584f;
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

extern f32 func_00382538(void);
extern f32 func_003824E0(f32, f32);
extern s32 func_L07_00331FF0(u8 *);

/* Picks a new random place for the hovering enemy to circle to: a bearing, a radius from 15 (up
   to 24.8 while func_L07_00331FF0 is true of the controller, else 30) and a height from 0.5 to
   6. */
void func_L07_003AF240(O_3AF240 *moby) {
    S_3AF240 *pvars = moby->s68;
    s32 tighter;

    pvars->circle_bearing = func_00382538();
    tighter = func_L07_00331FF0(pvars->controller);
    pvars->circle_radius = func_003824E0(15.0f, tighter ? 24.8f : 30.0f);
    pvars->circle_height = func_003824E0(0.5f, 6.0f);
}
/* localdecomp:end func_L07_003AF240 */

/* localdecomp:start func_L07_003AF2B8 */
typedef int Q_003AF2B8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003AF2B8;
/* Damages everything in a small ball just above the moby, optionally moved along its forward
   axis by offset, using the damage byte pvars +0x134 + index. Returns 1 when something is hit. */
s32 func_L07_003AF2B8(u8 *moby, u8 index, f32 offset) {
    extern void func_0038CF68(void *, void *, f32);
    extern s32 func_L01_00446780(void *, void *, s32, s32, s32, s32, f32, f32, f32);
    V_003AF2B8 center, forward;
    u8 *pvars = *(u8 **)(moby + 0x68);
    *(Q_003AF2B8 *)&center = *(Q_003AF2B8 *)(moby + 0x10);
    center.z += 0.15f;
    if (offset != 0.0f) {
        func_0038CF68(&forward, moby + 0xC0, offset);
        __asm__("lqc2 $vf1, %1
	lqc2 $vf2, %2
	vadd.xyz $vf1, $vf1, $vf2
	sqc2 $vf1, %0"
            : "=m"(center) : "m"(center), "m"(forward) : "vf1", "vf2");
    }
    return func_L01_00446780(moby, &center, pvars[0x14F] ? 0x10001 : 1, 0, 1, 0,
                             0.9f, (f32)*(pvars + index + 0x134), 1.0f) != 0;
}
/* localdecomp:end func_L07_003AF2B8 */
