#include "common.h"

/* localdecomp:start func_L39_005CDE78 */
#include "vu0.h"
/* from func_L39_005C7F38 (same record) */
typedef int s128_005CDE78 __attribute__((mode(TI)));

typedef struct Src_005CDE78 {
    char pad0[0x10];
    s128_005CDE78 v10;
} Src_005CDE78;

typedef struct Rec_005CDE78 {
    f32 f0;
    f32 f4;
    f32 f8;
    Src_005CDE78 *pC;
    f32 f10;
    f32 f14;
    f32 f18;
    s32 w1C;
} Rec_005CDE78;

extern u8 *D_L39_002968EC[];
extern u8 *func_L39_005C4390(s32);

/* Spawns a type 60 particle with a position, velocity, color, lifetime, roll and size. In follow
   mode 1 it also stores its offset from the target moby. Returns the particle, or 0 if none is
   free. */
u8 *func_L39_005CDE78(s128_005CDE78 *position, f32 *velocity, s32 color, s32 life, u8 roll, s32 follow_mode, s32 t2, s32 target, f32 size) {
    u8 *particle;
    Rec_005CDE78 *data;
    s128_005CDE78 target_pos;

    particle = func_L39_005C4390(0x3C);
    if (particle != 0) {
        *(s128_005CDE78 *)(particle + 16) = *position;
        data = (Rec_005CDE78 *)(particle + 32);
        data->f0 = velocity[0];
        data->f4 = velocity[1];
        data->f8 = velocity[2];
        data->pC = (Src_005CDE78 *)target;
        data->w1C = follow_mode;
        if (follow_mode == 1) {
            qzero(&target_pos);
            if (data->pC != 0) {
                target_pos = data->pC->v10;
            }
            data->f10 = ((f32 *)(particle + 16))[0] - ((f32 *)&target_pos)[0];
            data->f14 = ((f32 *)(particle + 16))[1] - ((f32 *)&target_pos)[1];
            data->f18 = ((f32 *)(particle + 16))[2] - ((f32 *)&target_pos)[2];
        }
        *(s32 *)(particle + 4) = color;
        particle[9] = ((t2 >> 5) << 4) + 1;
        particle[3] = 0x48;
        *(f32 *)(particle + 12) = size * 210000.0f;
        particle[8] = roll;
        particle[1] = 0;
        particle[2] = **D_L39_002968EC;
        *(s16 *)(particle + 10) = life;
    }
    return particle;
}
/* localdecomp:end func_L39_005CDE78 */
