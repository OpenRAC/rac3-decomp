#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `exhibit_fighter_burst`. Constants changed from PAL to NTSC-U: 33 -> 40; 0.02
 * -> 0.0166667.
 */
/* localdecomp:start func_L24_003A6A70 */
#include "vu0.h"
typedef struct S_003A8668 {
    u8 pad0[0x20];
    f32 unk_20;
    u8 pad24[4];
    s32 unk_28;
    s32 unk_2C;
} S_003A8668;
extern S_003A8668 D_L24_001E2200_003A6A70;
extern void vec_jitter_us(void *, f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
extern u8 *particle_spawn_smoke_puff(void *, void *, u32, s32, s32, s32, s32, s32);
extern void ball_damage_pushed(void *, void *, s32, s32, s32, s32, f32, f32, f32);

/* Bursts the moby into 90 colored particles thrown upwards, probably shakes the screen
   (`camera_transform_museum`) and damages everything within a ball around it. */
void exhibit_fighter_burst_us(u8 *a0) {
    vu0_v4 pos;
    vu0_v4 vel;
    s32 i;
    f32 h;
    u8 r, g, b, a;
    s32 life, size, size2;
    u32 col;

    D_L24_001E2200_003A6A70.unk_20 = 0.075f;
    D_L24_001E2200_003A6A70.unk_28 = 0x28;
    D_L24_001E2200_003A6A70.unk_2C = 0;
    r = 10;
    for (i = 0; i < 90; i++) {
        qzero(&pos);
        vec_jitter_us(&pos, 1.5f);
        h = 1.5f - (fabs_asm(pos.x) + fabs_asm(pos.y)) * 0.5f;
        vec_add_ab(&pos, &pos, a0 + 0x10);
        vel.x = rand_range_us(-1.0f, 1.0f) * 0.0166666675f;
        vel.y = rand_range_us(-1.0f, 1.0f) * 0.0166666675f;
        vel.z = rand_range_us(4.0f, h * 6.5f + 5.0f) * 0.0166666675f;
        g = rand_below_us(200);
        b = 0xC8;
        if (rand_below_us(2) == 0) {
            b = 0xFF;
        }
        a = rand_below_us(0x80) + 0x64;
        col = (a << 24) | (r << 16) | (g << 8) | b;
        life = rand_below_us(10) + 30;
        size = rand_below_us(50) + 50;
        size2 = rand_below_us(50);
        particle_spawn_smoke_puff(&pos, &vel, col, 0, life, size, size2 + 250, i & 1);
    }
    ball_damage_pushed(a0, a0 + 0x10, 0x10000, 0, 1, 0, 2.0f, 10.0f, 1.0f);
}
/* localdecomp:end func_L24_003A6A70 */
