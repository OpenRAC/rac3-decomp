#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_18.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/vehicles_types.h"

/* NTSC-U version of `vehicle_hero_dismount`: f108 = 1/6 (PAL 0.2f = 1/6 * 1.2). */
/* localdecomp:start func_L18_00350468 */

extern struct Hero hero_us;
extern vu0_q vehicle_dismount_direction_us;
extern vu0_q collision_hit_point_l18_us;
extern s32 level_current_us;
extern void hero_change_state_us(s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern DismountClassHooks *class_vtable_get(s32, s32, s32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void camera_reset_follow(s32, s32);


/* Takes the hero off the vehicle: finds a spot beside it, pushes it out of any collision, moves
   the hero there and turns the vehicle's collision back on. Two levels use fixed positions
   instead. */
void vehicle_hero_dismount_us(DismountVehicleMoby *self) {
    struct VehicleVars *vars = self->vars;
    DismountClassHooks *h;
    DismountQuadFloat v;
    DismountQuadFloat *q;

    vars->unk_382 = 1;
    hero_us.look_cam_ready = 0;
    if (hero_us.state == 0x31) {
        hero_change_state_us(0, 1);
    }
    hero_us.unk_19E4 = -1;
    v.q = vehicle_dismount_direction_us;
    hero_us.carry_accum.z = 0.16666667f;
    v.f[2] = 0.0f;
    hero_us.vehicle_moby = 0;
    vec_set_length_us(&v, &v, 2.5f);
    v.f[2] = 0.7f;
    vec_add_ab(&v, &self->pos, &v);
    self->collision = 0;
    h = class_vtable_get(0x1E6F, 0, 0xC);
    if (h != 0) {
        h->unk_04();
    }
    if (coll_line_us(&hero_us.pos, &v, 2, hero_us.body_moby, 0) != 0) {
        v.q = collision_hit_point_l18_us;
        if (coll_sphere_push(&v, 2, hero_us.body_moby, 0.4f) != 0) {
            v.q = collision_hit_point_l18_us;
        }
    }
    q = &hero_us.pos;
    q->q = v.q;
    if (level_current_us == 0xB || level_current_us == 0x44C) {
        hero_us.pos.x = 524.33f;
        hero_us.pos.y = 151.41f;
        hero_us.pos.z = 825.34f;
        self->pos.f[0] = 522.42f;
        self->pos.f[1] = 151.61f;
        self->pos.f[2] = 828.06f;
        *(vu0_q *)&vars->start_position = self->pos.q;
        camera_reset_follow(0, 1);
    }
    self->collision = ((DismountVehicleMobyDef *)self->def)->collision;
    ((DismountVehicleMoby *)hero_us.body_moby)->ray_coll = 0;
    if (h != 0) {
        h->unk_08();
    }
}
/* localdecomp:end func_L18_00350468 */
