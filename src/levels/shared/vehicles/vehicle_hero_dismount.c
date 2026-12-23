#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_18.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_18.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/vehicles/vehicle_hero_dismount.h"
#include "vu0.h"

typedef int Quad_3543C8 __attribute__((mode(TI)));
typedef struct VehicleMoby {
    u8 pad0[0x10];
    Quad_3543C8 pos;
    u8 pad20[4];
    u8 *def;
    u8 pad28[0xC];
    u16 flags;
    u8 pad36[0x32];
    u8 *vars;
    u8 pad6C[0x2A];
    u16 timer;
    s32 w98;
    u8 pad9C[0xC];
    u8 alpha;
    u8 padA9[0x13];
    u8 state;
    u8 padBD[0x33];
    Quad_3543C8 pos2;
} VehicleMoby;
typedef struct VehiclePvars {
    u8 pad0[0x30];
    f32 hp;
    s16 maxhp;
    s16 hurt;
    u8 pad38[0x48];
    s32 w80;
    u8 pad84[0x2FE];
    u8 b382;
    u8 pad383[0x7D];
    Quad_3543C8 q400;
    Quad_3543C8 q410;
} VehiclePvars;

/* declared by functions of L18_00350FB0.c, which this file was cut from */
extern s32 level_current;

/* localdecomp:start func_L18_00351068 */
typedef int Quad_00351068 __attribute__((mode(TI)));
typedef union DismountQuadFloat {
    Quad_00351068 q;
    f32 f[4];
} DismountQuadFloat;
typedef struct DismountVehicleMoby {
    u8 pad00[0x10];
    DismountQuadFloat pos;
    u8 pad20[4];
    u8 *def;
    u8 pad28[0x68 - 0x28];
    u8 *vars;
    u8 pad6C[0x98 - 0x6C];
    s32 w98;
    s32 w9C;
} DismountVehicleMoby;
typedef struct DismountHeroView {
    u8 pad00[0x80];
    DismountQuadFloat q80;
    u8 pad90[0x108 - 0x90];
    f32 f108;
    u8 pad10C[0x19E0 - 0x10C];
    s32 w19E0;
    s16 h19E4;
    u8 pad19E6[0x25C0 - 0x19E6];
    DismountVehicleMoby *x25C0;
    s32 x25C4;
    u8 pad25C8[0x25E5 - 0x25C8];
    u8 b25E5;
} DismountHeroView;
typedef struct DismountClassHooks {
    s32 w0;
    void (*f4)(void);
    void (*f8)(void);
} DismountClassHooks;

extern DismountHeroView hero_00351068;
extern Quad_00351068 vehicle_dismount_direction;
extern Quad_00351068 collision_hit_point;
extern s32 level_current;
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
    u8 *pvars = vehicle->vars;
    DismountClassHooks *hooks;
    DismountQuadFloat exit_pos;
    DismountQuadFloat *hero_pos;

    pvars[0x382] = 1;
    hero_00351068.b25E5 = 0;
    if (hero_00351068.x25C4 == 0x31) {
        hero_change_state(0, 1);
    }
    hero_00351068.h19E4 = -1;
    exit_pos.q = vehicle_dismount_direction;
    hero_00351068.f108 = 0.20000002f;
    exit_pos.f[2] = 0.0f;
    hero_00351068.w19E0 = 0;
    vec_set_length(&exit_pos, &exit_pos, 2.5f);
    exit_pos.f[2] = 0.7f;
    vec_add_ab(&exit_pos, &vehicle->pos, &exit_pos);
    vehicle->w98 = 0;
    hooks = class_vtable_get(0x1E6F, 0, 0xC);
    if (hooks != 0) {
        hooks->f4();
    }
    if (coll_line(&hero_00351068.q80, &exit_pos, 2, hero_00351068.x25C0, 0) != 0) {
        exit_pos.q = collision_hit_point;
        if (coll_sphere_push(&exit_pos, 2, hero_00351068.x25C0, 0.4f) != 0) {
            exit_pos.q = collision_hit_point;
        }
    }
    hero_pos = &hero_00351068.q80;
    hero_pos->q = exit_pos.q;
    if (level_current == 0xB || level_current == 0x44C) {
        hero_00351068.q80.f[0] = 524.33f;
        hero_00351068.q80.f[1] = 151.41f;
        hero_00351068.q80.f[2] = 825.34f;
        vehicle->pos.f[0] = 522.42f;
        vehicle->pos.f[1] = 151.61f;
        vehicle->pos.f[2] = 828.06f;
        *(Quad_00351068 *)(pvars + 0x420) = vehicle->pos.q;
        camera_reset_follow(0, 1);
    }
    vehicle->w98 = *(s32 *)(vehicle->def + 0x10);
    hero_00351068.x25C0->w9C = 0;
    if (hooks != 0) {
        hooks->f8();
    }
}
/* localdecomp:end func_L18_00351068 */

/* localdecomp:start func_L18_00351298 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00351298;
typedef struct {
    u8 pad0[0x10];
    V4_00351298 pos;
    u8 pad20[4];
    u8 *def;
    u8 pad28[0x40];
    u8 *vars;
    u8 pad6C[0x2C];
    s32 w98;
    s32 w9C;
} DismountSecondVehicleMoby;
typedef struct {
    u8 pad0[0x80];
    V4_00351298 q80;
    u8 pad90[0x108 - 0x90];
    f32 f108;
    u8 pad10C[0x19E0 - 0x10C];
    s32 w19E0;
    s16 h19E4;
    u8 pad19E6[0x25C0 - 0x19E6];
    DismountSecondVehicleMoby *x25C0;
    u8 pad25C4[0x25E5 - 0x25C4];
    u8 b25E5;
} DismountSecondHeroView;
extern DismountSecondHeroView hero_00351298;
extern Quad_00351068 vehicle_dismount_direction;
extern Quad_00351068 collision_hit_point;
extern void hero_change_state(s32, s32);
extern void vec_set_length(void *, void *, f32);
extern DismountClassHooks *class_vtable_get(s32, s32, s32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void camera_reset_follow(s32, s32);

/* Takes the hero off the vehicle, like the function above but with other fixed positions for the
   special levels. */
void vehicle_hero_dismount_second(DismountSecondVehicleMoby *vehicle) {
    u8 *pvars;
    V4_00351298 exit_pos;
    void (**hooks)(void);

    pvars = vehicle->vars;
    pvars[0x382] = 1;
    hero_00351298.b25E5 = 0;
    ((s32 (*)(s32, s32))hero_change_state)(0, 1);
    exit_pos = *(V4_00351298 *)&vehicle_dismount_direction;
    hero_00351298.h19E4 = -1;
    hero_00351298.f108 = 0.20000002f;
    exit_pos.z = 0.0f;
    hero_00351298.w19E0 = 0;
    vec_set_length(&exit_pos, &exit_pos, 2.5f);
    exit_pos.z = 0.7f;
    vec_add_ab(&exit_pos, &vehicle->pos, &exit_pos);
    vehicle->w98 = 0;
    hooks = (void (**)(void))class_vtable_get(0x1E6F, 0, 0xC);
    if (hooks != 0) {
        hooks[1]();
    }
    if (coll_line(&hero_00351298.q80, &exit_pos, 2, hero_00351298.x25C0, 0) != 0) {
        exit_pos = *(V4_00351298 *)&collision_hit_point;
        if (coll_sphere_push(&exit_pos, 2, (u8 *)hero_00351298.x25C0, 0.4f) != 0) {
            exit_pos = *(V4_00351298 *)&collision_hit_point;
        }
    }
    { V4_00351298 *q = &hero_00351298.q80; *q = exit_pos; }
    if (level_current == 0xB || level_current == 0x44C) {
        hero_00351298.q80.x = 152.18f;
        hero_00351298.q80.y = 395.98f;
        hero_00351298.q80.z = 227.5f;
        vehicle->pos.x = 149.16f;
        vehicle->pos.y = 394.52f;
        vehicle->pos.z = 220.35f;
        *(V4_00351298 *)(pvars + 0x420) = vehicle->pos;
        camera_reset_follow(0, 1);
    }
    vehicle->w98 = *(s32 *)(vehicle->def + 0x10);
    hero_00351298.x25C0->w9C = 0;
    if (hooks != 0) {
        hooks[2]();
    }
}
/* localdecomp:end func_L18_00351298 */
