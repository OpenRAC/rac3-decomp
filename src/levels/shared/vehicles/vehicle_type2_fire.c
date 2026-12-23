#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/vehicle_type2_fire.h"

/* declared by functions of L39_0052CE80.c, which this file was cut from */
typedef struct { u8 pad[0x90]; s32 f90; } VehicleType2BoltSpawnResult;
extern VehicleType2BoltSpawnResult *energy_bolt_spawn(f32, void *, s32, void *, s32, s32, s32, s32);

/* localdecomp:start func_L39_0052CF70 */
/* Log: needs --flags=-mvu0-use-vf0-vf2 --mode S --as ps2as. Compared with retail ignoring nops: every instruction equal; the only
   difference is retail's 'nop nop' before each of the two div.s (no row in config/levels/divs_nops.txt for this function: counts 2 2).
   Keys: compare o->f2B0 directly (not through a local), f21 declared in the if block, k = m->w2548 then 'if (w180 == 2) k = 0'
   (movz), 'o->w1D8 == 0 ? 0xA : 0xB' (movn), the u32 -1 argument, sda float with section(".sdata") + .extern 4. */
#include "vu0.h"

typedef struct VehicleType2FirePad {
    u8 pad0[0x1A0];
    u32 w1A0;
} VehicleType2FirePad;

typedef struct VehicleType2FireDriver {
    s32 w0;
    u8 pad4[0x320 - 4];
    s16 h320;
    u8 pad322[0x2534 - 0x322];
    VehicleType2FirePad *p2534;
    u8 pad2538[0x2548 - 0x2538];
    s32 w2548;
} VehicleType2FireDriver;

typedef struct VehicleType2FireSeat {
    u8 pad0[0x2D8];
    VehicleType2FireDriver *p2D8;
} VehicleType2FireSeat;

typedef struct VehicleType2FirePvars {
    u8 pad0[0x1D8];
    s32 muzzle_index;
    s32 fire_cooldown;
    u8 pad1E0[0x1F8 - 0x1E0];
    VehicleType2FireSeat *p1F8;
    u8 pad1FC[4];
    u8 b200[0x10];
    u8 pad210[0x28C - 0x210];
    s32 w28C;
    u8 pad290[0x2A0 - 0x290];
    f32 f2A0[4];
    f32 lock_progress;
    u8 pad2B4[0x310 - 0x2B4];
    vu0_q aim_point;
} VehicleType2FirePvars;

typedef struct VehicleType2FireMoby {
    u8 pad0[0x68];
    VehicleType2FirePvars *p68;
} VehicleType2FireMoby;

typedef struct VehicleType2BoltPvars {
    u8 pad0[0x30];
    s32 w30;
} VehicleType2BoltPvars;

typedef struct VehicleType2BoltMoby {
    u8 pad0[0x68];
    VehicleType2BoltPvars *p68;
    u8 pad6C[0x90 - 0x6C];
    s32 w90;
} VehicleType2BoltMoby;

typedef struct VehicleType2FireMatchSettings {
    u8 pad0[0x180];
    s32 w180;
} VehicleType2FireMatchSettings;

extern VehicleType2FireMatchSettings *mp_staging_match_roster;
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

/* Fires the driver's twin guns while a fire button is held: aims from the current muzzle at the
   aim point (leading towards the locked target once the lock is at least 0.9), spawns the
   projectile with rumble, sends the shot event, then switches muzzle and waits 7 frames. */
void vehicle_type2_fire(VehicleType2FireMoby *moby) {
    VehicleType2FirePvars *pvars = moby->p68;
    VehicleType2FireDriver *driver = pvars->p1F8->p2D8;
    struct {
        u8 m[0x30];
        vu0_q v30;
        vu0_q v40;
        vu0_q v50;
        vu0_q v60;
    } aim;
    f32 lock_blend;
    f32 facing_dot;
    VehicleType2BoltMoby *projectile;
    VehicleType2FireMatchSettings *match_settings;
    s32 style;

    timer_tick(&pvars->fire_cooldown);
    if (pvars->fire_cooldown > 0) {
        return;
    }
    if (driver->h320 > 0) {
        return;
    }
    if ((driver->p2534->w1A0 & 0xA8) == 0) {
        return;
    }
    moby_joint_matrix(moby, pvars->muzzle_index, &aim);
    if (pvars->lock_progress >= 0.9f) {
        f32 lead;

        lock_blend = (pvars->lock_progress - 0.9f) / 0.100000024f;
        lead = vec_distance(&aim.v30, &pvars->aim_point) / 1.5000001f;
        moby_aim_point_mp(pvars->w28C, &aim.v50, 0);
        vec_scale(&aim.v60, pvars->f2A0, lead * lock_blend);
        vec_add_ab(&aim.v50, &aim.v50, &aim.v60);
    } else {
        aim.v50 = pvars->aim_point;
    }
    vec_sub_ab(&aim.v40, &aim.v50, &aim.v30);
    facing_dot = vec3_dot(&aim.v40, &aim);
    if (facing_dot > 0.0f) {
        vec_set_length(&aim.v40, &aim.v40, 1.5000001f);
    } else {
        vec_set_length(&aim.v40, pvars->b200, 1.5000001f);
    }
    match_settings = mp_staging_match_roster;
    style = driver->w2548;
    if (match_settings->w180 == 2) {
        style = 0;
    }
    projectile = ((VehicleType2BoltMoby *(*)(f32, void *, void *, void *, s32, u32, s32, s32))energy_bolt_spawn)(vehicle_type2_bolt_damage, moby, &aim.v40, &aim.v30, 0, -1, 1, style);
    rumble_start_id(0x1B, driver->p2534);
    if (projectile != 0) {
        projectile->w90 = driver->w0;
        projectile->p68->w30 = shot_event_send(driver, pvars->muzzle_index == 0 ? 0xA : 0xB, projectile, 0, &aim.v40);
    }
    pvars->muzzle_index = (pvars->muzzle_index + 1) & 1;
    pvars->fire_cooldown = 7;
}
/* localdecomp:end func_L39_0052CF70 */
