#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/vehicle_update_riding_hero.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/moby.h"


/* localdecomp:start func_L18_00350FB0 */

extern void moby_point_position(void *, s32, void *);
extern void map_reveal_around(void *);
extern struct Hero hero;
extern s32 level_current;

typedef struct {
    /* 0x000 */ u8 pad_00[0x290];
    /* 0x290 */ vu0_q unk_290;
} VehicleRideMobyVars;

__asm__(".extern D_001D545C, 16");

/* Keeps the hero riding the vehicle: places the hero on joint 8 with the vehicle's rotation and
   velocity and updates the point the hero structure tracks just above the vehicle. */
void vehicle_update_riding_hero(struct Moby *vehicle) {
    vu0_q *ratchet_velocity = &hero.vel;
    vu0_q *hero_pos;

    *ratchet_velocity = ((VehicleRideMobyVars *)*(u8 **)&vehicle->pvar)->unk_290;
    moby_point_position(vehicle, 8, &hero.body_moby->position);
    hero_pos = &hero.pos;
    *hero_pos = *(vu0_q *)&((struct Moby *)hero.body_moby)->position;
    *(vu0_q *)&*(vu0_q *)&((struct Moby *)hero.body_moby)->rotation = *(vu0_q *)&vehicle->rotation;
    *(vu0_q *)&hero.rot = *(vu0_q *)&((struct Moby *)hero.body_moby)->rotation;
    hero.look_cam_ready = 1;
    *(vu0_q *)&hero.body_center = *(vu0_q *)&vehicle->position;
    hero.body_center.z += 0.5f;
    if (level_current == 0x1A) {
        map_reveal_around(hero_pos);
    }
}
/* localdecomp:end func_L18_00350FB0 */
