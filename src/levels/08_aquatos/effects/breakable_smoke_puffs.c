#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L08_003BDE60 */
#include "vu0.h"
extern void vec_set_length(vu0_v4 *out, void *v, f32 r);
extern s32 rand_below(s32);
extern void vec_jitter(f32 *v, f32 r);
extern f32 rand_range(f32, f32);
extern u8 *particle_spawn_smoke_puff(void *, void *, u32, s32, s32, s32, s32, s32);

/* the same shape as `breakable_smoke_puffs` (L23_003BF0C0.c) */
void breakable_smoke_puffs_aquatos(struct Moby *self, f32 spread, f32 height) {
    vu0_v4 pos;
    vu0_v4 vel;
    vu0_v4 center;
    f32 scale;
    s32 i;
    s32 r;
    s32 n;

    scale = self->scale / self->pclass->scale;
    vec_set_length(&center, &self->matrix[1], scale * height);
    vec_add_ab(&center, &self->position, &center);
    for (i = 0; i < 30; i++) {
        r = rand_below(50);
        qzero(&pos);
        vec_jitter(&pos.x, spread);
        vec_add_ab(&pos, &center, &pos);
        qzero(&vel);
        vec_jitter(&vel.x, 0.0060000005f);
        vel.z += rand_range(0.0f, 0.010000001f);
        n = rand_below(75);
        particle_spawn_smoke_puff(&pos, &vel, 0x70507080, 0, n + 0x4B, scale * (f32)(r + 0x82), scale * (f32)(r + 0xFA), i < 26);
    }
}
/* localdecomp:end func_L08_003BDE60 */
