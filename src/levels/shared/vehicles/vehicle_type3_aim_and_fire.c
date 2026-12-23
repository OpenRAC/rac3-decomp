#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00532FE0 */
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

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
void vehicle_type3_aim_and_fire(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *driver = *(u8 **)(*(u8 **)(pvars + 0x160) + 0x2D8);
    u128_t muzzle_mtx[4];
    u128_t muzzle_pos[1];
    u128_t aim_dir;
    f32 stick;
    f32 angle;
    f32 limit;
    u8 *target_marker;

    stick = *(f32 *)(*(u8 **)(driver + 0x2534) + 0x100);
    stick = stick * fabs_asm(stick);
    angle = angle_add(*(f32 *)(pvars + 0x150), stick * vehicle_type3_yaw_rate);
    limit = vehicle_type3_yaw_limit;
    *(f32 *)(pvars + 0x150) = angle;
    if (angle > limit) {
        *(f32 *)(pvars + 0x150) = limit;
    }
    if (*(f32 *)(pvars + 0x150) < -vehicle_type3_yaw_limit) {
        *(f32 *)(pvars + 0x150) = -vehicle_type3_yaw_limit;
    }
    quat_from_axis_rotation(pvars + 0x80, 2, *(f32 *)(pvars + 0x150));

    stick = *(f32 *)(*(u8 **)(driver + 0x2534) + 0x104);
    if (fabs_asm(stick) < 0.07f) {
        stick = 0.0f;
    } else {
        stick = (stick - 0.07f) / 0.93f;
    }
    stick = stick * fabs_asm(stick);
    angle = angle_add(*(f32 *)(pvars + 0x154), stick * vehicle_type3_pitch_rate);
    limit = vehicle_type3_pitch_max;
    *(f32 *)(pvars + 0x154) = angle;
    if (angle > limit) {
        *(f32 *)(pvars + 0x154) = limit;
    }
    if (*(f32 *)(pvars + 0x154) < vehicle_type3_pitch_min) {
        *(f32 *)(pvars + 0x154) = vehicle_type3_pitch_min;
    }
    target_marker = pvars + 0x120;
    quat_from_axis_rotation(pvars + 0xC0, 1, *(f32 *)(pvars + 0x154));

    moby_joint_matrix(moby, 2, muzzle_mtx);
    muzzle_pos[0] = muzzle_mtx[3];
    vec_scale(&aim_dir, muzzle_mtx, 0.94000006f);
    *(s32 *)(pvars + 0x164) = projectile_path_trace(0.008f, driver, muzzle_pos, &aim_dir, target_marker, pvars + 0x130, moby, 0, 0, 0, 0);
    timer_tick(pvars + 0x168);
    if (*(s32 *)(pvars + 0x168) <= 0) {
        if ((*(s32 *)(*(u8 **)(driver + 0x2534) + 0x1A4) & 0x28) != 0) {
            shot_event_send(driver, 5, deploy_canister_spawn_mp((s32)moby, muzzle_pos, &aim_dir, 0, (s32)moby, (s32)driver), 0, target_marker);
            *(s32 *)(pvars + 0x168) = 0x32;
        }
    }
}
/* localdecomp:end func_L39_00532FE0 */
