#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"

/* localdecomp:start func_L39_00545498 */
#include "vu0.h"

extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern void vec_scale(void *, void *, f32);
extern void moby_wobble(void *, void *, void *, f32, f32, f32);
extern void moby_wobble_rows(void *, void *, void *, f32, f32, f32);

/* Makes a vehicle hover: bobs it on a sine wave and adds a slight wobble to its angles. */
void hover_vehicle_bob(struct Moby *moby) {
    struct HoverVehicle3Vars *pvars = moby->pvar;
    f32 bob;

    pvars->unk_358 = angle_add(pvars->unk_358, 0.024434611f);
    bob = fast_sin(pvars->unk_358) * 0.02f;
    pvars->bob = bob;
    if (pvars->unk_3BC != 0) {
        vu0_v4 old;
        moby->position.z = pvars->position_z + bob;
        old = moby->rotation;
        moby_wobble(moby, pvars->unk_360, pvars->unk_364, 0.02617994f, 0.009773845f, 0.04468043f);
        if (((struct HoverVehicleBobVehicle *)pvars->vehicle)->unk_2D8 != 0) {
            moby->rotation.x = angle_add(moby->rotation.x, old.x);
            moby->rotation.y = angle_add(moby->rotation.y, old.y);
        }
    } else {
        vu0_v4 tmp;
        vu0_q qa, qb;
        vec_scale(&tmp, &pvars->unk_3C0, bob);
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(pvars->unk_420));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(tmp));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(moby->position) : "j"(qa));
        moby_wobble_rows(moby, pvars->unk_360, pvars->unk_364, 0.02617994f, 0.009773845f, 0.04468043f);
    }
}
/* localdecomp:end func_L39_00545498 */

/* localdecomp:start func_L39_005455C8 */
#include "vu0.h"

extern f32 hover_bomb_gravity;
__asm__(".extern D_L39_0024AECC, 4");
extern void moby_point_position(void *, s32, void *);
extern f32 vec_length(void *);
extern u8 *mine_spawn_lobbed(void *, void *, void *, void *, s32, u32);
extern s32 shot_event_send(void *, s32, void *, s32, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x74];
    /* 0x74 */ s32 unk_74;
} HoverVehicleDropBombVars;


/* Drops a bomb from a vehicle's gunner seat onto a target, alternating between points 13 and 14
   and choosing the horizontal speed so that it lands there under gravity. A local shot
   (shooter_id -1) also sends the network event and starts the cooldown. */
void hover_vehicle_drop_bomb(struct Moby *moby, u8 *target, u32 shooter_id) {
    struct HoverVehicleVars *pvars;
    struct Moby *bomb;
    f32 muzzle[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));
    f32 f;
    f32 fall_time;
    f32 speed;
    f32 *dp;

    pvars = moby->pvar;
    if ((s32)((struct HoverVehicleDropBombRecord2 *)pvars->unk_384)->unk_2DC != 0) {
        moby_point_position(moby, pvars->unk_381 + 0xD, muzzle);
        f = muzzle[2] - ((vu0_v4 *) target)->z;
        vec_sub_ba(velocity, target, muzzle);
        velocity[2] = 0.0f;
        fall_time = sqrt_asm((f + f) / hover_bomb_gravity);
        f = vec_length(velocity);
        speed = f / fall_time;
        if (0.0f < f) {
            speed = speed / f;
            vec_scale(velocity, velocity, speed);
        } else {
            qzero(velocity);
        }
        bomb = mine_spawn_lobbed(moby, ((struct HoverVehicleDropBombRecord2 *)pvars->unk_384)->unk_2DC, muzzle, velocity, 1, shooter_id);
        if (bomb != 0) {
            if (shooter_id == 0xFFFFFFFF) {
                if ((s32)((struct HoverVehicleDropBombRecord2 *)pvars->unk_384)->unk_2DC != 0) {
                    ((HoverVehicleDropBombVars *)bomb->pvar)->unk_74 = shot_event_send(((struct HoverVehicleDropBombRecord2 *)pvars->unk_384)->unk_2DC, 9, bomb, 0, target);
                }
                pvars->unk_3B8 = 0x25;
            }
            pvars->unk_381 ^= 1;
        }
    }
}
/* localdecomp:end func_L39_005455C8 */
