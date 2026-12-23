#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00533790 */
typedef int u128_00533790 __attribute__((mode(TI)));

typedef struct VehicleShotSpawnVars {
    u128_00533790 v0;
    f32 f10;
    s32 x14;
    f32 f18;
    s32 x1C;
    s32 x20;
    s32 x24;
    s32 *x28;
    u8 b2C;
    u8 b2D;
    u8 pad2E[0x12];
    u128_00533790 v40;
} VehicleShotSpawnVars;

typedef struct VehicleShotSpawnMoby {
    u8 pad0[0x10];
    u128_00533790 v10;
    u8 b20;
    u8 pad21[0xF];
    u8 b30;
    u8 pad31;
    s16 h32;
    u16 h34;
    u8 pad36[0x32];
    VehicleShotSpawnVars *x68;
    u8 pad6C[0x24];
    s32 x90;
    u8 pad94[4];
    s32 x98;
    u8 pad9C[0x1C];
    void *xB8;
} VehicleShotSpawnMoby;

extern u8 *moby_spawn(s32, s32);
extern f32 rand_angle_mp(void);
extern void moby_sounds_stop_mp(void *, s32);
extern void vehicle_shot_predict_impact(void *);

/* Spawns a projectile (class 0x1095) at the given position and velocity for an owner, records
   its damage and ID and predicts its first impact. Returns the moby, or 0. */
VehicleShotSpawnMoby *vehicle_shot_spawn(void *owner, s32 *owner_id, u128_00533790 *position, u128_00533790 *velocity, f32 damage, s32 damage_flags, s32 variant) {
    VehicleShotSpawnMoby *moby;
    VehicleShotSpawnVars *pvars;
    s32 ff;

    moby = (VehicleShotSpawnMoby *)moby_spawn(0x1095, 0x80);
    if (moby != 0) {
        moby->xB8 = owner;
        ff = 0xFF;
        moby->h32 = ff;
        moby->b30 = ff;
        moby->b20 = 0;
        pvars = moby->x68;
        moby->v10 = *position;
        {
            u128_00533790 vel = *velocity;
            pvars->x1C = damage_flags;
            pvars->v0 = vel;
        }
        pvars->f10 = rand_angle_mp();
        pvars->f18 = damage;
        pvars->x14 = 0;
        pvars->x20 = variant;
        pvars->b2C = 0xA0;
        pvars->x24 = 0;
        pvars->x28 = owner_id;
        pvars->b2D = 0;
        pvars->v40 = *position;
        moby->x98 = 0;
        moby->h34 = (moby->h34 | 0x41) & 0xEFFF;
        moby_sounds_stop_mp(moby, 1);
        moby->x90 = *owner_id;
        vehicle_shot_predict_impact(moby);
    }
    return moby;
}
/* localdecomp:end func_L39_00533790 */
