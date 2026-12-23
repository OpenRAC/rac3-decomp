#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00530B00 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00530B00;
typedef struct {
    u8 pad0[0x270];
    V_00530B00 f270;
    u8 pad280[0x2D8 - 0x280];
    u8 *f2D8;
    u8 pad2DC[0x2E8 - 0x2DC];
    s32 f2E8;
    u8 pad2EC[0x310 - 0x2EC];
    f32 f310;
} VehicleType0AnimRecord;
typedef struct {
    u8 pad0[0x2B0];
    u8 f2B0[0x100];
    u8 f3B0[0x6D0 - 0x3B0];
    VehicleType0AnimRecord *f6D0;
    u8 pad6D4[0x6F0 - 0x6D4];
    f32 f6F0;
    f32 f6F4;
    u8 pad6F8[0x74C - 0x6F8];
    f32 f74C;
    f32 f750;
} VehicleType0AnimVars;
typedef struct {
    u8 pad0[0x18];
    f32 f18;
    u8 pad1C[0x68 - 0x1C];
    VehicleType0AnimVars *f68;
    u8 pad6C[0xBC - 0x6C];
    u8 state;
    u8 padBD[3];
    V_00530B00 fC0;
    V_00530B00 fD0;
    V_00530B00 fE0;
    f32 fF0;
    f32 fF4;
} VehicleType0AnimMoby;
__asm__(".extern D_L39_0024AC1C, 4");
extern f32 vehicle_type0_part_tilt_per_speed;
__asm__(".extern D_L39_0024AC20, 4");
extern f32 vehicle_type0_part_steer_limit;
__asm__(".extern D_L39_0024AC24, 4");
extern f32 vehicle_type0_part_steer_gain;
__asm__(".extern D_L39_0024AC2C, 4");
extern f32 vehicle_type0_part_steer_spring_gain;
__asm__(".extern D_L39_0024AC30, 4");
extern f32 vehicle_type0_part_steer_spring_damping;
__asm__(".extern D_L39_0024AB10, 8");
extern u8 vehicle_type0_burn_points[] __attribute__((section(".sdata")));
extern s32 moby_play_sound_mp(s32, s32, void *);
extern f32 rand_range_mp(f32, f32);
extern void vec_scale(void *, void *, f32);
extern s32 rand_int_mp(s32, s32);
extern void hover_vehicle_splash_spawn(void *, void *, s32, s32, s32);
extern s32 timer_tick(void *);
extern f32 angle_add(f32, f32);
extern f32 angle_spring(s32, f32, s32, f32, f32, f32, s32);
extern void matrix_from_angles_xyz(void *, void *);
extern void hover_vehicle_front_pod_pose(void *, s32);
extern void hover_vehicle_sprung_pod_pose(void *, s32);
extern void vehicle_spawn_damage_effects(int a, u8 *b, int c, void *d);
/* Per-frame visuals of the vehicle: while it is wrecked in state 11 it sinks, spins and
   splashes; it turns the two rear parts by the speed and the passenger's steering, poses the
   four hover pods and emits damage smoke. */
void vehicle_type0_animate(VehicleType0AnimMoby *moby) {
    V_00530B00 vec;
    V_00530B00 tmp_vec;
    VehicleType0AnimVars *pvars = moby->f68;
    VehicleType0AnimRecord *vehicle = pvars->f6D0;

    if (moby->state == 11) {
        if (vehicle->f2E8 >= 0x94) {
            if (vehicle->f2E8 == 0x96) {
                moby_play_sound_mp(10, 0, moby);
            }
            vec_scale(&vec, &moby->fC0, rand_range_mp(-1.5f, 1.5f));
            vec_scale(&tmp_vec, &moby->fD0, rand_range_mp(-1.5f, 1.5f));
            vec_add_ba(&vec, &vec, &tmp_vec);
            vec_scale(&tmp_vec, &moby->fE0, rand_range_mp(-1.0f, 0.0f));
            vec_add_ab(&vec, &vec, &tmp_vec);
            hover_vehicle_splash_spawn(moby, &vec, 5, rand_int_mp(0x14, 0x23), 2);
        }
        moby->fF0 += 0.003f;
        moby->fF4 += 0.003f;
        moby->f18 -= 0.01f;
        vehicle->f310 = 0.0f;
        qzero(&vehicle->f270);
        timer_tick(&vehicle->f2E8);
    }
    pvars->f6F4 = vehicle->f310 * vehicle_type0_part_tilt_per_speed;
    pvars->f6F0 = angle_add(pvars->f6F0, pvars->f6F4);
    if (vehicle->f2D8 != 0) {
        angle_spring((s32)&pvars->f74C, *(f32 *)(vehicle->f2D8 + 0x110) * vehicle_type0_part_steer_gain, (s32)&pvars->f750,
                          vehicle_type0_part_steer_spring_gain * 0.017453292f * 0.00040000002f, vehicle_type0_part_steer_spring_damping * 0.017453292f * 0.00040000002f, 0.0f, 0);
        if (vehicle_type0_part_steer_limit < pvars->f74C) {
            pvars->f74C = vehicle_type0_part_steer_limit;
        }
        if (pvars->f74C < -vehicle_type0_part_steer_limit) {
            pvars->f74C = -vehicle_type0_part_steer_limit;
        }
    }
    qzero(&vec);
    vec.x = pvars->f6F0;
    vec.y = pvars->f74C;
    matrix_from_angles_xyz(pvars->f2B0, &vec);
    qzero(&vec);
    vec.x = pvars->f6F0;
    vec.y = -pvars->f74C;
    matrix_from_angles_xyz(pvars->f3B0, &vec);
    hover_vehicle_front_pod_pose(pvars, 0);
    hover_vehicle_front_pod_pose(pvars, 1);
    hover_vehicle_sprung_pod_pose(pvars, 2);
    hover_vehicle_sprung_pod_pose(pvars, 3);
    vehicle_spawn_damage_effects((int)vehicle, (u8 *)moby, 5, vehicle_type0_burn_points);
}
/* localdecomp:end func_L39_00530B00 */
