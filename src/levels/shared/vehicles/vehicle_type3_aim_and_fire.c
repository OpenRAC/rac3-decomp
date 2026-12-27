#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"
#include "structs/vehicles_types.h"

/* localdecomp:start func_L39_00532FE0 */
#include "vu0.h"


__asm__(".extern D_L39_0024ACF0, 4");
extern f32 vehicle_type3_yaw_rate;
__asm__(".extern D_L39_0024ACF4, 4");
extern f32 vehicle_type3_yaw_limit;
__asm__(".extern D_L39_0024ACF8, 4");
extern f32 vehicle_type3_pitch_max;
__asm__(".extern D_L39_0024ACFC, 4");
extern f32 vehicle_type3_pitch_min;
__asm__(".extern D_L39_0024AD00, 4");
extern f32 vehicle_type3_pitch_rate;
extern f32 angle_add(f32, f32);
extern void quat_from_axis_rotation(void *, s32, f32);
extern void vec_scale(void *, void *, f32);
extern s32 timer_tick(void *);
extern void moby_joint_matrix(void *, s32, void *);
extern s32 projectile_path_trace(f32, void *, void *, void *, void *, void *, void *, s32, s32, s32, s32);
extern u8 *deploy_canister_spawn_mp(s32, void *, void *, s32, s32, s32);
extern s32 shot_event_send(void *, s32, void *, s32, void *);


/* Aims and fires the type 3 vehicle's gun: the pad stick turns yaw and pitch within their
   limits, the gun picks an auto-aim target from joint 2, and a fire button shoots and sends the
   shot event with a 50-frame cooldown. */
void vehicle_type3_aim_and_fire(struct Moby *moby) {
    struct VehicleType3Vars *pvars = moby->pvar;
    struct VehicleRecord *driver = ((VehicleType3VarsVehicle *)pvars->vehicle)->driver;
    vu0_q muzzle_mtx[4];
    vu0_q muzzle_pos[1];
    vu0_q aim_dir;
    f32 stick;
    f32 angle;
    f32 limit;
    u8 *target_marker;

    stick = ((VehicleRecordUnk2534 *)driver->unk_2534)->stick;
    stick = stick * fabs_asm(stick);
    angle = angle_add(pvars->angle, stick * vehicle_type3_yaw_rate);
    limit = vehicle_type3_yaw_limit;
    pvars->angle = angle;
    if (angle > limit) {
        pvars->angle = limit;
    }
    if (pvars->angle < -vehicle_type3_yaw_limit) {
        pvars->angle = -vehicle_type3_yaw_limit;
    }
    quat_from_axis_rotation(pvars->unk_80, 2, pvars->angle);

    stick = ((VehicleRecordUnk2534 *)driver->unk_2534)->stick2;
    if (fabs_asm(stick) < 0.07f) {
        stick = 0.0f;
    } else {
        stick = (stick - 0.07f) / 0.93f;
    }
    stick = stick * fabs_asm(stick);
    angle = angle_add(pvars->angle2, stick * vehicle_type3_pitch_rate);
    limit = vehicle_type3_pitch_max;
    pvars->angle2 = angle;
    if (angle > limit) {
        pvars->angle2 = limit;
    }
    if (pvars->angle2 < vehicle_type3_pitch_min) {
        pvars->angle2 = vehicle_type3_pitch_min;
    }
    target_marker = pvars->unk_120;
    quat_from_axis_rotation(pvars->unk_C0, 1, pvars->angle2);

    moby_joint_matrix(moby, 2, muzzle_mtx);
    muzzle_pos[0] = muzzle_mtx[3];
    vec_scale(&aim_dir, muzzle_mtx, 0.94000006f);
    pvars->unk_164 = projectile_path_trace(0.008f, driver, muzzle_pos, &aim_dir, target_marker, pvars->unk_130, moby, 0, 0, 0, 0);
    timer_tick(&pvars->timer);
    if (pvars->timer <= 0) {
        if ((((struct VehicleType0DriverFireRecord *)driver->unk_2534)->unk_1A4 & 0x28) != 0) {
            shot_event_send(driver, 5, deploy_canister_spawn_mp((s32)moby, muzzle_pos, &aim_dir, 0, (s32)moby, (s32)driver), 0, target_marker);
            pvars->timer = 0x32;
        }
    }
}
/* localdecomp:end func_L39_00532FE0 */
