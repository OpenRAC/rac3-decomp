#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L32_003B8498 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003B8498;

typedef struct {
    V4_003B8498 f0;
    char pad10[0x90];
    f32 fA0;
    f32 fA4;
    f32 fA8;
    s16 fAC;
    s16 fAE;
    char padB0[4];
    s32 fB4;
    f32 fB8;
    u8 fBC;
    u8 fBD;
    u8 fBE;
} MineBlastVars;

typedef struct {
    char pad0[0x10];
    V4_003B8498 f10;
    u8 f20;
    char pad21[0xF];
    u8 f30;
    char pad31;
    s16 f32;
    char pad34[0x34];
    MineBlastVars *f68;
} MineBlastMoby;

extern u8 *moby_spawn(s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void moby_set_state(void *, s32, s32);

/* Spawns a class 0x1C9E moby at pos and fills its pvars; returns it, or 0 if none is free. With
   a direction (a6) it flies that way for a fixed time; without one the two durations a4 and a5
   are converted from 60 to 50 frames per second. */
MineBlastMoby *mine_blast_spawn(V4_003B8498 *pos, s32 a1, u8 a2, u8 a3, s16 duration_a, s16 duration_b, void *dir,
                              f32 f0, f32 f1, f32 f2, f32 f3) {
    MineBlastMoby *moby;
    MineBlastVars *pvars;
    s32 life = 0x57; /* FRAMES(105) */

    moby = (MineBlastMoby *)moby_spawn(0x1C9E, 0xC0);
    if (moby == 0) {
        return 0;
    }
    moby->f30 = 0xFF;
    moby->f32 = 0xFF;
    moby->f20 = 0;
    pvars = moby->f68;
    moby->f10 = *pos;
    pvars->fA0 = f0;
    pvars->fA4 = f1;
    pvars->fB4 = a1;
    pvars->fB8 = f2;
    pvars->fBC = a2;
    pvars->fBD = a3;
    pvars->fA8 = f3;
    if (dir != 0) {
        vec_set_length(pvars, dir, 1.0f);
        pvars->fBE = 1;
        pvars->fAE = life;
        pvars->fAC = 0x53;
        pvars->fBD = 0;
    } else {
        pvars->fBE = 0;
        qzero(pvars);
        pvars->fAC = (duration_a * 5 + 2) / 6;
        pvars->fAE = (duration_b * 5 + 2) / 6;
    }
    moby_set_state(moby, 0, -1);
    return moby;
}
/* localdecomp:end func_L32_003B8498 */
