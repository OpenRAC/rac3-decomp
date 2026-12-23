#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
typedef struct {
    vu0_v4 pos;
    u8 pad10[0x450];
} BossExplosionBurstCameraUs;
extern BossExplosionBurstCameraUs D_L01_001E2AC0_00330C80[];
extern f32 D_L01_002AF490[];
extern u8 particle_type_textures_us[];
extern s32 D_L01_001DCF40;
extern f32 func_00388A28(f32, f32);
extern s32 func_0037E208(s32, s32);
extern f32 func_0037E250(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 func_00389380(f32, f32);
extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* NTSC-U counterpart of func_L01_00331230. */
/* localdecomp:start func_L01_00330C80 */
__asm__(".extern D_L01_001DCF40, 4");

extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, s32, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern s32 sphere_in_view(void *, s32, f32);
extern void light_moby_spawn(u8 *, u8 *, s32, s32);
extern void func_L01_00331720_00330C80(u8 *, f32);
extern void explosion_dome_spawn_us(f32, void *, void *, void *, s32, u8, u8, u8, u8);
extern u8 D_L01_002AF440[];
extern s32 D_001D52F0_00330C80;

typedef struct {
    u8 pad0[0xC];
    f32 scale;
    u8 pad10[0xC];
    s16 h1C;
    u8 pad1E[2];
    s32 n20;
    s32 n24;
    s32 n28;
    u8 pad2C[0x40 - 0x2C];
    s32 w40;
    s32 w44;
    s32 w48;
    s32 w4C;
    s32 w50;
    s32 w54;
    u8 pad58[4];
    s32 w5C;
    u8 pad60[0x6C - 0x60];
    f32 f6C;
} ExplosionBurstVars;

typedef struct {
    u8 pad0[0x20];
    vu0_v4 v20;
} ExplosionLightTemplate;

void func_L01_00330C80(u8 *a0, void *a1, void *a2, f32 f12) {
    vu0_v4 v1;
    vu0_v4 v2;
    ExplosionBurstVars *s = *(ExplosionBurstVars **)(a0 + 0x68);
    u8 *e;
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    s32 t;
    f32 ang;
    f32 a;
    f32 b;
    f32 c;
    f32 sx;
    f32 sy;

    sx = s->scale * 3.0f * 210000.0f;
    sy = s->scale * 4.5f * 210000.0f;
    e = particle_spawn_flame(a0 + 0x10, a2, 30, s->w40, 0, 0x64, 0,
                          sx, sy, 0, 0.0f);
    if (e != 0) {
        e[2] = **(u8 **)(particle_type_textures_us + 0x170);
    }
    e = particle_spawn_flame(a0 + 0x10, a2, 30, s->w44, 0, 0x64, 0,
                          sx, sy, 0, 0.0f);
    if (e != 0) {
        e[2] = **(u8 **)(particle_type_textures_us + 0x170);
    }
    for (i = 0; i < 2; i++) {
        u8 *g = particle_type_textures_us;
        e = particle_spawn_flame(a0 + 0x10, a2, 30, s->w40, 0, 0x7F, 0,
                              sx, sy, 0, 0.0f);
        if (e != 0) {
            e[2] = (*(u8 **)(g + 0x170))[5];
        }
    }
    for (j = 0; j < 2; j++) {
        u8 *g = particle_type_textures_us;
        e = particle_spawn_flame(a0 + 0x10, a2, 30, s->w40, 0, 0x7F, 0,
                              sx, sy, 0, 0.0f);
        if (e != 0) {
            e[2] = (*(u8 **)(g + 0x170))[6];
        }
    }
    ang = func_00388A28(D_L01_001E2AC0_00330C80[D_001D52F0_00330C80].pos.x - ((vu0_v4 *)(a0 + 0x10))->x,
                        D_L01_001E2AC0_00330C80[D_001D52F0_00330C80].pos.y - ((vu0_v4 *)(a0 + 0x10))->y);
    for (k = 0; k < s->n20; k++) {
        s32 n;
        u8 *q;
        u8 *g;

        n = rand_range_signed(2.0f, 5.0f);
        D_L01_001DCF40 = (D_L01_001DCF40 + 1) % 44;
        v1.x = ((vu0_v4 *)(a0 + 0x10))->x + D_L01_002AF490[D_L01_001DCF40] * 0.1f * s->scale;
        D_L01_001DCF40 = (D_L01_001DCF40 + 1) % 44;
        v1.y = ((vu0_v4 *)(a0 + 0x10))->y + D_L01_002AF490[D_L01_001DCF40] * 0.1f * s->scale;
        D_L01_001DCF40 = (D_L01_001DCF40 + 1) % 44;
        v1.z = ((vu0_v4 *)(a0 + 0x10))->z + D_L01_002AF490[D_L01_001DCF40] * 0.1f * s->scale;
        a = func_0037E250(0.6f, 1.0f) * s->scale;
        b = func_0037E250(9.0f, 12.0f) * s->scale;
        c = func_00389380(ang, rand_range_signed(0.0f, 1.3962634f));
        b *= 0.016666668f;
        v2.x = func_00388960(c) * b;
        v2.y = func_00388978(c) * b;
        v2.z = 0.0f;
        b = func_0037E250(0.0f, 12.0f) * s->scale;
        v2.z = b * 0.016666668f;
        vec_add_ba(&v2, &v2, a2);
        particle_spawn_sprite(&v1, &v2, func_0037E208(30, 50), s->w48, n, 0x7F,
                          0x7F, a * 210000.0f, s->scale * 0.01f * 210000.0f, 0.004055556f, 1);
        g = particle_type_textures_us;
        n *= -2;
        q = particle_spawn_sprite(&v1, &v2, func_0037E208(30, 50), s->w4C, n, 0x30,
                              0x30, (a *= 6.0f) * 210000.0f, s->scale * 0.02f * 210000.0f, 0.004055556f, 0);
        if (q != 0) {
            q[2] = **(u8 **)(g + 0xD4);
        }
    }
    for (m = 0; m < s->n24; m++) {
        s32 n;

        n = rand_range_signed(2.0f, 5.0f);
        D_L01_001DCF40 = (D_L01_001DCF40 + 1) % 44;
        v1.x = ((vu0_v4 *)(a0 + 0x10))->x + D_L01_002AF490[D_L01_001DCF40] * 0.1f * s->scale;
        D_L01_001DCF40 = (D_L01_001DCF40 + 1) % 44;
        v1.y = ((vu0_v4 *)(a0 + 0x10))->y + D_L01_002AF490[D_L01_001DCF40] * 0.1f * s->scale;
        D_L01_001DCF40 = (D_L01_001DCF40 + 1) % 44;
        v1.z = ((vu0_v4 *)(a0 + 0x10))->z + D_L01_002AF490[D_L01_001DCF40] * 0.1f * s->scale;
        a = func_0037E250(0.75f, 1.5f) * s->scale;
        b = func_0037E250(9.0f, 12.0f) * s->scale;
        c = func_00389380(ang, rand_range_signed(0.0f, 1.3962634f));
        b *= 0.016666668f;
        v2.x = func_00388960(c) * b;
        v2.y = func_00388978(c) * b;
        v2.z = 0.0f;
        b = func_0037E250(0.0f, 12.0f) * s->scale;
        v2.z = b * 0.016666668f;
        vec_add_ba(&v2, &v2, a2);
        particle_spawn_sprite(&v1, &v2, func_0037E208(30, 50), s->w50, n, 0x7F,
                          0x7F, a * 210000.0f, s->scale * 0.01f * 210000.0f, 0.004055556f, 5);
    }
    for (t = 0; t < s->n28; t++) {
        s32 n;

        n = rand_range_signed(2.0f, 5.0f);
        D_L01_001DCF40 = (D_L01_001DCF40 + 1) % 44;
        v1.x = ((vu0_v4 *)(a0 + 0x10))->x + D_L01_002AF490[D_L01_001DCF40] * 0.1f * s->scale;
        D_L01_001DCF40 = (D_L01_001DCF40 + 1) % 44;
        v1.y = ((vu0_v4 *)(a0 + 0x10))->y + D_L01_002AF490[D_L01_001DCF40] * 0.1f * s->scale;
        D_L01_001DCF40 = (D_L01_001DCF40 + 1) % 44;
        v1.z = ((vu0_v4 *)(a0 + 0x10))->z + D_L01_002AF490[D_L01_001DCF40] * 0.1f * s->scale;
        a = func_0037E250(0.6f, 1.0f) * s->scale;
        b = func_0037E250(9.0f, 12.0f) * s->scale;
        c = func_00389380(ang, rand_range_signed(0.0f, 1.3962634f));
        b *= 0.016666668f;
        v2.x = func_00388960(c) * b;
        v2.y = func_00388978(c) * b;
        v2.z = 0.0f;
        b = func_0037E250(0.0f, 12.0f) * s->scale;
        v2.z = b * 0.016666668f;
        vec_add_ba(&v2, &v2, a2);
        particle_spawn_sprite(&v1, &v2, func_0037E208(30, 50), s->w54, n, 0x7F,
                          0x7F, a * 210000.0f, s->scale * 2100.0f, 0.004055556f, 3);
    }
    if (s->h1C != 0) {
        s32 col;
        s32 c1;
        s32 c2;
        s32 c3;
        *(vu0_q *)&v2 = 0;
        v2.z = s->scale * 8.0f * 0.016666668f;
        *(vu0_q *)&v1 = *(vu0_q *)&v2;
        vec_add_ba(&v1, &v1, a2);
        col = s->w5C;
        c2 = col >> 16;
        c1 = col >> 8;
        c3 = col >> 24;
        explosion_dome_spawn_us(s->scale * 3.5f, a0, a0 + 0x10, &v1, 16, col & 0xFF, c1 & 0xFF, c2 & 0xFF, c3 & 0xFF);
    }
    if (0.0f < f12) {
        v1 = *(vu0_v4 *)(a0 + 0x10);
        v1.w = s->scale * 3.0f;
        if (sphere_in_view(&v1, 0, 96.0f) > 0) {
            ExplosionLightTemplate *p = (ExplosionLightTemplate *)D_L01_002AF440;
            p->v20.y = f12;
            p->v20.z = f12;
            p->v20.x = f12;
            light_moby_spawn((u8 *)p, a0 + 0x10, 0, 0);
        }
    }
    if (0.0f < s->f6C) {
        func_L01_00331720_00330C80(a0, s->f6C);
    }
}
/* localdecomp:end func_L01_00330C80 */
