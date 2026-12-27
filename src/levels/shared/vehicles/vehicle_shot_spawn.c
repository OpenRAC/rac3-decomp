#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/vehicles_types.h"
#include "structs/moby.h"

/* localdecomp:start func_L39_00533790 */


extern u8 *moby_spawn(s32, s32);
extern f32 rand_angle_mp(void);
extern void moby_sounds_stop_mp(void *, s32);
extern void vehicle_shot_predict_impact(void *);

/* Spawns a projectile (class 0x1095) at the given position and velocity for an owner, records
   its damage and ID and predicts its first impact. Returns the moby, or 0. */
struct Moby *vehicle_shot_spawn(void *owner, s32 *owner_id, vu0_q *position, vu0_q *velocity, f32 damage, s32 damage_flags, s32 variant) {
    struct Moby *moby;
    VehicleShotSpawnVars *pvars;
    s32 ff;

    moby = (struct Moby *)moby_spawn(0x1095, 0x80);
    if (moby != 0) {
        *(void **)&moby->parent = owner;
        ff = 0xFF;
        moby->draw_dist = ff;
        moby->update_dist = ff;
        moby->state = 0;
        pvars = *(VehicleShotSpawnVars **)&moby->pvar;
        *(vu0_q *)&moby->position = *position;
        {
            vu0_q vel = *velocity;
            pvars->damage_flags = damage_flags;
            pvars->vel = vel;
        }
        pvars->angle = rand_angle_mp();
        pvars->damage = damage;
        pvars->unk_14 = 0;
        pvars->variant = variant;
        pvars->unk_2C = 0xA0;
        pvars->unk_24 = 0;
        pvars->owner_id = owner_id;
        pvars->unk_2D = 0;
        pvars->unk_40 = *position;
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop_mp(moby, 1);
        *(s32 *)&moby->guber = *owner_id;
        vehicle_shot_predict_impact(moby);
    }
    return moby;
}
/* localdecomp:end func_L39_00533790 */
