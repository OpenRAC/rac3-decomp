#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L04_003E2550 */
extern void func_L01_00456C98(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Runs a target search for the turret with the attack settings when attacking is nonzero,
   otherwise with the idle search settings. Returns whether a target was found. */
s32 func_L04_003E2550(s32 moby, u8 *pvars, s32 attacking) {
    if (attacking) {
        func_L01_00456C98(moby, *(s32 *)(pvars + 88), 0, 0, 1, 1, 3, 0, 0, 0,
                      *(f32 *)(pvars + 92), *(f32 *)(pvars + 92) + *(f32 *)(pvars + 92), 1.0f);
    } else {
        func_L01_00456C98(moby, *(s32 *)(pvars + 80), 0, 0, 1, 1, 3, 0, 0, 0,
                      *(f32 *)(pvars + 84), *(f32 *)(pvars + 84) + *(f32 *)(pvars + 84), 1.0f);
    }
    return *(s16 *)(pvars + 76) != 0;
}
/* localdecomp:end func_L04_003E2550 */

/* localdecomp:start func_L04_003E25F8 */
extern f32 func_0038DB00(f32, f32);
extern void func_L01_0044E850(void *, void *, s32, f32, f32);
__asm__(".extern D_L04_001DF04C, 4");
extern f32 D_L04_001DF04C;
__asm__(".extern D_L04_001DF050, 4");
extern f32 D_L04_001DF050;
__asm__(".extern D_L04_001DF054, 4");
extern f32 D_L04_001DF054;
__asm__(".extern D_L04_001DF058, 4");
extern f32 D_L04_001DF058;

/* Drives the turret's three joint layers toward the yaw and pitch stored at pvar +0x64 and
   +0x68. */
void func_L04_003E25F8(void *moby, u8 *pvars) {
    f32 rate_scale = 1.44f;
    f32 yaw_offset;
    f32 x;
    f32 y;
    yaw_offset = func_0038DB00(*(f32 *)(pvars + 0x64), *(f32 *)((u8 *)moby + 0xF8));
    x = D_L04_001DF04C * rate_scale;
    y = D_L04_001DF050 * rate_scale;
    *(f32 *)(pvars + 0xD8) = yaw_offset;
    func_L01_0044E850(moby, pvars + 0x70, 0, x, y);
    x = D_L04_001DF054 * rate_scale;
    y = D_L04_001DF058 * rate_scale;
    *(f32 *)(pvars + 0x150) = *(f32 *)(pvars + 0x68);
    func_L01_0044E850(moby, pvars + 0xF0, 2, x, y);
    x = D_L04_001DF054 * rate_scale;
    y = D_L04_001DF058 * rate_scale;
    *(f32 *)(pvars + 0x1D0) = *(f32 *)(pvars + 0x68) * 0.35f;
    func_L01_0044E850(moby, pvars + 0x170, 3, x, y);
}
/* localdecomp:end func_L04_003E25F8 */

/* localdecomp:start func_L04_003E26C8 */
extern void func_003C2F58(void *, s32, void *);
extern u8 *func_L01_0045B958(void *);
extern f32 func_0038CF00(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038CED8(void *);
extern f32 func_003824E0(f32, f32);
__asm__(".extern D_L04_001DF068, 4");
extern f32 D_L04_001DF068;
__asm__(".extern D_L04_001DF040, 4");
extern f32 D_L04_001DF040;

/* Aims the turret at its target point, leading a walking target by its velocity times the flight
   time, and adds up to one degree of random error to yaw and pitch. */
void func_L04_003E26C8(void *moby, u8 *pvars) {
    vu0_v4 muzzle_pos;
    vu0_v4 aim_point;
    vu0_v4 delta;
    u8 *walker;
    u8 *target_point;
    f32 distance;

    target_point = pvars + 0x30;
    func_003C2F58(moby, 1, &muzzle_pos);
    aim_point = *(vu0_v4 *)target_point;
    if (*(void **)(pvars + 0x40) != 0) {
        walker = func_L01_0045B958(*(void **)(pvars + 0x40));
        if (walker != 0) {
            distance = func_0038CF00(target_point, &muzzle_pos);
            func_0038CE20(&delta, walker + 0xA0, distance / D_L04_001DF068);
            vec_add_ab(&aim_point, &aim_point, &delta);
        }
    }
    vec_sub_ab(&delta, &aim_point, &muzzle_pos);
    *(f32 *)(pvars + 0x64) = func_0038DAB8(func_0038D160(delta.x, delta.y), D_L04_001DF040 * 0.017453292f);
    *(f32 *)(pvars + 0x68) = -func_0038D160(func_0038CED8(&delta), delta.z);
    *(f32 *)(pvars + 0x64) = func_0038DAB8(*(f32 *)(pvars + 0x64), func_003824E0(-0.017453292f, 0.017453292f));
    *(f32 *)(pvars + 0x68) = func_0038DAB8(*(f32 *)(pvars + 0x68), func_003824E0(-0.017453292f, 0.017453292f));
}
/* localdecomp:end func_L04_003E26C8 */

/* localdecomp:start func_L04_003E2818 */
extern void func_003C2EC0(void *, s32, void *);
extern void func_L01_003B1750(void *, void *, void *, s32, s32, s32, s32, f32, f32);

/* Fires one shot from the turret's joint 1, along that joint's reversed second axis. */
void func_L04_003E2818(void *moby, u8 *pvars) {
    vu0_v4 joint_matrix[4];
    vu0_v4 origin;
    vu0_v4 direction;

    func_003C2EC0(moby, 1, joint_matrix);
    vec_neg(&joint_matrix[1], &joint_matrix[1]);
    origin = joint_matrix[3];
    direction = joint_matrix[1];
    func_L01_003B1750(moby, &origin, &direction, 0x60FF1010, 0x60DDDDDD, 0x7F1010, 0xFF1010, *(f32 *)(pvars + 0x6C), 0.65f);
}
/* localdecomp:end func_L04_003E2818 */
