#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_18.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `vehicle_exhaust_update`. Constants changed from PAL to NTSC-U: 0.48 -> 0.4;
 * 0.02 -> 0.0166667.
 */
#include "vu0.h"
#include "structs/vehicles_types.h"

/* localdecomp:start func_L18_00351EF0 */

extern f32 angle_sub_us(f32, f32);
extern void moby_point_position_us(void *, s32, void *);
extern void vec_jitter_us(void *, f32);
extern f32 rand_range_us(f32, f32);
extern f32 vec_length_us(void *);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern s32 particle_spawn_jet(void *, void *, void *, void *, s32);
extern void vec_scale_us(void *, void *, f32);
__asm__(".extern D_L18_001DD398_00351EF0, 8");
extern VehicleExhaustUpdateView D_L18_001DD398_00351EF0[][3] __attribute__((section(".sdata")));
__asm__(".extern D_L18_001DD3C8, 4");
extern f32 vehicle_exhaust_jitter_us;
__asm__(".extern D_L18_001DD3CC, 4");
extern f32 vehicle_exhaust_speed_min_us;
__asm__(".extern D_L18_001DD3D0, 4");
extern f32 vehicle_exhaust_speed_max_us;
__asm__(".extern D_L18_001DD3D4, 4");
extern f32 vehicle_exhaust_speed_scale_min_us;
__asm__(".extern D_L18_001DD3D8, 4");
extern f32 vehicle_exhaust_speed_scale_max_us;

/* Spawns the exhaust jets from the vehicle's two engine joints (6 and 7), longer the faster it
   goes. */
void vehicle_exhaust_update_us(struct Moby *a0) {
    struct VehicleVars *st = a0->pvar;
    f32 a;
    f32 b;
    f32 s;
    s32 i;
    s32 k;
    VehicleExhaustUpdateView vec;
    VehicleExhaustUpdateView v1;
    VehicleExhaustUpdateView v2;
    VehicleExhaustUpdateView v3;
    VehicleExhaustUpdateView v4;

    a = angle_sub_us(a0->rotation.y, st->angles.y);
    b = st->angles.z;
    *(vu0_q *)&vec = 0;
    s = vec_length_us(&st->drift_offset) / 0.400000036f;
    if (s > 1.0f) {
        s = 1.0f;
    } else if (s < 0.5f) {
        s = 0.5f;
    }
    k = 0;
    for (i = 0; i < 2; i++) {
        moby_point_position_us(a0, i == 0 ? 6 : 7, &v1);
        v1.v[3] = 0.0f;
        v2 = v1;
        v3 = v1;
        v4 = v1;
        vec_jitter_us(&v2, vehicle_exhaust_jitter_us);
        vec_jitter_us(&v3, vehicle_exhaust_jitter_us);
        vec_jitter_us(&v4, vehicle_exhaust_jitter_us);
        dir_from_angles_us(&vec, -(rand_range_us(vehicle_exhaust_speed_min_us, vehicle_exhaust_speed_max_us) * 0.0166666675f) * s, b, a);
        particle_spawn_jet(a0, &v2, &vec, &D_L18_001DD398_00351EF0[k][0], 1);
        vec_scale_us(&vec, &vec, rand_range_us(vehicle_exhaust_speed_scale_min_us, vehicle_exhaust_speed_scale_max_us));
        particle_spawn_jet(a0, &v3, &vec, &D_L18_001DD398_00351EF0[k][1], 1);
        vec_scale_us(&vec, &vec, rand_range_us(vehicle_exhaust_speed_scale_min_us, vehicle_exhaust_speed_scale_max_us));
        particle_spawn_jet(a0, &v4, &vec, &D_L18_001DD398_00351EF0[k][2], 1);
    }
}
/* localdecomp:end func_L18_00351EF0 */
