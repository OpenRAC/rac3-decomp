#include "common.h"

/* localdecomp:start func_L30_00442950 */
typedef struct {
    s32 context;                   /* 0x00 */
    s32 handler;                   /* 0x04 */
    u8 n;                          /* 0x08 */
    u8 state;                      /* 0x09 */
    s16 seed;                      /* 0x0A */
    s32 xC;                        /* 0x0C */
} Sub_00442950;

typedef struct {
    u8 type;                       /* 0x00 */
    s8 flags;                      /* 0x01 */
    u8 texture;                    /* 0x02 */
    u8 render;                     /* 0x03 */
    u32 rgba;                      /* 0x04 */
    u8 spin;                       /* 0x08 */
    u8 render2;                    /* 0x09 */
    s16 life;                      /* 0x0A */
    u32 end_rgba;                  /* 0x0C */
    u8 pad_10[0x20];
    Sub_00442950 sub;              /* 0x30 */
} P_00442950;

extern u8 *D_L30_0021F278[];
extern P_00442950 *func_L01_004618E0(s32 type);
extern s32 func_00382498(s32, s32);
extern void func_L01_00474968(u8 *a0);

/* Spawns a type 0x78 particle, which runs its own routine each frame (the function at
   handler+0x14), with a life rounded to a multiple of 4 frames and a random seed; runs the
   routine once at once with bit 0 of the state byte set. Returns it, or 0. */
P_00442950 *func_L30_00442950(s32 context, s32 handler, s32 life, s32 texture_index) {
    P_00442950 *particle = func_L01_004618E0(0x78);
    Sub_00442950 *data;
    s32 seed_high;
    s32 seed_low;

    if (particle == 0) {
        return 0;
    }
    data = &particle->sub;
    particle->rgba = 0x80808080;
    particle->render2 = 0x22;
    particle->end_rgba = 0x80808080;
    particle->flags = 3;
    particle->texture = D_L30_0021F278[0][texture_index];
    data->context = context;
    data->handler = handler;
    particle->render = 0x48;
    data->n = life / 4;
    if (data->n == 0) {
        data->n = life / 4 + 1;
    }
    particle->life = data->n << 2;
    data->xC = 0;
    seed_high = func_00382498(0, 0x100);
    seed_low = func_00382498(0, 0x100);
    data->state = 1;
    data->seed = (seed_high << 8) + seed_low;
    func_L01_00474968((u8 *)particle);
    data->state &= 0xFE;
    return particle;
}
/* localdecomp:end func_L30_00442950 */
