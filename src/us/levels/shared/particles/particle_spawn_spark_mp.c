#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005C9A00 (src/levels/shared/L39_005C9A00.c) */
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

/* localdecomp:start func_L39_005C7680 */
extern u8 *particle_spark_textures_mp_us[];
extern void *func_003CD108_005C7680(s32);
extern s32 func_0019D650(void);

/* Allocates an effect record of type 0x1B and fills it with the given position, vector, colour,
 * value and float. Returns the record, or 0 when none is free. */
SparkParticleMp *particle_spawn_spark_mp_us(u128_t *pos, u128_t *vec, s32 color, s32 val, float f) {
    SparkParticleMp *e = func_003CD108_005C7680(0x1B);
    s32 *t;
    if (e != 0) {
        e->v10 = *pos;
        t = (s32 *)&e->v20;
        e->b8 = func_0019D650();
        e->b9 = 0x74;
        e->b3 = 0x48;
        e->fC = f;
        e->w4 = color;
        e->b1 = 0;
        e->b2 = *particle_spark_textures_mp_us[0];
        t[6] = color >> 24;
        e->v20 = *vec;
        t[4] = val;
        t[5] = val;
    }
    return e;
}
/* localdecomp:end func_L39_005C7680 */
