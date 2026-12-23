#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad0;
    u8 b1;
    u8 b2;
    u8 b3;
    s32 w4;
    u8 b8;
    u8 b9;
    u8 padA[2];
    float fC;
    u128_t v10;
    u128_t v20;
    s32 w30;
    s32 w34;
    s32 w38;
} SparkParticleMp;

/* localdecomp:start func_L39_005C9A00 */
extern u8 *particle_spark_textures[];
extern void *part_alloc(s32);
extern s32 mp_rand(void);
/* Spawns a type 27 particle with a position, velocity, color and size; `val` is stored twice in
   its data. Returns the particle, or 0 if none is free. */
SparkParticleMp *particle_spawn_spark_mp(u128_t *position, u128_t *velocity, s32 color, s32 val, float size) {
    SparkParticleMp *particle = part_alloc(0x1B);
    s32 *data;
    if (particle != 0) {
        particle->v10 = *position;
        data = (s32 *)&particle->v20;
        particle->b8 = mp_rand();
        particle->b9 = 0x74;
        particle->b3 = 0x48;
        particle->fC = size;
        particle->w4 = color;
        particle->b1 = 0;
        particle->b2 = *particle_spark_textures[0];
        data[6] = color >> 24;
        particle->v20 = *velocity;
        data[4] = val;
        data[5] = val;
    }
    return particle;
}
/* localdecomp:end func_L39_005C9A00 */
