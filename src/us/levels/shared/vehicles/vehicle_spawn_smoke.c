#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/shared_vehicles_records.h"
#include "structs/moby.h"

/* localdecomp:start func_L39_00667FF0 */
#include "vu0.h"
typedef union {
    vu0_q q;
    f32 f[4];
} VehicleSmokeQword;
extern s32 net_time_us[];
extern f32 rand_range_mp_us(f32, f32);
extern s32 rand_int_mp_us(s32, s32);
extern struct VehicleSpawnSmokeParticle *particle_spawn_smoke_us(f32, f32, f32, f32, void *, s32, void *, u32, s32);

/* from the shape of `moby_point_dark_smoke` */
/* When a1's byte at 0xBC is 9 and a threshold on a0 is met, spawns one rising smoke particle with
 * particle_spawn_smoke at a1's position (raised 0.75), with random life, drift and size. */
void vehicle_spawn_smoke_us(struct VehicleRecord2 *a0, struct Moby *a1) {
    VehicleSmokeQword vel;
    VehicleSmokeQword pt;
    struct VehicleSpawnSmokeParticle *particle;
    struct VehicleSpawnSmokeRecord *data;
    s32 r;

    if (a1->class_byte == 9 && a0->unk_2E8 - 100 >= net_time_us[0]) {
        pt.q = *(vu0_q *)&a1->position;
        qzero(&vel);
        pt.f[2] += 0.75f;
        vel.f[2] += (rand_range_mp_us(0.0f, 1.25f) + 0.25f) * 0.0166666675f;
        particle = particle_spawn_smoke_us(0.0f, 1.0f, 1.01f, 210000.0f, &pt, 1, &vel, 0x101010, 0);
        if (particle != 0) {
            particle->unk_03 = 0x44;
            particle->unk_0A = rand_int_mp_us(0x3C, 0xA0);
            particle->unk_09 = 100;
            data = (u8 *)particle + 0x20;
            r = rand_int_mp_us(1, 10);
            data->unk_04 = 3;
            data->unk_0A = 0x7F;
            data->unk_1C = r;
            data->unk_0B = particle->unk_0A;
        }
    }
}
/* localdecomp:end func_L39_00667FF0 */
