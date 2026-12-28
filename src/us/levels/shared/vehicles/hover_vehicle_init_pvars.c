#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"

/* localdecomp:start func_L39_00542F90 */
#include "vu0.h"
extern s32 current_level_mp_us;
extern s32 world_up_mp_us[2];
extern void joint_layer_hook(struct Moby *, s32, u8 *);
extern void mat3_identity_us(u8 *);
extern void moby_set_state(struct Moby *, s32, s32);

/* Initializes a vehicle's pvars: clears its motion, sets its maximum health by level (100 to
   400), its ammunition and timers, hooks its joint layers and copies its starting position and
   axes. */
void hover_vehicle_init_pvars_us(struct Moby *a0) {
    struct HoverVehicleVars *s;
    s32 i;
    s32 m;

    s = a0->pvar;
    qzero(&s->drift_offset);
    qzero(&s->unk_2A0);
    qzero(&s->unk_2B0);
    qzero(&s->drift_velocity);
    m = current_level_mp_us;
    s->unk_350 = 0;
    s->unk_354 = 0;
    if (m == 0x12) {
        s->damage.max_health = 0x190;
        s->damage.health = 400.0f;
    } else if (m == 0x14) {
        s->damage.max_health = 0x190;
        s->damage.health = 400.0f;
    } else if (m == 0x1A) {
        s->damage.max_health = 0x12C;
        s->damage.health = 300.0f;
    } else if (m == 0x1D) {
        s->damage.max_health = 0x64;
        s->damage.health = 100.0f;
    } else {
        s->damage.max_health = 0x96;
        s->damage.health = 150.0f;
    }
    s->damage.life_state = 3;
    s->damage.look_distance = 0x1E;
    s->damage.look_height = 0x20;
    a0->scale = a0->pclass->scale * 0.8f;
    s->position2_z = a0->position.z;
    qzero(&s->unk_2C0);
    s->unk_390 = DEG_TO_RAD(150.0f) * NTSC_FRAME_TIME;
    s->unk_3AC = -1;
    s->timer = 8;
    s->timer2 = 0x19;
    s->unk_3DC = 5;
    s->unk_3E0 = 0x3C;
    s->unk_388 = 0;
    s->unk_38C = 0;
    s->unk_394 = 0;
    s->unk_39C = 0;
    s->unk_398 = 0;
    s->unk_3A0 = 0;
    s->unk_360 = 0;
    s->unk_364 = 0;
    s->unk_3A4 = 0;
    s->unk_3A8 = 0;
    s->joint = 0;
    s->unk_381 = 0;
    s->unk_3B8 = 0;
    s->timer_37E = 0;
    s->unk_374 = 0;
    s->unk_378 = 0;
    s->unk_37C = 0;
    s->counter = 0;
    s->unk_3E8 = 0;
    for (i = 0; i < 2; i++) {
        struct HoverVehicleInitRecord *e = (u8 *)s + i * 0x40;
        if (e->unk_91 == 0) {
            joint_layer_hook(a0, i + 4, (u8 *)&s->unk_70[32] + i * 0x40);
        }
        if (e->unk_111 == 0) {
            joint_layer_hook(a0, i + 2, (u8 *)&s->unk_70[160] + i * 0x40);
        }
        if (e->unk_191 == 0) {
            joint_layer_hook(a0, i + 9, (u8 *)&s->unk_70[288] + i * 0x40);
        }
    }
    mat3_identity_us(&s->unk_2D0);
    *(vu0_q *)&s->radial = *(vu0_q *)world_up_mp_us;
    s->unk_3BC = 1;
    moby_set_state(a0, 0, 2);
    s->start_position = a0->position;
    s->unk_2D0 = a0->matrix[0];
    s->unk_2E0 = a0->matrix[1];
    s->unk_2F0 = a0->matrix[2];
}
/* localdecomp:end func_L39_00542F90 */
