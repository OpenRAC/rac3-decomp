#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00475770 (src/levels/shared/L01_00472C98.c). */
#include "common.h"
#include "vu0.h"
extern u8 func_0037E208(s32, s32);
extern s32 func_0037E1D8(s32);
extern f32 func_0037E250(f32, f32);
typedef int s128_00470258 __attribute__((mode(TI)));
typedef struct {
    s128_00470258 v;
    s32 f10;
    s32 f14;
    s16 f18;
    u8 f1A;
} LandingSparkData;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    s32 f4;
    u8 f8;
    u8 f9;
    s16 fA;
    f32 fC;
    s128_00470258 f10;
    LandingSparkData sub;
} LandingSparkParticle;
extern LandingSparkParticle *particle_alloc(s32);
extern u8 func_0037E208(s32, s32);
#include "structs/hero.h"

/* localdecomp:start func_U_L01_00471F78 */
typedef int Q_00475770 __attribute__((mode(TI)));
extern u8 *D_L01_002212B0[];
extern u8 *D_L01_00221174_00471F78[];
extern u8 *particle_sprite_textures_us[];
u8 *func_U_L01_00471F78(Q_00475770 *pos, Q_00475770 *vel, s32 unused, u8 alpha, f32 size, f32 endsize) {
    extern LandingSparkParticle *particle_alloc(s32);
    extern u8 func_0037E208(s32, s32);
    extern s32 func_0037E1D8(s32);
    extern f32 func_0037E250(f32, f32);
    u8 *p = (u8 *)particle_alloc(126);
    u8 *s;
    s32 n;
    if (p != 0) {
        p[1] = 0;
        p[9] = 0x42;
        p[3] = 0x44;
        s = p + 0x20;
        n = func_0037E208(0,2);
        if (n == 0) p[2] = *D_L01_002212B0[0];
        else if (n == 1) p[2] = *D_L01_00221174_00471F78[0];
        else if (n == 2) p[2] = particle_sprite_textures_us[0][10];
        *(f32 *)(p + 0xC) = size * 210000.0f;
        p[8] = func_0037E1D8(255);
        *(s16 *)(p + 0xA) = (func_0037E208(100,120));
        s[0x1C] = 0;
        *(f32 *)(s + 0x10) = 1.0f / *(s16 *)(p + 0xA);
        *(f32 *)(s + 0x14) = endsize;
        s[0x1D] = alpha;
        *(Q_00475770 *)(p + 0x10) = *pos;
        *(Q_00475770 *)s = *vel;
        *(f32 *)(s + 0xC) = func_0037E250(1.6f,6.0f) * 0.00027777778450399637f;
    }
    return p;
}
/* localdecomp:end func_U_L01_00471F78 */
