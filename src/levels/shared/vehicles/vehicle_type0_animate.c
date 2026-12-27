#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/vehicles_types.h"

/* localdecomp:start func_L39_00530B00 */
#include "vu0.h"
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
void vehicle_type0_animate(struct Moby *moby) {
    vu0_v4 vec;
    vu0_v4 tmp_vec;
    VehicleType0AnimVars *pvars = moby->pvar;
    VehicleType0AnimRecord *vehicle = pvars->unk_6D0;

    if (moby->class_byte == 11) {
        if (vehicle->unk_2E8 >= 0x94) {
            if (vehicle->unk_2E8 == 0x96) {
                moby_play_sound_mp(10, 0, moby);
            }
            vec_scale(&vec, &moby->matrix[0], rand_range_mp(-1.5f, 1.5f));
            vec_scale(&tmp_vec, &moby->matrix[1], rand_range_mp(-1.5f, 1.5f));
            vec_add_ba(&vec, &vec, &tmp_vec);
            vec_scale(&tmp_vec, &moby->matrix[2], rand_range_mp(-1.0f, 0.0f));
            vec_add_ab(&vec, &vec, &tmp_vec);
            hover_vehicle_splash_spawn(moby, &vec, 5, rand_int_mp(0x14, 0x23), 2);
        }
        moby->rotation.x += 0.003f;
        moby->rotation.y += 0.003f;
        moby->position.z -= 0.01f;
        vehicle->unk_310 = 0.0f;
        qzero(&vehicle->unk_270);
        timer_tick(&vehicle->unk_2E8);
    }
    pvars->unk_6F4 = vehicle->unk_310 * vehicle_type0_part_tilt_per_speed;
    pvars->unk_6F0 = angle_add(pvars->unk_6F0, pvars->unk_6F4);
    if (vehicle->unk_2D8 != 0) {
        angle_spring((s32)&pvars->unk_74C, ((VehicleType0AnimRecordUnk2D8 *)vehicle->unk_2D8)->unk_110 * vehicle_type0_part_steer_gain, (s32)&pvars->unk_750,
                          vehicle_type0_part_steer_spring_gain * 0.017453292f * 0.00040000002f, vehicle_type0_part_steer_spring_damping * 0.017453292f * 0.00040000002f, 0.0f, 0);
        if (vehicle_type0_part_steer_limit < pvars->unk_74C) {
            pvars->unk_74C = vehicle_type0_part_steer_limit;
        }
        if (pvars->unk_74C < -vehicle_type0_part_steer_limit) {
            pvars->unk_74C = -vehicle_type0_part_steer_limit;
        }
    }
    qzero(&vec);
    vec.x = pvars->unk_6F0;
    vec.y = pvars->unk_74C;
    matrix_from_angles_xyz(pvars->unk_2B0, &vec);
    qzero(&vec);
    vec.x = pvars->unk_6F0;
    vec.y = -pvars->unk_74C;
    matrix_from_angles_xyz(pvars->unk_3B0, &vec);
    hover_vehicle_front_pod_pose(pvars, 0);
    hover_vehicle_front_pod_pose(pvars, 1);
    hover_vehicle_sprung_pod_pose(pvars, 2);
    hover_vehicle_sprung_pod_pose(pvars, 3);
    vehicle_spawn_damage_effects((int)vehicle, (u8 *)moby, 5, vehicle_type0_burn_points);
}
/* localdecomp:end func_L39_00530B00 */
