#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_18.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/hero.h"
#include "structs/vehicles_types.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `vehicle_hero_dismount_second` in
 * src/levels/shared/vehicles/vehicle_hero_dismount.c: 60 Hz value (1/6 against 0.2f at +0x108).
 */
/* localdecomp:start func_L18_00350698 */
#include "vu0.h"

typedef struct H_00350698 {
    s32 unk_00;
    void (*unk_04)(void);
    void (*unk_08)(void);
} H_00350698;
extern s32 level_current_us;
extern struct Hero D_001A4BE0_00350698;
extern vu0_q vehicle_dismount_direction_us;
extern vu0_q collision_hit_point_l18_us;
extern void hero_change_state_us(s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern H_00350698 *class_vtable_get(s32, s32, s32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void camera_reset_follow(s32, s32);


/* Takes the hero off the vehicle, like the function above but with other fixed positions for the
   special levels. */
void vehicle_hero_dismount_second_us(struct Moby *self) {
    struct VehicleVars *vars;
    vu0_v4 t;
    void (**prof)(void);

    vars = *(u8 **)&self->pvar;
    vars->unk_382 = 1;
    D_001A4BE0_00350698.look_cam_ready = 0;
    ((s32 (*)(s32, s32))hero_change_state_us)(0, 1);
    t = *(vu0_v4 *)&vehicle_dismount_direction_us;
    D_001A4BE0_00350698.unk_19E4 = -1;
    D_001A4BE0_00350698.carry_accum.z = 0.16666667f;
    t.z = 0.0f;
    D_001A4BE0_00350698.vehicle_moby = 0;
    vec_set_length_us(&t, &t, 2.5f);
    t.z = 0.7f;
    vec_add_ab(&t, &self->position, &t);
    self->collision = 0;
    prof = (void (**)(void))class_vtable_get(0x1E6F, 0, 0xC);
    if (prof != 0) {
        prof[1]();
    }
    if (coll_line_us(&D_001A4BE0_00350698.pos, &t, 2, D_001A4BE0_00350698.body_moby, 0) != 0) {
        t = *(vu0_v4 *)&collision_hit_point_l18_us;
        if (coll_sphere_push(&t, 2, D_001A4BE0_00350698.body_moby, 0.4f) != 0) {
            t = *(vu0_v4 *)&collision_hit_point_l18_us;
        }
    }
    { vu0_v4 *q = &D_001A4BE0_00350698.pos; *q = t; }
    if (level_current_us == 0xB || level_current_us == 0x44C) {
        D_001A4BE0_00350698.pos.x = 152.18f;
        D_001A4BE0_00350698.pos.y = 395.98f;
        D_001A4BE0_00350698.pos.z = 227.5f;
        self->position.x = 149.16f;
        self->position.y = 394.52f;
        self->position.z = 220.35f;
        *(vu0_v4 *)&vars->start_position = self->position;
        camera_reset_follow(0, 1);
    }
    self->collision = ((DismountSecondVehicleMobyDef *)*(u8 **)&self->pclass)->collision;
    ((struct Moby *)D_001A4BE0_00350698.body_moby)->ray_coll = 0;
    if (prof != 0) {
        prof[2]();
    }
}
/* localdecomp:end func_L18_00350698 */
