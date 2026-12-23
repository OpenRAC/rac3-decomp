#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00532BE0 (src/levels/shared/L39_00532550.c) */
#include "vu0.h"
extern vu0_v4 D_L39_002440A0_00532550 __attribute__((section(".sdata")));
extern void func_003886E8(void *, void *, f32);
typedef struct {
    u8 pad0[0xAA];
    s16 hAA;
} VehicleSphereHitMoby;
typedef struct {
    u8 pad0[0x18];
    VehicleSphereHitMoby *f18;
    u8 pad1C[0x4];
    vu0_v4 f20;
    u8 pad30[0x10];
    vu0_v4 f40;
} VehicleSphereCollResult;
typedef struct {
    u8 pad0[0x300];
    u8 b300;
    u8 pad301[7];
    f32 f308;
} VehicleType3Record;
extern void func_003886E8(void *, void *, f32);

/* localdecomp:start func_L39_00532580 */
typedef int u128_00532BE0 __attribute__((mode(TI)));

__asm__(".extern D_L39_0024AD90_00532580, 4");
extern f32 D_L39_0024AD90_00532580;
__asm__(".extern D_L39_0024AD94_00532580, 4");
extern f32 D_L39_0024AD94_00532580;
__asm__(".extern D_L39_0024AD9C_00532580, 4");
extern f32 D_L39_0024AD9C_00532580;
__asm__(".extern D_L39_0024ADB0_00532580, 4");
extern f32 D_L39_0024ADB0_00532580;
__asm__(".extern D_L39_0024ADB4, 4");
extern f32 vehicle_type3_throttle_accel_cap_us;
__asm__(".extern D_L39_0024ADB8, 4");
extern f32 vehicle_type3_throttle_gain_us;
__asm__(".extern D_L39_0024ADBC, 4");
extern f32 vehicle_type3_throttle_damping_us;
__asm__(".extern D_L39_0024ADC0, 4");
extern f32 vehicle_type3_coast_accel_cap_us;
__asm__(".extern D_L39_0024ADC4, 4");
extern f32 vehicle_type3_coast_gain_us;
__asm__(".extern D_L39_0024ADC8, 4");
extern f32 vehicle_type3_coast_damping_us;
__asm__(".extern D_L39_0024ADD8, 4");
extern f32 vehicle_type3_idle_accel_cap_us;
__asm__(".extern D_L39_0024ADDC, 4");
extern f32 vehicle_type3_idle_gain_us;
__asm__(".extern D_L39_0024ADE0_00532580, 4");
extern f32 D_L39_0024ADE0_00532580;
__asm__(".extern D_L39_0024ADE4, 4");
extern f32 vehicle_type3_gravity_us;
__asm__(".extern D_L39_0024ADE8, 4");
extern f32 vehicle_type3_collision_height_us;
__asm__(".extern D_L39_0024ADEC, 4");
extern f32 vehicle_type3_collision_radius_us;
__asm__(".extern D_L39_0024ADF4, 4");
extern f32 vehicle_type3_tilt_gain_us;
__asm__(".extern D_L39_0024ADF8, 4");
extern f32 vehicle_type3_tilt_damping_us;
__asm__(".extern D_L39_0024ADFC, 4");
extern f32 vehicle_type3_tilt_max_rate_us;

extern void game_spring(f32 *, f32 *, f32, f32, f32, f32);
extern f32 func_003893C8(f32, f32);
extern f32 func_00389380(f32, f32);
extern f32 func_00388A28(f32, f32);
extern void func_0037E4B8(void *, f32, f32, f32);
extern s32 func_L01_0040C1F8(void *, void *, f32);
extern void clamp_vector_length(void *, void *, f32);
extern void vehicle_type3_ground_normal(u8 *);
extern s32 vehicle_type3_move_and_collide(u8 *, VehicleType3Record *, vu0_v4 *, vu0_v4 *, vu0_v4 *, s32 *, f32, f32, f32);
extern void tilt_towards_direction_mp(void *, void *, void *, void *, f32, f32, f32);
extern void vehicle_check_fallen(void *, f32);

void vehicle_type3_drive(u8 *a0) {
    s32 back = 0;
    u8 *p = *(u8 **)(a0 + 0x68);
    u8 *q = *(u8 **)(p + 0x160);
    f32 t0 = *(f32 *)(q + 0x310);
    u8 *g = *(u8 **)(q + 0x2D8);
    vu0_v4 v;
    struct {
        u128_00532BE0 a;
        u128_00532BE0 pos;
    } out;
    s32 k;
    u8 *pp;
    f32 x;
    f32 ang;
    f32 rot;
    f32 roll;

    k = 0;
    if (t0 < -0.0083333338f) {
        back = 1;
    }
    out.pos = *(u128_00532BE0 *)(a0 + 0x10);
    x = D_L39_0024AD90_00532580;
    if (g != 0) {
        f32 t = *(f32 *)(*(u8 **)(g + 0x2534) + 0x10C);
        if (t < 0.0f) {
            x *= -t;
        } else {
            x = D_L39_0024AD94_00532580 * -t;
        }
        if (x != 0.0f) {
            game_spring((f32 *)(q + 0x310), (f32 *)(p + 0x148), x * 0.016666668f, vehicle_type3_throttle_gain_us,
                              vehicle_type3_throttle_damping_us, vehicle_type3_throttle_accel_cap_us * 0.00027777778f);
        } else {
            game_spring((f32 *)(q + 0x310), (f32 *)(p + 0x148), 0.0f, vehicle_type3_coast_gain_us,
                              vehicle_type3_coast_damping_us, vehicle_type3_coast_accel_cap_us * 0.00027777778f);
        }
    } else {
        game_spring((f32 *)(q + 0x310), (f32 *)(p + 0x148), 0.0f, vehicle_type3_idle_gain_us,
                          D_L39_0024ADE0_00532580, vehicle_type3_idle_accel_cap_us * 0.00027777778f);
    }
    {
        f32 t = *(f32 *)(q + 0x310);
        if (t < 0.0f) {
            ang = -t;
        } else {
            ang = t;
        }
    }
    if (g != 0) {
        roll = *(f32 *)(g + 0x110) * D_L39_0024ADB0_00532580;
        if (back) {
            *(f32 *)(a0 + 0xF8) = func_003893C8(*(f32 *)(a0 + 0xF8), roll * 0.017453292f * 0.016666668f);
        } else {
            *(f32 *)(a0 + 0xF8) = func_00389380(*(f32 *)(a0 + 0xF8), roll * 0.017453292f * 0.016666668f);
        }
    }
    roll = 0.0f;
    if (q[0x300] != 0) {
        rot = func_00388A28(*(f32 *)(q + 0x270), *(f32 *)(q + 0x274));
    } else {
        roll = -*(f32 *)(a0 + 0xF4);
        if (back) {
            rot = func_00389380(*(f32 *)(a0 + 0xF8), 3.1415927f);
        } else {
            rot = *(f32 *)(a0 + 0xF8);
        }
    }
    func_0037E4B8(&v, ang, rot, roll);
    pp = q + 0x270;
    func_003886E8(&v, &v, D_L39_0024AD9C_00532580);
    vec_add_ab(q + 0x270, q + 0x270, &v);
    if (q[0x300] != 0) {
        *(f32 *)(q + 0x278) = *(f32 *)(p + 0xF8) - vehicle_type3_gravity_us * 0.00027777778f;
        func_L01_0040C1F8(pp, pp, ang);
    } else {
        clamp_vector_length(pp, pp, ang);
    }
    vehicle_type3_ground_normal(a0);
    if (q[0x300] == 0) {
        tilt_towards_direction_mp(a0 + 0xC0, a0 + 0xF0, q + 0x284, p + 0x100, vehicle_type3_tilt_gain_us, vehicle_type3_tilt_damping_us,
                          vehicle_type3_tilt_max_rate_us);
    } else {
        *(u128_00532BE0 *)(p + 0x100) = *(u128_00532BE0 *)&D_L39_002440A0_00532550;
        tilt_towards_direction_mp(a0 + 0xC0, a0 + 0xF0, q + 0x284, p + 0x100, vehicle_type3_tilt_gain_us, vehicle_type3_tilt_damping_us,
                          vehicle_type3_tilt_max_rate_us);
    }
    *(u128_00532BE0 *)(p + 0xF0) = *(u128_00532BE0 *)(q + 0x270);
    if (q[0x300] != 0) {
        (*(u16 *)(q + 0x302))++;
    } else {
        *(u16 *)(q + 0x302) = 0;
        *(f32 *)(p + 0x144) = *(f32 *)(a0 + 0x18);
    }
    vehicle_type3_move_and_collide(a0, (VehicleType3Record *)q, (vu0_v4 *)(a0 + 0x10), (vu0_v4 *)pp, (vu0_v4 *)&out, &k,
                      fabs_asm(*(f32 *)(q + 0x310)), vehicle_type3_collision_height_us, vehicle_type3_collision_radius_us);
    if (g != 0) {
        *(u128_00532BE0 *)(*(u8 **)(g + 0x2524) + 0x10) = *(u128_00532BE0 *)(a0 + 0x10);
        *(u128_00532BE0 *)(*(u8 **)(g + 0x2524) + 0xF0) = *(u128_00532BE0 *)(a0 + 0xF0);
    }
    vehicle_check_fallen(q, 50.0f);
    *(u128_00532BE0 *)(q + 0x230) = *(u128_00532BE0 *)(a0 + 0x10);
    *(u128_00532BE0 *)(q + 0x240) = *(u128_00532BE0 *)(a0 + 0xF0);
    *(u128_00532BE0 *)(q + 0x250) = *(u128_00532BE0 *)(a0 + 0x10);
    *(u128_00532BE0 *)(q + 0x260) = *(u128_00532BE0 *)(a0 + 0xF0);
}
/* localdecomp:end func_L39_00532580 */
