#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_18.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_18.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/vehicle_hero_dismount.h"
#include "pvars/shared_vehicles.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/vehicles_types.h"
#include "structs/moby.h"


/* declared by functions of L18_00350FB0.c, which this file was cut from */
extern s32 level_current;

/* localdecomp:start func_L18_00351068 */

extern struct Hero hero_00351068;
extern vu0_q vehicle_dismount_direction;
extern vu0_q collision_hit_point;
extern void hero_change_state(s32, s32);
extern void vec_set_length(void *, void *, f32);
extern DismountClassHooks *class_vtable_get(s32, s32, s32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void camera_reset_follow(s32, s32);


/* Takes the hero off the vehicle: finds a spot beside it, pushes it out of any collision, moves
   the hero there and turns the vehicle's collision back on. Two levels use fixed positions
   instead. */
void vehicle_hero_dismount(DismountVehicleMoby *vehicle) {
    struct VehicleVars *pvars = vehicle->vars;
    DismountClassHooks *hooks;
    DismountQuadFloat exit_pos;
    DismountQuadFloat *hero_pos;

    pvars->unk_382 = 1;
    hero_00351068.look_cam_ready = 0;
    if (hero_00351068.state == 0x31) {
        hero_change_state(0, 1);
    }
    hero_00351068.unk_19E4 = -1;
    exit_pos.q = vehicle_dismount_direction;
    hero_00351068.carry_accum.z = 0.20000002f;
    exit_pos.f[2] = 0.0f;
    hero_00351068.vehicle_moby = 0;
    vec_set_length(&exit_pos, &exit_pos, 2.5f);
    exit_pos.f[2] = 0.7f;
    vec_add_ab(&exit_pos, &vehicle->pos, &exit_pos);
    vehicle->collision = 0;
    hooks = class_vtable_get(0x1E6F, 0, 0xC);
    if (hooks != 0) {
        hooks->unk_04();
    }
    if (coll_line(&hero_00351068.pos, &exit_pos, 2, hero_00351068.body_moby, 0) != 0) {
        exit_pos.q = collision_hit_point;
        if (coll_sphere_push(&exit_pos, 2, hero_00351068.body_moby, 0.4f) != 0) {
            exit_pos.q = collision_hit_point;
        }
    }
    hero_pos = &hero_00351068.pos;
    hero_pos->q = exit_pos.q;
    if (level_current == 0xB || level_current == 0x44C) {
        hero_00351068.pos.x = 524.33f;
        hero_00351068.pos.y = 151.41f;
        hero_00351068.pos.z = 825.34f;
        vehicle->pos.f[0] = 522.42f;
        vehicle->pos.f[1] = 151.61f;
        vehicle->pos.f[2] = 828.06f;
        *(vu0_q *)&pvars->start_position = vehicle->pos.q;
        camera_reset_follow(0, 1);
    }
    vehicle->collision = ((DismountVehicleMobyDef *)vehicle->def)->collision;
    ((DismountVehicleMoby *)hero_00351068.body_moby)->ray_coll = 0;
    if (hooks != 0) {
        hooks->unk_08();
    }
}
/* localdecomp:end func_L18_00351068 */

/* localdecomp:start func_L18_00351298 */
extern struct Hero hero_00351298;


/* Takes the hero off the vehicle, like the function above but with other fixed positions for the
   special levels. */
void vehicle_hero_dismount_second(struct Moby *vehicle) {
    struct VehicleVars *pvars;
    vu0_v4 exit_pos;
    void (**hooks)(void);

    pvars = *(u8 **)&vehicle->pvar;
    pvars->unk_382 = 1;
    hero_00351298.look_cam_ready = 0;
    ((s32 (*)(s32, s32))hero_change_state)(0, 1);
    exit_pos = *(vu0_v4 *)&vehicle_dismount_direction;
    hero_00351298.unk_19E4 = -1;
    hero_00351298.carry_accum.z = 0.20000002f;
    exit_pos.z = 0.0f;
    hero_00351298.vehicle_moby = 0;
    vec_set_length(&exit_pos, &exit_pos, 2.5f);
    exit_pos.z = 0.7f;
    vec_add_ab(&exit_pos, &vehicle->position, &exit_pos);
    vehicle->collision = 0;
    hooks = (void (**)(void))class_vtable_get(0x1E6F, 0, 0xC);
    if (hooks != 0) {
        hooks[1]();
    }
    if (coll_line(&hero_00351298.pos, &exit_pos, 2, hero_00351298.body_moby, 0) != 0) {
        exit_pos = *(vu0_v4 *)&collision_hit_point;
        if (coll_sphere_push(&exit_pos, 2, hero_00351298.body_moby, 0.4f) != 0) {
            exit_pos = *(vu0_v4 *)&collision_hit_point;
        }
    }
    { vu0_v4 *q = &hero_00351298.pos; *q = exit_pos; }
    if (level_current == 0xB || level_current == 0x44C) {
        hero_00351298.pos.x = 152.18f;
        hero_00351298.pos.y = 395.98f;
        hero_00351298.pos.z = 227.5f;
        vehicle->position.x = 149.16f;
        vehicle->position.y = 394.52f;
        vehicle->position.z = 220.35f;
        *(vu0_v4 *)&pvars->start_position = vehicle->position;
        camera_reset_follow(0, 1);
    }
    vehicle->collision = ((DismountSecondVehicleMobyDef *)*(u8 **)&vehicle->pclass)->collision;
    ((struct Moby *)hero_00351298.body_moby)->ray_coll = 0;
    if (hooks != 0) {
        hooks[2]();
    }
}
/* localdecomp:end func_L18_00351298 */
