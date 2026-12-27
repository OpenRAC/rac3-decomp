#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/vehicle_type2_fire.h"
#include "structs/moby.h"
#include "structs/globals_vehicles.h"
#include "structs/vehicles_types.h"
#include "structs/mp_match.h"

extern VehicleType2BoltSpawnResult *energy_bolt_spawn(f32, void *, s32, void *, s32, s32, s32, s32);

/* localdecomp:start func_L39_0052CF70 */
#include "vu0.h"


typedef struct VehicleType2FirePvars {
    u8 pad0[0x1D8];
    s32 muzzle_index;
    s32 fire_cooldown;
    u8 pad1E0[0x1F8 - 0x1E0];
    VehicleType2FireSeat *unk_1F8;
    u8 pad1FC[4];
    u8 unk_200[0x10];
    u8 pad210[0x28C - 0x210];
    s32 moby;
    u8 pad290[0x2A0 - 0x290];
    f32 unk_2A0[4];
    f32 lock_progress;
    u8 pad2B4[0x310 - 0x2B4];
    vu0_q aim_point;
} VehicleType2FirePvars;


extern struct MpMatchSettings *mp_staging_match_settings;
/* per-function alias: the file declares `vehicle_type2_bolt_damage` without a section, which this function reads through $gp */
extern f32 vehicle_type2_bolt_damage __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AAE0_0052CF70, 4");
extern s32 timer_tick(void *);
extern void moby_joint_matrix(void *, s32, void *);
extern f32 vec_distance(void *, void *);
extern void moby_aim_point_mp(s32, void *, s32);
extern void vec_scale(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 rumble_start_id(s32, void *);
extern s32 shot_event_send(void *, s32, void *, s32, void *);

/*
 * Fires the driver's twin guns while a fire button is held: aims from the current muzzle at the
 * aim point (leading towards the locked target once the lock is at least 0.9), spawns the
 * projectile with rumble, sends the shot event, then switches muzzle and waits 7 frames. 0xA :
 * 0xB' (movn), the u32 -1 argument, sda float with section(".sdata") + .extern 4.
 */
void vehicle_type2_fire(struct Moby *moby) {
    VehicleType2FirePvars *pvars = *(struct VehicleType2FirePvars **)&moby->pvar;
    VehicleType2FireDriver *driver = pvars->unk_1F8->driver;
    struct {
        u8 m[0x30];
        vu0_q v30;
        vu0_q v40;
        vu0_q v50;
        vu0_q v60;
    } aim;
    f32 lock_blend;
    f32 facing_dot;
    struct Moby *projectile;
    struct MpMatchSettings *match_settings;
    s32 style;

    timer_tick(&pvars->fire_cooldown);
    if (pvars->fire_cooldown > 0) {
        return;
    }
    if (driver->unk_320 > 0) {
        return;
    }
    if ((driver->unk_2534->unk_1A0 & 0xA8) == 0) {
        return;
    }
    moby_joint_matrix(moby, pvars->muzzle_index, &aim);
    if (pvars->lock_progress >= 0.9f) {
        f32 lead;

        lock_blend = (pvars->lock_progress - 0.9f) / 0.100000024f;
        lead = vec_distance(&aim.v30, &pvars->aim_point) / 1.5000001f;
        moby_aim_point_mp(pvars->moby, &aim.v50, 0);
        vec_scale(&aim.v60, pvars->unk_2A0, lead * lock_blend);
        vec_add_ab(&aim.v50, &aim.v50, &aim.v60);
    } else {
        aim.v50 = pvars->aim_point;
    }
    vec_sub_ab(&aim.v40, &aim.v50, &aim.v30);
    facing_dot = vec3_dot(&aim.v40, &aim);
    if (facing_dot > 0.0f) {
        vec_set_length(&aim.v40, &aim.v40, 1.5000001f);
    } else {
        vec_set_length(&aim.v40, pvars->unk_200, 1.5000001f);
    }
    match_settings = mp_staging_match_settings;
    style = driver->team;
    if (match_settings->mode == 2) {
        style = 0;
    }
    projectile = ((struct Moby *(*)(f32, void *, void *, void *, s32, u32, s32, s32))energy_bolt_spawn)(vehicle_type2_bolt_damage, moby, &aim.v40, &aim.v30, 0, -1, 1, style);
    rumble_start_id(0x1B, driver->unk_2534);
    if (projectile != 0) {
        projectile->guber = driver->guber;
        ((VehicleType2BoltPvars *)projectile->pvar)->unk_30 = shot_event_send(driver, pvars->muzzle_index == 0 ? 0xA : 0xB, projectile, 0, &aim.v40);
    }
    pvars->muzzle_index = (pvars->muzzle_index + 1) & 1;
    pvars->fire_cooldown = 7;
}
/* localdecomp:end func_L39_0052CF70 */
