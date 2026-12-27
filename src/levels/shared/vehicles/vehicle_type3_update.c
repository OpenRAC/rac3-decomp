#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"
#include "vu0.h"
#include "structs/guber.h"

/* localdecomp:start func_L39_00533250 */

typedef struct VehicleType3InitVars {
    u8 *unk_00;
    u8 pad4[0x2C];
    f32 unk_30;
    s16 unk_34;
    u8 pad36[8];
    u8 unk_3E;
    u8 pad3F;
    f32 unk_40;
    u8 pad44[0x160 - 0x44];
    u8 *vehicle;
    u8 pad164[8];
    s32 unk_16C;
} VehicleType3InitVars;

extern u8 net_is_host[];
extern f32 D_L39_0024AC88;
__asm__(".extern D_L39_0024AC88, 4");

extern void vehicle_type3_reset(void);
extern void vehicle_type3_draw_target(u8 *);
extern void vehicle_type3_drive(struct Moby *);
extern void vehicle_type3_aim_and_fire(struct Moby *);
extern void moby_remove(struct Moby *);
extern void autoaim_table_add(u32, s32);
extern f32 height_above_ground(u8 *, struct Moby *, u8 *);
extern s32 net_next_object_id(s32);
extern void vehicle_class_register(s32, s32, s32, s32, s32, s32, s32, s32);
extern struct VehicleRecord2 *vehicle_create(f32, s32, struct Moby *, u32, s32, s32);
extern void joint_layer_hook(struct Moby *, s32, u8 *);
extern void moby_set_state(struct Moby *, s32, s32);
extern s32 hero_local_index(void *);
extern f32 vec_move_towards(f32, u8 *, u8 *);
extern f32 angle_spring(u8 *, f32, u8 *, f32, f32, f32, s32);
extern void vehicle_spawn_smoke(struct VehicleRecord2 *, struct Moby *);
extern void draw_callback_add(void *, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ u8 *unk_14;
} VehicleType3UpdateDriver;


/* Update of a multiplayer vehicle (guber type 3). Sets it up, waits for a network object ID and
   a driver, then drives and aims it for a local driver or follows the network state for a remote
   one. */
void vehicle_type3_update(struct Moby *moby) {
    struct VehicleType3Vars *pvars = moby->pvar;
    struct VehicleRecord2 *vehicle = pvars->vehicle;
    VehicleType3InitVars *init_vars;
    VehicleType3UpdateDriver *driver;
    u32 object_id;
    s32 i;

    if (pvars->damage.unk_31[1] == 1) {
        moby_remove(moby);
        return;
    }
    switch (moby->state) {
    case 0:
        init_vars = moby->pvar;
        object_id = 0xFFFFFFFF;
        init_vars->unk_00 = (u8 *)&init_vars->unk_30;
        moby->mode_flags |= 0x5020;
        init_vars->unk_3E = 1;
        init_vars->unk_30 = 40.0f;
        init_vars->unk_34 = 40;
        init_vars->unk_40 = D_L39_0024AC88;
        moby->pclass->kind = 5;
        moby->pending_flags &= 0xE7;
        autoaim_table_add((u32)moby, -1);
        height_above_ground(&moby->position, moby, &moby->position);
        if (net_is_host[0] != 0) {
            object_id = net_next_object_id(3);
        }
        vehicle_class_register(3, (s32)vehicle_type3_reset, 0, 0, 0, 0, 0, 0);
        vehicle = vehicle_create(2.0f, 3, moby, object_id, 3000, 0);
        init_vars->vehicle = vehicle;
        moby->guber = vehicle;
        for (i = 0; i < 2; i++) {
            if (((u8 *)init_vars)[0x71 + i * 0x40] == 0) {
                joint_layer_hook(moby, i, (u8 *)init_vars + 0x70 + i * 0x40);
            }
        }
        moby_set_state(moby, 1, -1);
        if (init_vars->unk_16C == 0) {
            moby->class_byte = 8;
        }
        break;
    case 1:
        if (net_is_host[0] != 0) {
            if (vehicle->vehicle == 0xFFFFFFFF) {
                vehicle->vehicle = net_next_object_id(3);
            }
        }
        if (vehicle->vehicle != 0xFFFFFFFF) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
    case 5:
        if (moby->state == 2) {
            if (hero_local_index(vehicle->driver) >= 0) {
                moby_set_state(moby, 4, -1);
            } else {
                driver = vehicle->driver;
                if (driver != 0) {
                    vehicle->position2 = moby->position;
                    vehicle->rotation2 = moby->rotation;
                    (((struct GuberVtable *) driver->unk_14)->set_state)(driver, 0, 1, 0, 1);
                    moby_set_state(moby, 3, -1);
                }
            }
        }
        break;
    case 3:
        vec_move_towards(0.040000003f, &moby->position, &vehicle->target);
        angle_spring(&moby->rotation.z, vehicle->rate, vehicle->direction, 0.036000002f, 0.21600002f, 0.06283186f, 0);
        if (vehicle->driver == 0) {
            moby_set_state(moby, 2, -1);
        }
        vehicle->position2 = moby->position;
        vehicle->rotation2 = moby->rotation;
        break;
    case 4:
        if ((*(u8 **)&vehicle->direction[72])[0xBC] != 10) {
            if (vehicle->driver == 0) {
                moby_set_state(moby, 2, -1);
            } else {
                vehicle_type3_aim_and_fire(moby);
                vehicle_type3_drive(moby);
                vehicle->position = moby->position;
                vehicle->rotation = moby->rotation;
            }
        }
        break;
    case 6:
    case 7:
        break;
    }
    vehicle_spawn_smoke(vehicle, moby);
    draw_callback_add(vehicle_type3_draw_target, moby);
}
/* localdecomp:end func_L39_00533250 */
