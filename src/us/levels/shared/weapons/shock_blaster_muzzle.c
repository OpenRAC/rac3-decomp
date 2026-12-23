#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0036CB08 (src/levels/shared/L01_0036B670.c). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_0036BB68 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_0036CB08;

extern void func_00389158(void *, void *, void *, f32);
extern void func_003886E8(void *, void *, f32);
extern f32 func_0037E250(f32, f32);
extern f32 func_00389380(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern u8 *particle_spawn_smoke_us(void *, f32, f32, f32, s32, void *, f32, u32, s32);
extern u8 *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void func_003BF2F8(void *, void *, f32);
extern void func_00389118(void *, void *, void *);
extern f32 func_0037E2A8(void);
extern void func_0037E4B8(void *, f32, f32, f32);
extern s32 colour_swap_channels(u32, s32);
extern s32 func_0037E208(s32, s32);
extern u8 *particle_spawn_fire_puff_us(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);

typedef struct { u8 p0[0x110]; u8 v110[0x250]; s32 f360; u8 p364[0x6C0 - 0x364]; u8 v6C0[0x10]; u8 v6D0[0x10]; } ShockMuzzleHero;
extern ShockMuzzleHero hero_us;
void shock_blaster_muzzle_us(u8 *self, V4_0036CB08 *pos) {
    V4_0036CB08 q;
    V4_0036CB08 dir;
    V4_0036CB08 up = { 0.3f, -1.0f, 0.0f };
    V4_0036CB08 center;
    V4_0036CB08 step;
    V4_0036CB08 p60;
    V4_0036CB08 drift;
    V4_0036CB08 off;
    V4_0036CB08 p90;
    u8 *p;
    f32 ang;
    f32 life;
    f32 scale;
    s32 i;
    s32 j;
    s32 n;
    u8 *e;
    u8 *sub;

    up.w = 1.0f;
    ang = 0.0f;
    center = *pos;
    func_00389158(&up, hero_us.v6C0, hero_us.v6D0, 0.34906584f);
    dir = up;
    qzero(&drift);
    if (hero_us.f360 != 0) {
        func_003886E8(&drift, hero_us.v110, 1.7f);
    }
    func_003886E8(&off, hero_us.v6C0, 0.4f);
    vec_add_ab(&center, &center, &off);
    for (i = 0; i < 20; i++) {
        ang = func_00389380(ang, func_0037E250(0.0f, 0.62831855f));
        func_003886E8(&step, &dir, func_0037E250(0.200000018f, 0.266666681f));
        vec_add_ab(&step, &step, &drift);
        p60.x = center.x + rand_range_signed(0.0f, 0.3f);
        p60.y = center.y + rand_range_signed(0.0f, 0.3f);
        p60.z = center.z + rand_range_signed(0.0f, 0.3f);
        n = rand_range_signed(1.0f, 2.0f);
        e = particle_spawn_smoke_us(&p60, 0.0f, 1.0f, 1.01f, n, hero_us.v110,
                              func_0037E250(0.2f, 0.75f) * 210000.0f, 0x7FFFFFFF, 0);
        if (e != 0) {
            e[3] = 0x48;
            *(s16 *)(e + 0xA) = 60;
            e[9] = 0x44;
            sub = e + 0x20;
            *(f32 *)(sub + 0x1C) = 5.0f;
            *(s32 *)(sub + 0x4) = 3;
            sub[0xA] = 0x30;
            sub[0xB] = e[0xA];
        }
        p60.x = center.x + rand_range_signed(0.0f, 0.6f);
        p60.y = center.y + rand_range_signed(0.0f, 0.6f);
        p60.z = center.z + rand_range_signed(0.0f, 0.6f);
        life = func_0037E250(0.2f, 1.75f);
        vec_sub_ab(&p60, &p60, &step);
        particle_spawn_ember_us(&p60, &step, 6, 0x7F, 0x404040, n, life * 210000.0f, 500.0f, 0.95f, 0.0f, 0.0f);
        if (fabs_asm(ang) > 1e-5f) {
            func_003BF2F8(&q, hero_us.v6C0, ang);
            func_00389118(&dir, &up, &q);
        }
    }
    {
        f32 k = func_0037E250(8.0f, 12.0f) * 0.0166666675f;
        func_003886E8(&up, hero_us.v6C0, k);
    }
    scale = 0.5f;
    for (j = 0; j < 2; j++) {
        f32 pitch = func_0037E250(0.2617994f, 1.3962634f);
        f32 yaw = func_0037E2A8();
        func_0037E4B8(&p90, scale * (func_0037E250(7.0f, 10.5f) * 0.0166666675f), yaw, pitch);
        vec_add_ab(&p90, &p90, &up);
        p90.z += 0.0500000045f;
        {
            s32 c0 = colour_swap_channels(0x4F007FFF, 0);
            s32 c1 = colour_swap_channels(0x1F00007F, 0);
            particle_spawn_fire_puff_us(pos, &p90, c0, c1, func_0037E208(60, 120), 1, -1, -1, 0, scale * 40000.0f);
        }
    }
}
/* localdecomp:end func_L01_0036BB68 */
