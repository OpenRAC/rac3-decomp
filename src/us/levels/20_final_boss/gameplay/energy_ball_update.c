#include "common.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L20_003F9568 (src/levels/20_final_boss/L20_003F9568.c) */
/* localdecomp:start func_L20_003F7350 */
#include "vu0.h"
extern u8 D_L20_001E2E80_003F7350[];
extern u8 D_L20_001E9BE0_003F7350[];
extern u8 D_L20_001D66B0_003F7350;
extern u8 D_L20_00220258_003F7350[];
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern void moby_set_state(void *, s32, s32);
extern void func_0037E2F0(void *, f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 func_0037E250(f32, f32);
extern s32 func_0037E1D8(s32);
extern u8 *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern u8 *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void shockwave_ring_spawn_us(void *, void *, void *);
extern void func_003BD360(void *);
extern void moby_sounds_stop(u8 *, s32);

void energy_ball_update_us(u8 *self) {
    vu0_v4 pos;
    vu0_v4 vel;
    vu0_v4 v3;
    u8 *d;
    u8 *e;
    u8 *q;
    s32 n;
    s32 i;
    f32 sc;
    u8 *p;

    d = *(u8 **)(self + 0x68);
    *(s32 *)(self + 0x98) = 0;
    *(s16 *)(self + 0x34) = (*(u16 *)(self + 0x34) | 0x41) & 0xEFFF;
    moby_sounds_stop(self, 1);
    *(s16 *)(self + 0x96) += 1;
    switch (*(u8 *)(self + 0x20)) {
    case 0:
        pos = *(vu0_v4 *)(self + 0x10);
        vec_add_ab(self + 0x10, self + 0x10, d + 0x10);
        *(f32 *)(d + 0x18) -= *(f32 *)(d + 4);
        if (func_003CE740(&pos, self + 0x10, 2, *(void **)(self + 0xB8), 0) != 0) {
            *(vu0_v4 *)(self + 0x10) = *(vu0_v4 *)D_L20_001E9BE0_003F7350;
            *(f32 *)(self + 0x18) += 0.5f;
            moby_set_state(self, 1, -1);
        }
        break;
    case 1:
        p = D_L20_001E2E80_003F7350;
        *(f32 *)(p + 0x40) = 0.1f;
        *(s32 *)(p + 0x48) = 0x5A;
        *(f32 *)(p + 0x20) = 0.2f;
        *(s32 *)(p + 0x28) = 0x3C;
        *(s32 *)(p + 0x2C) = 0;
        for (i = 0; i < 300; i++) {
            u8 *g = D_L20_00220258_003F7350;
            pos = *(vu0_v4 *)(self + 0x10);
            func_0037E2F0(&vel, 0.5f, 0.5833333730697632f);
            q = particle_spawn_sprite(&pos, &vel, 0x3C, 0, rand_range_signed(2.0f, 3.0f), 0x7F, 0x7F, func_0037E250(0.8f, 1.25f) * 210000.0f * *(f32 *)d,
                                  *(f32 *)d * 2100.0f, 0.0f, 6);
            if (q != 0) {
                q[3] = 0x44;
                q[2] = (*(u8 **)(g + 0xD4))[0];
            }
            q = particle_spawn_sprite(&pos, &vel, 0x3C, 0x7C0030, rand_range_signed(2.0f, 3.0f), 0x30, 0x30, func_0037E250(0.8f, 1.25f) * 210000.0f * 1.25f * *(f32 *)d,
                                  *(f32 *)d * 4200.0f, 0.0f, 0);
            if (q != 0) {
                q[3] = 0x44;
                q[2] = (*(u8 **)(g + 0xD4))[0];
            }
        }
        shockwave_ring_spawn_us(*(void **)(self + 0xB8), &D_L20_001D66B0_003F7350, self + 0x10);
        func_003BD360(self);
        return;
    }
    *(f32 *)d += 0.014166668057441711f;
    if (*(f32 *)d > 1.0f) {
        *(f32 *)d = 1.0f;
    }
    sc = *(f32 *)d * 262500.0f;
    pos = *(vu0_v4 *)(self + 0x10);
    if (func_0037E1D8(2)) {
        n = rand_range_signed(1.0f, -1.0f);
        e = particle_spawn_ember_us(&pos, &D_L20_001D66B0_003F7350, 0xF, 6, 0x7C0030, n, sc * 6.0f, 500.0f, 1.0f, 0.0f, 0.0f);
        if (e != 0) {
            e[2] = (*(u8 **)(D_L20_00220258_003F7350 + 0x170))[1];
        }
    }
    vel.x = pos.x + rand_range_signed(0.0f, 0.04f);
    vel.y = pos.y + rand_range_signed(0.0f, 0.04f);
    vel.z = pos.z + rand_range_signed(0.0f, 0.04f);
    if (func_0037E1D8(2)) {
        vu0_v4 *pv = &vel;
        n = rand_range_signed(1.0f, -1.0f);
        e = particle_spawn_ember_us(pv, &D_L20_001D66B0_003F7350, 0xF, 0x7F, 0x7C0030, n, sc * 2.4f, 500.0f, 1.0f, 0.0f, 0.0f);
        if (e != 0) {
            e[3] = func_0037E1D8(2) ? 0x48 : 0x44;
            e[2] = (*(u8 **)(D_L20_00220258_003F7350 + 0x170))[0];
        }
    }
    for (i = 0; i < 6; i++) {
        u8 *g = D_L20_00220258_003F7350;
        func_0037E2F0(&v3, *(f32 *)d * 0.0833333358168602f, *(f32 *)d * 0.11666667461395264f);
        q = particle_spawn_sprite(&pos, &v3, 0xF, 0, rand_range_signed(2.0f, 5.0f), 0x7F, 0x7F, func_0037E250(0.8f, 1.25f) * 210000.0f * *(f32 *)d,
                              *(f32 *)d * 2100.0f, 0.004055555909872055f, 6);
        if (q != 0) {
            q[3] = 0x44;
            q[2] = (*(u8 **)(g + 0xD4))[0];
        }
        q = particle_spawn_sprite(&pos, &v3, 0xF, 0, rand_range_signed(2.0f, 5.0f), 0x30, 0x30, func_0037E250(0.8f, 1.25f) * 210000.0f * 3.0f * *(f32 *)d,
                              *(f32 *)d * 4200.0f, 0.004055555909872055f, 0);
        if (q != 0) {
            q[3] = 0x44;
            q[2] = (*(u8 **)(g + 0xD4))[0];
        }
    }
}
/* localdecomp:end func_L20_003F7350 */
