#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/moby.h"

/* localdecomp:start func_L39_005324E8 */
#include "vu0.h"



typedef struct {
    u8 pad0[0x270];
    vu0_q velocity;
    u8 pad280[0x308 - 0x280];
    f32 health;
    f32 unk_30C;
    s32 unk_310;
} VehicleType3Record;


extern vu0_q world_up_mp;
extern f32 vehicle_type3_grip;
__asm__(".extern D_L39_0024AC8C, 4");

/* Resets a type 3 vehicle: full health (40), no velocity, level up vector, and cleared aim,
   speed spring, target and fire cooldown. */
void vehicle_type3_reset(struct Moby *moby) {
    struct VehicleType3ResetVars *pvars = moby->pvar;
    VehicleType3Record *vehicle = pvars->vehicle;

    qzero(&vehicle->velocity);
    vehicle->health = 40.0f;
    vehicle->unk_310 = 0;
    vehicle->unk_30C = 40.0f;
    *(vu0_q *)&pvars->unk_100 = world_up_mp;
    pvars->unk_140 = 0;
    qzero(&pvars->unk_110);
    pvars->unk_144 = 0;
    pvars->unk_14C = vehicle_type3_grip;
    pvars->unk_148 = 0;
    pvars->unk_150 = 0;
    pvars->unk_154 = 0;
    pvars->unk_158 = 0;
    pvars->fire_cooldown = 0;
    pvars->target = 0;
    pvars->unk_15C = 0;
}
/* localdecomp:end func_L39_005324E8 */
