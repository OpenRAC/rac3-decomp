#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L08_003BDE60 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003BDE60;
extern void vec_set_length(V4_003BDE60 *out, void *v, f32 r);
extern s32 rand_below(s32);
extern void vec_jitter(f32 *v, f32 r);
extern f32 rand_range(f32, f32);
extern u8 *particle_spawn_smoke_puff(void *, void *, u32, s32, s32, s32, s32, s32);

/* the same shape as `breakable_smoke_puffs` (L23_003BF0C0.c) */
void breakable_smoke_puffs_aquatos(void *self, f32 spread, f32 height) {
    V4_003BDE60 pos;
    V4_003BDE60 vel;
    V4_003BDE60 center;
    f32 scale;
    s32 i;
    s32 r;
    s32 n;

    scale = *(f32 *)((u8 *)self + 0x2C) / *(f32 *)(*(u8 **)((u8 *)self + 0x24) + 0x24);
    vec_set_length(&center, (u8 *)self + 0xD0, scale * height);
    vec_add_ab(&center, (u8 *)self + 0x10, &center);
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
