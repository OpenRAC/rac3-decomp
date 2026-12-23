#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00472560 (src/levels/shared/L01_00470E48.c). */
#include "common.h"
#include "vu0.h"
typedef int s128 __attribute__((mode(TI)));
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"

/* localdecomp:start func_L01_0046EE10 */
extern u8 *particle_alloc(s32);
extern u8 *particle_ranged_ember_textures_us[];
extern s32 func_0037E1D8(s32);
extern s32 func_0037E208(s32, s32);
extern f32 func_0037E250(f32, f32);

u8 *particle_spawn_ranged_ember_smoke_us(s128 *pos, f32 *vel, f32 scale, s32 id, s32 life) {
    u8 *p;
    u8 *q;
    s32 r;

    p = particle_alloc(0x6B);
    if (p != 0) {
        *(s128 *)(p + 0x10) = *pos;
        p[3] = id;
        p[1] = 0;
        q = p + 0x20;
        p[9] = 0x44;
        p[8] = func_0037E1D8(0xFF);
        p[2] = *particle_ranged_ember_textures_us[0];
        *(s16 *)(p + 0xA) = life;
        *(f32 *)(q + 0) = vel[0];
        *(f32 *)(q + 4) = vel[1];
        *(f32 *)(q + 8) = vel[2];
        r = func_0037E208(0xF, 0xB);
        *(s32 *)(q + 0xC) = (r << 16) + (r << 8) + r;
        q[0x10] = func_0037E208(1, 4);
        q[0x11] = life;
        q[0x13] = 0;
        q[0x12] = func_0037E208(0x5F, 0x7F);
        *(f32 *)(q + 0x18) = func_0037E250(0.125f, 0.15f) * 0.5f * 210000.0f;
        *(f32 *)(q + 0x1C) = func_0037E250(0.25f, 0.5f) * 210000.0f;
        q[0x14] = (s32)(scale * 128.0f);
        q[0x15] = (s32)(func_0037E250(0.9f, 1.1f) * 0.0833333358f * 128.0f);
        q[0x16] = (s32)(func_0037E250(0.0f, 0.0125f) * 128.0f);
        q[0x17] = 0;
        *(s32 *)(p + 4) = (q[0x12] << 24) | 0x103080;
    }
    return p;
}
/* localdecomp:end func_L01_0046EE10 */
