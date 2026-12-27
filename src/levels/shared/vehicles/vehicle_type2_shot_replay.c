#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/globals_ui.h"
#include "structs/mp_match.h"
#include "structs/moby.h"

/* localdecomp:start func_L39_0052CE80 */
typedef struct {
    /* 0x00 */ u8 pad[0x90];
    /* 0x90 */ s32 object_id;
} R_0052CE80;
typedef struct {
    /* 0x000 */ u8 pad[0x1D8];
    /* 0x1D8 */ s32 joint;
} VehicleType2GunVars;
__asm__(".extern D_L39_00241640, 16");
extern struct MpMatchSettings *mp_match_settings_ptr;
extern void moby_point_position(void *, s32, void *);
extern f32 vehicle_type2_bolt_damage;
extern R_0052CE80 *energy_bolt_spawn(f32, void *, s32, void *, s32, s32, s32, s32);

/* Replays a gun shot from a shot event: fires from muzzle joint 0 for event type 10 and joint 1
   otherwise, and gives the projectile the sender's object ID when one is supplied. */
void vehicle_type2_shot_replay(struct Moby *moby, s32 velocity, s32 target, s16 event_type, s32 style, u32 object_id) {
    VehicleType2GunVars *pvars = moby->pvar;
    u8 muzzle_pos[16];
    R_0052CE80 *projectile;
    if (event_type == 10) {
        pvars->joint = 0;
    } else {
        pvars->joint = 1;
    }
    moby_point_position(moby, pvars->joint, muzzle_pos);
    projectile = energy_bolt_spawn(vehicle_type2_bolt_damage, moby, velocity, muzzle_pos, 0x10001, target, 1, (mp_match_settings_ptr->mode != 2) ? style : 0);
    if (projectile != 0) {
        if (object_id != 0xFFFFFFFF) {
            projectile->object_id = object_id;
        }
    }
    pvars->joint = pvars->joint ^ 1;
}
/* localdecomp:end func_L39_0052CE80 */
