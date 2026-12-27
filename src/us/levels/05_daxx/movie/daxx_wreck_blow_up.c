#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/movie_types.h"

/*
 * NTSC-U version of `daxx_wreck_smoke_burst`. Constants changed from PAL to NTSC-U: 0.02 ->
 * 0.0166667; 133 -> 160; 83 -> 100.
 */
/* localdecomp:start func_L05_003DA340 */
#include "vu0.h"

extern s32 func_00382468(s32);
extern void rand_direction_us(void *, f32, f32);
extern void particle_spawn_smoke_puff(void *, void *, s32, s32, s32, s32, s32, s32);

/* Spawns a burst of grey smoke puffs above a moby's position, with the count and spread scaled by
 * its size relative to its class and random lifetimes. */
void daxx_wreck_smoke_cloud_spawn(struct Moby *p, f32 c) {
    f32 t = p->scale / ((DaxxWreckMobyClass *)p->pclass)->unk_24;
    s32 r = func_00382468(100);
    s32 i;
    vu0_v4 out;
    vu0_v4 pos = p->position;
    vu0_v4 vel;
    vu0_v4 tmp;
    qzero(&vel);
    pos.z += t * 7.5f;
    for (i = 0; i < t * 100.0f; i++) {
        vel.z = 0.0166666675f;
        rand_direction_us(&tmp, t * 4.5f, t * 5.5f);
        vec_add_ab(&out, &pos, &tmp);
        particle_spawn_smoke_puff(&out, &vel, 0x80B0B0B0, 0x606060, func_00382468(0xA0) + 0x64, r + 0x12C, r + 0x190, 0);
    }
}
/* localdecomp:end func_L05_003DA340 */
