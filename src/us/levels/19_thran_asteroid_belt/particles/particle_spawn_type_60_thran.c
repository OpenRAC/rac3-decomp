#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "structs/thran_asteroid_belt_records.h"
#include "vu0.h"

/* localdecomp:start func_L19_00461CC0 */
extern u8 *D_L19_0021F058_00461CC0[];
extern f32 D_L19_001D7EB8_00461CC0;
extern f32 D_L19_001D7EBC_00461CC0;
__asm__(".extern D_L19_001D7EBC_00461CC0, 4");
extern f32 D_L19_001D7EC0_00461CC0;
__asm__(".extern D_L19_001D7EC0_00461CC0, 4");
extern struct ParticleSpawnTypeRecord *particle_alloc(s32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);

/* Spawns a type 0x60 particle at a0 with the vector a1 and a life of a2, with a random size,
 * rotation and one of four variants, and returns it (0 when none is free). */
struct ParticleSpawnTypeRecord *particle_spawn_type_60_thran_us(void *a0, void *a1, s32 a2) {
    struct ParticleSpawnTypeRecord *p = particle_alloc(0x60);
    struct ParticleSpawnTypeRecord2 *q;
    f32 t;
    s32 v;
    if (p != 0) {
        p->unk_09 = 0x42;
        p->unk_03 = 0x44;
        p->unk_01 = 0;
        q = &p->unk_20;
        p->unk_02 = *D_L19_0021F058_00461CC0[0];
        p->unk_0C = rand_range_us(D_L19_001D7EB8_00461CC0, D_L19_001D7EBC_00461CC0) * 0.5f * 210000.0f;
        p->unk_08 = rand_below_us(0xFF);
        p->unk_04 = 0x40808080;
        p->unk_0A = a2;
        *(vu0_q *)&p->unk_10 = *(vu0_q *)a0;
        *(vu0_q *)&p->unk_20 = *(vu0_q *)a1;
        q->unk_0C = 0;
        q->unk_18 = p->unk_0C + p->unk_0C;
        v = rand_int_us(0, 3);
        t = D_L19_001D7EC0_00461CC0;
        q->unk_14 = v;
        q->unk_10 = a2 / 2;
        q->unk_1C = rand_range_us(t, t + 2.0f) * 0.00027777778f;
    }
    return p;
}
/* localdecomp:end func_L19_00461CC0 */
