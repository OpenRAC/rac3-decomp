#include "common.h"

/* localdecomp:start func_L39_00532550 */
#include "vu0.h"

__asm__(".extern D_L39_0024AD10, 8");
extern u8 D_L39_0024AD10[8];
extern f32 D_L39_0024ACE0;
__asm__(".extern D_L39_0024ACE0, 4");
extern vu0_q D_L39_0025F780;
extern vu0_v4 D_L39_00243F20_00532550 __attribute__((section(".sdata")));

extern void func_0038D000(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_0038CF68(void *, void *, f32);

/* Finds the ground's up direction under the vehicle: casts a ray down from each of four corners,
   sums the hit normals (world up for a miss) and stores the normalized result in pvars+0x100. */
void func_L39_00532550(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *vehicle = *(u8 **)(pvars + 0x160);
    vu0_v4 corner;
    vu0_v4 corner_down;
    vu0_v4 normal_sum;
    vu0_q normal;
    u8 *offset = D_L39_0024AD10;
    s32 i;

    qzero(&normal_sum);
    for (i = 3; i >= 0; i--, offset += 16) {
        func_0038D000(&corner, offset, *(u8 **)(vehicle + 0x2D0) + 0xC0);
        vec_add_ab(&corner, &corner, *(u8 **)(vehicle + 0x2D0) + 0x10);
        func_0038CE20(&corner_down, *(u8 **)(vehicle + 0x2D0) + 0xE0, -D_L39_0024ACE0);
        vec_add_ab(&corner_down, &corner_down, &corner);
        if (func_003D3CB0(&corner, &corner_down, 4, *(u8 **)(vehicle + 0x2D0), 0) != 0) {
            normal = D_L39_0025F780;
            func_0038CF68(&normal, &normal, 1.0f);
            vec_add_ab(&normal_sum, &normal_sum, &normal);
        } else {
            vec_add_ab(&normal_sum, &normal_sum, &D_L39_00243F20_00532550);
        }
    }
    func_0038CF68(pvars + 0x100, &normal_sum, 1.0f);
}
/* localdecomp:end func_L39_00532550 */

/* localdecomp:start func_L39_00532698 */
typedef struct {
    u8 pad0[0xAA];
    s16 hAA;
} M_00532698;

typedef struct {
    u8 pad0[0x18];
    M_00532698 *f18;
    u8 pad1C[0x4];
    vu0_v4 f20;
    u8 pad30[0x10];
    vu0_v4 f40;
} G_00532698;

typedef struct {
    u8 pad0[0x300];
    u8 airborne;
    u8 pad301[7];
    f32 health;
} S_00532698;

extern G_00532698 D_L39_0025F740;
extern s32 D_001A5E3C[];

extern f32 func_0038CEA8(void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_L01_00446E38(void *, void *, f32, s32, void *);
extern s32 func_003D5630(void);
extern void func_L39_00667208(void *, u32, s32, s32);

/* Moves the vehicle as a sphere: sweeps along the velocity, slides off what it hits (destroying
   the vehicle on surface types 3, 11 and 13), then probes down to snap to the ground and set the
   airborne flag. Always returns 0. */
s32 func_L39_00532698(u8 *moby, S_00532698 *vehicle, vu0_v4 *position, vu0_v4 *velocity, vu0_v4 *hit_point, s32 *hit_flag, f32 max_speed,
                      f32 height, f32 radius) {
    vu0_v4 start;
    vu0_v4 remaining;
    vu0_v4 dir;
    vu0_v4 center;
    vu0_v4 target;
    vu0_v4 deflect;
    vu0_v4 normal;
    f32 len;
    f32 t;
    f32 ground_radius;
    f32 into_surface;

    ground_radius = radius * 0.5f + 0.05f;
    center = *position;
    start = *position;
    *hit_flag = 0;
    center.z += height + radius;
    len = func_0038CEA8(velocity);
    if (len <= 0.0f) {
        dir = *(vu0_v4 *)(moby + 0xD0);
    } else {
        func_0038CE20(&dir, velocity, 1.0f / len);
    }
    vec_add_ab(&target, &center, velocity);
    t = func_L01_00446E38(&center, &target, radius, 4, moby);
    if (t < 1.0f) {
        s32 surface = func_003D5630();
        if (D_L39_0025F740.f18 == 0 || D_L39_0025F740.f18->hAA != 0x10C4) {
            if (surface == 13 || surface == 3 || surface == 11) {
                if (vehicle->health > 0.0f) {
                    vehicle->health = 0.0f;
                    func_L39_00667208(vehicle, 0xFFFFFFFF, 6, D_001A5E3C[0]);
                }
            }
        }
        if (t >= 0.0f) {
            func_0038CE20(&target, velocity, t);
            vec_add_ab(&center, &center, &target);
            func_0038CE20(&normal, &D_L39_0025F740.f40, 0.01f);
            vec_add_ab(&center, &center, &normal);
        }
        *hit_point = *(vu0_v4 *)&D_L39_0025F740.f20;
        if (D_L39_0025F740.f40.z < 0.5f) {
            D_L39_0025F740.f40.z = 0.0f;
            func_0038CF68(&normal, &D_L39_0025F740.f40, 1.0f);
        }
        into_surface = func_0038CE68(velocity, &normal);
        func_0038CE20(&deflect, &normal, into_surface * -1.01f);
        vec_add_ab(velocity, velocity, &deflect);
        len = func_0038CEA8(velocity);
        if (max_speed < len) {
            func_0038CE20(velocity, velocity, max_speed / len);
        }
        func_0038CE20(&remaining, velocity, 1.0f - t);
        vec_add_ab(&target, &center, &remaining);
        t = func_L01_00446E38(&center, &target, radius, 4, moby);
        if (t < 1.0f) {
            if (t >= 0.0f) {
                func_0038CE20(&target, &remaining, t);
                vec_add_ba(&center, &center, &target);
                func_0038CE20(&normal, &D_L39_0025F740.f40, 0.01f);
                vec_add_ab(&center, &center, &normal);
            }
        } else {
            center = target;
        }
    } else if (t >= 1.0f) {
        center = target;
    }
    target = center;
    *position = center;
    target.z -= height + ground_radius;
    t = func_L01_00446E38(&center, &target, ground_radius, 4, moby);
    if (t < 1.0f) {
        s32 surface = func_003D5630();
        if (D_L39_0025F740.f18 == 0 || D_L39_0025F740.f18->hAA != 0x10C4) {
            if (surface == 13 || surface == 3 || surface == 11) {
                if (vehicle->health > 0.0f) {
                    vehicle->health = 0.0f;
                    func_L39_00667208(vehicle, 0xFFFFFFFF, 6, D_001A5E3C[0]);
                }
            }
        }
        if (t >= 0.0f) {
            vec_sub_ba(&remaining, &target, &center);
            func_0038CE20(&target, &remaining, t);
            vec_add_ab(position, &center, &target);
        }
        func_0038CF68(&normal, &D_L39_0025F740.f40, 1.0f);
        if (normal.z > 0.5f) {
            vehicle->airborne = 0;
        } else {
            vehicle->airborne = 1;
        }
    } else {
        *position = target;
        vehicle->airborne = 1;
    }
    position->z = position->z + ground_radius - radius;
    return 0;
}
/* localdecomp:end func_L39_00532698 */

/* localdecomp:start func_L39_00532BE0 */
typedef int u128_00532BE0 __attribute__((mode(TI)));

__asm__(".extern D_L39_0024AC80, 4");
extern f32 D_L39_0024AC80;
__asm__(".extern D_L39_0024AC84, 4");
extern f32 D_L39_0024AC84;
__asm__(".extern D_L39_0024AC8C, 4");
extern f32 D_L39_0024AC8C;
__asm__(".extern D_L39_0024ACA0, 4");
extern f32 D_L39_0024ACA0;
__asm__(".extern D_L39_0024ACA4, 4");
extern f32 D_L39_0024ACA4;
__asm__(".extern D_L39_0024ACA8, 4");
extern f32 D_L39_0024ACA8;
__asm__(".extern D_L39_0024ACAC, 4");
extern f32 D_L39_0024ACAC;
__asm__(".extern D_L39_0024ACB0, 4");
extern f32 D_L39_0024ACB0;
__asm__(".extern D_L39_0024ACB4, 4");
extern f32 D_L39_0024ACB4;
__asm__(".extern D_L39_0024ACB8, 4");
extern f32 D_L39_0024ACB8;
__asm__(".extern D_L39_0024ACC8, 4");
extern f32 D_L39_0024ACC8;
__asm__(".extern D_L39_0024ACCC, 4");
extern f32 D_L39_0024ACCC;
__asm__(".extern D_L39_0024ACD0, 4");
extern f32 D_L39_0024ACD0;
__asm__(".extern D_L39_0024ACD4, 4");
extern f32 D_L39_0024ACD4;
__asm__(".extern D_L39_0024ACD8, 4");
extern f32 D_L39_0024ACD8;
__asm__(".extern D_L39_0024ACDC, 4");
extern f32 D_L39_0024ACDC;
__asm__(".extern D_L39_0024ACE4, 4");
extern f32 D_L39_0024ACE4;
__asm__(".extern D_L39_0024ACE8, 4");
extern f32 D_L39_0024ACE8;
__asm__(".extern D_L39_0024ACEC, 4");
extern f32 D_L39_0024ACEC;

extern void func_L01_004482A0(f32 *, f32 *, f32, f32, f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D160(f32, f32);
extern void func_00382760(void *, f32, f32, f32);
extern s32 func_L01_0040E728(void *, void *, f32);
extern void func_L01_0040E6B8(void *, void *, f32);
extern void func_L39_00532550(u8 *);
extern s32 func_L39_00532698(u8 *, S_00532698 *, vu0_v4 *, vu0_v4 *, vu0_v4 *, s32 *, f32, f32, f32);
extern void func_L39_005BC798(void *, void *, void *, void *, f32, f32, f32);
extern void func_L39_0066A398(void *, f32);

/* Drives a type 3 vehicle for one frame: springs the speed towards the throttle, turns by the
   driver's steering, applies gravity when airborne, aligns the body to the ground, moves and
   collides, and copies the result to the driver and network state. */
void func_L39_00532BE0(u8 *moby) {
    s32 reversing = 0;
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *vehicle = *(u8 **)(pvars + 0x160);
    f32 old_speed = *(f32 *)(vehicle + 0x310);
    u8 *driver = *(u8 **)(vehicle + 0x2D8);
    vu0_v4 accel;
    struct {
        u128_00532BE0 a;
        u128_00532BE0 pos;
    } hit_info;
    s32 hit_flag;
    u8 *velocity;
    f32 throttle_speed;
    f32 speed;
    f32 heading;
    f32 turn_or_pitch;

    hit_flag = 0;
    if (old_speed < -0.0100000007f) {
        reversing = 1;
    }
    hit_info.pos = *(u128_00532BE0 *)(moby + 0x10);
    throttle_speed = D_L39_0024AC80;
    if (driver != 0) {
        f32 t = *(f32 *)(*(u8 **)(driver + 0x2534) + 0x10C);
        if (t < 0.0f) {
            throttle_speed *= -t;
        } else {
            throttle_speed = D_L39_0024AC84 * -t;
        }
        if (throttle_speed != 0.0f) {
            func_L01_004482A0((f32 *)(vehicle + 0x310), (f32 *)(pvars + 0x148), throttle_speed * 0.0200000014f, D_L39_0024ACA8 * 1.44f,
                              D_L39_0024ACAC * 1.44f, D_L39_0024ACA4 * 0.000400000019f);
        } else {
            func_L01_004482A0((f32 *)(vehicle + 0x310), (f32 *)(pvars + 0x148), 0.0f, D_L39_0024ACB4 * 1.44f,
                              D_L39_0024ACB8 * 1.44f, D_L39_0024ACB0 * 0.000400000019f);
        }
    } else {
        func_L01_004482A0((f32 *)(vehicle + 0x310), (f32 *)(pvars + 0x148), 0.0f, D_L39_0024ACCC * 1.44f,
                          D_L39_0024ACD0 * 1.44f, D_L39_0024ACC8 * 0.000400000019f);
    }
    {
        f32 t = *(f32 *)(vehicle + 0x310);
        if (t < 0.0f) {
            speed = -t;
        } else {
            speed = t;
        }
    }
    if (driver != 0) {
        turn_or_pitch = *(f32 *)(driver + 0x110) * D_L39_0024ACA0;
        if (reversing) {
            *(f32 *)(moby + 0xF8) = func_0038DB00(*(f32 *)(moby + 0xF8), turn_or_pitch * 0.017453292f * 0.0200000014f);
        } else {
            *(f32 *)(moby + 0xF8) = func_0038DAB8(*(f32 *)(moby + 0xF8), turn_or_pitch * 0.017453292f * 0.0200000014f);
        }
    }
    turn_or_pitch = 0.0f;
    if (vehicle[0x300] != 0) {
        heading = func_0038D160(*(f32 *)(vehicle + 0x270), *(f32 *)(vehicle + 0x274));
    } else {
        turn_or_pitch = -*(f32 *)(moby + 0xF4);
        if (reversing) {
            heading = func_0038DAB8(*(f32 *)(moby + 0xF8), 3.1415927f);
        } else {
            heading = *(f32 *)(moby + 0xF8);
        }
    }
    func_00382760(&accel, speed, heading, turn_or_pitch);
    velocity = vehicle + 0x270;
    func_0038CE20(&accel, &accel, D_L39_0024AC8C);
    vec_add_ab(vehicle + 0x270, vehicle + 0x270, &accel);
    if (vehicle[0x300] != 0) {
        *(f32 *)(vehicle + 0x278) = *(f32 *)(pvars + 0xF8) - D_L39_0024ACD4 * 0.000400000019f;
        func_L01_0040E728(velocity, velocity, speed);
    } else {
        func_L01_0040E6B8(velocity, velocity, speed);
    }
    func_L39_00532550(moby);
    if (vehicle[0x300] == 0) {
        func_L39_005BC798(moby + 0xC0, moby + 0xF0, vehicle + 0x284, pvars + 0x100, D_L39_0024ACE4, D_L39_0024ACE8,
                          D_L39_0024ACEC);
    } else {
        *(u128_00532BE0 *)(pvars + 0x100) = *(u128_00532BE0 *)&D_L39_00243F20_00532550;
        func_L39_005BC798(moby + 0xC0, moby + 0xF0, vehicle + 0x284, pvars + 0x100, D_L39_0024ACE4, D_L39_0024ACE8,
                          D_L39_0024ACEC);
    }
    *(u128_00532BE0 *)(pvars + 0xF0) = *(u128_00532BE0 *)(vehicle + 0x270);
    if (vehicle[0x300] != 0) {
        (*(u16 *)(vehicle + 0x302))++;
    } else {
        *(u16 *)(vehicle + 0x302) = 0;
        *(f32 *)(pvars + 0x144) = *(f32 *)(moby + 0x18);
    }
    func_L39_00532698(moby, (S_00532698 *)vehicle, (vu0_v4 *)(moby + 0x10), (vu0_v4 *)velocity, (vu0_v4 *)&hit_info, &hit_flag,
                      fabs_asm(*(f32 *)(vehicle + 0x310)), D_L39_0024ACD8, D_L39_0024ACDC);
    if (driver != 0) {
        *(u128_00532BE0 *)(*(u8 **)(driver + 0x2524) + 0x10) = *(u128_00532BE0 *)(moby + 0x10);
        *(u128_00532BE0 *)(*(u8 **)(driver + 0x2524) + 0xF0) = *(u128_00532BE0 *)(moby + 0xF0);
    }
    func_L39_0066A398(vehicle, 50.0f);
    *(u128_00532BE0 *)(vehicle + 0x230) = *(u128_00532BE0 *)(moby + 0x10);
    *(u128_00532BE0 *)(vehicle + 0x240) = *(u128_00532BE0 *)(moby + 0xF0);
    *(u128_00532BE0 *)(vehicle + 0x250) = *(u128_00532BE0 *)(moby + 0x10);
    *(u128_00532BE0 *)(vehicle + 0x260) = *(u128_00532BE0 *)(moby + 0xF0);
}
/* localdecomp:end func_L39_00532BE0 */
