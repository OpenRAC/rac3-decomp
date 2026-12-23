#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005324E8 */
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_005324E8;

typedef struct {
    u8 pad0[0x270];
    u128_t velocity;
    u8 pad280[0x308 - 0x280];
    f32 health;
    f32 f30C;
    s32 f310;
} VehicleType3Record;

typedef struct {
    u8 pad0[0x100];
    V4_005324E8 f100;
    u128_t f110;
    u8 pad120[0x140 - 0x120];
    s32 f140;
    s32 f144;
    s32 f148;
    f32 f14C;
    s32 f150;
    s32 f154;
    s32 f158;
    s32 f15C;
    VehicleType3Record *f160;
    s32 target;
    s32 fire_cooldown;
} VehicleType3Vars;

extern u128_t world_up_mp;
extern f32 vehicle_type3_grip;
__asm__(".extern D_L39_0024AC8C, 4");

/* Resets a type 3 vehicle: full health (40), no velocity, level up vector, and cleared aim,
   speed spring, target and fire cooldown. */
void vehicle_type3_reset(u8 *moby) {
    VehicleType3Vars *pvars = *(VehicleType3Vars **)(moby + 0x68);
    VehicleType3Record *vehicle = pvars->f160;

    qzero(&vehicle->velocity);
    vehicle->health = 40.0f;
    vehicle->f310 = 0;
    vehicle->f30C = 40.0f;
    *(u128_t *)&pvars->f100 = world_up_mp;
    pvars->f140 = 0;
    qzero(&pvars->f110);
    pvars->f144 = 0;
    pvars->f14C = vehicle_type3_grip;
    pvars->f148 = 0;
    pvars->f150 = 0;
    pvars->f154 = 0;
    pvars->f158 = 0;
    pvars->fire_cooldown = 0;
    pvars->target = 0;
    pvars->f15C = 0;
}
/* localdecomp:end func_L39_005324E8 */
