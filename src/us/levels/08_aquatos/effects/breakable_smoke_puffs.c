#include "common.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L08_003BDE60 (src/levels/08_aquatos/L08_003BDE60.c) */
/* localdecomp:start func_L08_003BBD58 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003BDE60;
extern void func_00388830(V4_003BDE60 *out, void *v, f32 r);
extern s32 func_0037E1D8(s32);
extern void func_003BF6A8(f32 *v, f32 r);
extern f32 func_0037E250(f32, f32);
extern u8 *particle_spawn_smoke_puff(void *, void *, u32, s32, s32, s32, s32, s32);

/* the same shape as func_L23_003BF290 (L23_003BF0C0.c) */
void breakable_smoke_puffs_aquatos_us(void *self, f32 spread, f32 height) {
    V4_003BDE60 pos;
    V4_003BDE60 vel;
    V4_003BDE60 center;
    f32 scale;
    s32 i;
    s32 r;
    s32 n;

    scale = *(f32 *)((u8 *)self + 0x2C) / *(f32 *)(*(u8 **)((u8 *)self + 0x24) + 0x24);
    func_00388830(&center, (u8 *)self + 0xD0, scale * height);
    vec_add_ab(&center, (u8 *)self + 0x10, &center);
    for (i = 0; i < 30; i++) {
        r = func_0037E1D8(50);
        qzero(&pos);
        func_003BF6A8(&pos.x, spread);
        vec_add_ab(&pos, &center, &pos);
        qzero(&vel);
        func_003BF6A8(&vel.x, 0.0050000004f);
        vel.z += func_0037E250(0.0f, 0.008333334f);
        n = func_0037E1D8(90);
        particle_spawn_smoke_puff(&pos, &vel, 0x70507080, 0, n + 0x5A, scale * (f32)(r + 0x82), scale * (f32)(r + 0xFA), i < 26);
    }
}
/* localdecomp:end func_L08_003BBD58 */
