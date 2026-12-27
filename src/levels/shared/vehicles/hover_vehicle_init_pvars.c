#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"

/* localdecomp:start func_L39_00543818 */
#include "vu0.h"
extern s32 current_level_mp;
extern s32 world_up_mp[2];
extern void joint_layer_hook(struct Moby *, s32, u8 *);
extern void mat3_identity(u8 *);
extern void moby_set_state(struct Moby *, s32, s32);

/* Initializes a vehicle's pvars: clears its motion, sets its maximum health by level (100 to
   400), its ammunition and timers, hooks its joint layers and copies its starting position and
   axes. */
void hover_vehicle_init_pvars(struct Moby *moby) {
    struct HoverVehicleVars *pvars;
    s32 i;
    s32 level;

    pvars = moby->pvar;
    qzero(&pvars->drift_offset);
    qzero(&pvars->unk_2A0);
    qzero(&pvars->unk_2B0);
    qzero(&pvars->drift_velocity);
    level = current_level_mp;
    pvars->unk_350 = 0;
    pvars->unk_354 = 0;
    if (level == 0x12) {
        pvars->damage.max_health = 0x190;
        pvars->damage.health = 400.0f;
    } else if (level == 0x14) {
        pvars->damage.max_health = 0x190;
        pvars->damage.health = 400.0f;
    } else if (level == 0x1A) {
        pvars->damage.max_health = 0x12C;
        pvars->damage.health = 300.0f;
    } else if (level == 0x1D) {
        pvars->damage.max_health = 0x64;
        pvars->damage.health = 100.0f;
    } else {
        pvars->damage.max_health = 0x96;
        pvars->damage.health = 150.0f;
    }
    pvars->damage.life_state = 3;
    pvars->damage.look_distance = 0x1E;
    pvars->damage.look_height = 0x20;
    moby->scale = moby->pclass->scale * 0.8f;
    pvars->position2_z = moby->position.z;
    qzero(&pvars->unk_2C0);
    pvars->unk_390 = 0.05235988f;
    pvars->unk_3AC = -1;
    pvars->timer = 8;
    pvars->timer2 = 0x15;
    pvars->unk_3DC = 5;
    pvars->unk_3E0 = 0x32;
    pvars->unk_388 = 0;
    pvars->unk_38C = 0;
    pvars->unk_394 = 0;
    pvars->unk_39C = 0;
    pvars->unk_398 = 0;
    pvars->unk_3A0 = 0;
    pvars->unk_360 = 0;
    pvars->unk_364 = 0;
    pvars->unk_3A4 = 0;
    pvars->unk_3A8 = 0;
    pvars->joint = 0;
    pvars->unk_381 = 0;
    pvars->unk_3B8 = 0;
    pvars->timer_37E = 0;
    pvars->unk_374 = 0;
    pvars->unk_378 = 0;
    pvars->unk_37C = 0;
    pvars->counter = 0;
    pvars->unk_3E8 = 0;
    for (i = 0; i < 2; i++) {
        struct HoverVehicleInitRecord *e = (u8 *)pvars + i * 0x40;
        if (e->unk_91 == 0) {
            joint_layer_hook(moby, i + 4, (u8 *)&pvars->unk_70[32] + i * 0x40);
        }
        if (e->unk_111 == 0) {
            joint_layer_hook(moby, i + 2, (u8 *)&pvars->unk_70[160] + i * 0x40);
        }
        if (e->unk_191 == 0) {
            joint_layer_hook(moby, i + 9, (u8 *)&pvars->unk_70[288] + i * 0x40);
        }
    }
    mat3_identity(&pvars->unk_2D0);
    *(vu0_q *)&pvars->radial = *(vu0_q *)world_up_mp;
    pvars->unk_3BC = 1;
    moby_set_state(moby, 0, 2);
    pvars->start_position = moby->position;
    pvars->unk_2D0 = moby->matrix[0];
    pvars->unk_2E0 = moby->matrix[1];
    pvars->unk_2F0 = moby->matrix[2];
}
/* localdecomp:end func_L39_00543818 */
