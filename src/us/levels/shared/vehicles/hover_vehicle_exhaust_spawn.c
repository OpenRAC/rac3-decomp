#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/moby.h"

#include "vu0.h"
#include "structs/shared_vehicles_records.h"
#include "structs/vehicles_types.h"

/* localdecomp:start func_L39_00544568 */

extern f32 angle_sub_us(f32, f32);
extern void moby_point_position_us(void *, s32, void *);
extern void vec_jitter_us(void *, f32);
extern f32 rand_range_mp_us(f32, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern s32 particle_spawn_jet_mp_us(void *, void *, void *, void *, s32);
extern void vec_scale_us(void *, void *, f32);
__asm__(".extern D_L39_0024AFF0_00544568, 8");
extern HoverVehicleExhaustSpawnView D_L39_0024AFF0_00544568[][3] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B020_00544568, 4");
extern f32 D_L39_0024B020_00544568;
__asm__(".extern D_L39_0024B024, 4");
extern f32 hover_vehicle_exhaust_speed_min_us;
__asm__(".extern D_L39_0024B028, 4");
extern f32 hover_vehicle_exhaust_speed_max_us;
__asm__(".extern D_L39_0024B02C, 4");
extern f32 hover_vehicle_exhaust_speed_scale_min_us;
__asm__(".extern D_L39_0024B030, 4");
extern f32 hover_vehicle_exhaust_speed_scale_max_us;

/* Spawns the exhaust particles of a vehicle: three streams from each of its two nozzle points (6
   and 7), thrown faster the faster it moves. */
void hover_vehicle_exhaust_spawn_us(struct Moby *a0) {
    struct HoverVehicle3Vars *st = a0->pvar;
    f32 a;
    f32 b;
    f32 s;
    s32 i;
    s32 k;
    HoverVehicleExhaustSpawnView vec;
    HoverVehicleExhaustSpawnView v1;
    HoverVehicleExhaustSpawnView v2;
    HoverVehicleExhaustSpawnView v3;
    HoverVehicleExhaustSpawnView v4;

    a = angle_sub_us(a0->rotation.y, st->unk_2C4);
    b = st->pitch;
    *(vu0_q *)&vec = 0;
    s = ((struct HoverVehicleBobVehicle *)st->vehicle)->unk_310 / 0.40000003576278687f;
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
        vec_jitter_us(&v2, D_L39_0024B020_00544568);
        vec_jitter_us(&v3, D_L39_0024B020_00544568);
        vec_jitter_us(&v4, D_L39_0024B020_00544568);
        dir_from_angles_us(&vec, -(rand_range_mp_us(hover_vehicle_exhaust_speed_min_us, hover_vehicle_exhaust_speed_max_us) * 0.0166666675f) * s, b, a);
        particle_spawn_jet_mp_us(a0, &v2, &vec, &D_L39_0024AFF0_00544568[k][0], 1);
        vec_scale_us(&vec, &vec, rand_range_mp_us(hover_vehicle_exhaust_speed_scale_min_us, hover_vehicle_exhaust_speed_scale_max_us));
        particle_spawn_jet_mp_us(a0, &v3, &vec, &D_L39_0024AFF0_00544568[k][1], 1);
        vec_scale_us(&vec, &vec, rand_range_mp_us(hover_vehicle_exhaust_speed_scale_min_us, hover_vehicle_exhaust_speed_scale_max_us));
        particle_spawn_jet_mp_us(a0, &v4, &vec, &D_L39_0024AFF0_00544568[k][2], 1);
    }
}
/* localdecomp:end func_L39_00544568 */
