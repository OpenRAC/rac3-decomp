#include "common.h"

/* localdecomp:start func_L39_005D5558 */
/* from the NTSC-U draft of func_L39_005D2FE8 (nonmatching/levels/func_L39_005D5558.c) */
#include "vu0.h"

typedef struct S_005D5558_Q {
    u8 pad0[0x8];
    f32 vz;
    f32 gravity;
    f32 fade_rate;
    f32 floor_z;
    u8 pad18[0x1C - 0x18];
    u8 state;
} S_005D5558_Q;

typedef struct S_005D5558 {
    u8 pad0[0x4];
    s32 color;
    u8 pad8[0xA - 0x8];
    s16 timer;
    u8 padC[0x10 - 0xC];
    vu0_v4 pos;
    S_005D5558_Q vel;
} S_005D5558;

extern void func_L39_005FFB48(void *, void *);
extern s32 func_0038DBD8(f32, s32, s32);
extern int func_0038CB00(void *);
extern void func_003CD250(void *);

/* Updates a type 126 particle in three stages: it shifts between two grays, then falls until it
   reaches its floor height, then fades out and is freed. */
void func_L39_005D5558(S_005D5558 *particle)
{
    S_005D5558_Q *data = &particle->vel;

    func_L39_005FFB48(&particle->pos, &particle->pos);
    if (data->state == 0) {
        particle->color = func_0038DBD8(particle->timer * data->fade_rate, 0x7F232323, 0x7F373737);
    } else if (data->state == 1) {
        if (particle->pos.z > data->floor_z) {
            vec_add_ab(&particle->pos, &particle->pos, data);
            data->vz -= data->gravity;
        }
    } else if (data->state == 2) {
        particle->color = func_0038DBD8(particle->timer * data->fade_rate, 0x232323, 0x7F232323);
    }
    if (func_0038CB00(&particle->timer) && data->state == 0) {
        data->state = 1;
        particle->timer = 0xFA;
    } else if (func_0038CB00(&particle->timer) && data->state == 1) {
        data->state = 2;
        particle->timer = 0x7D;
        data->fade_rate = 0.008f;
    } else if (func_0038CB00(&particle->timer) && data->state == 2) {
        func_003CD250(particle);
    }
}
/* localdecomp:end func_L39_005D5558 */
