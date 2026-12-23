#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_004729D8 (src/levels/shared/L01_004729D8.c). */
#include "common.h"
/* localdecomp:start func_L01_0046F288 */
typedef int Q_004729D8 __attribute__((mode(TI)));

extern u8 *particle_packed_frames_texture_us[];
extern u8 *particle_alloc(s32);
extern s32 func_0037E1D8(s32);
extern s32 func_0037E208(s32, s32);
extern f32 func_0037E250(f32, f32);

u8 *particle_spawn_packed_frames_us(Q_004729D8 *pos, f32 *a, f32 *b, s32 render, s32 life, u8 c1E, u8 c1F, u8 c1C, u8 c1D, u8 tex, f32 scale)
{
    u8 *p = particle_alloc(0x6C);
    u8 *s;
    f32 *v;
    s32 t, n;
    if (p != 0) {
        *(Q_004729D8 *)(p + 0x10) = *pos;
        p[3] = render;
        p[1] = 0;
        p[9] = 0x44;
        s = p + 0x20;
        p[8] = func_0037E1D8(0xFF);
        v = (f32 *)(p + 0x30);
        p[2] = *particle_packed_frames_texture_us[0];
        *(s16 *)(p + 0xA) = life;
        ((f32 *)s)[0] = a[0];
        ((f32 *)s)[1] = a[1];
        ((f32 *)s)[2] = a[2];
        v[0] = b[0];
        v[1] = b[1];
        v[2] = b[2];
        t = func_0037E208(0, 0xB);
        if (tex != 0 && tex < 15) n = tex;
        else n = func_0037E208(0, 0xF);
        s[0xC] = t | (n << 4);
        s[0xD] = func_0037E208(1, 4) << 4;
        s[0xE] = life;
        if (c1E == 0) s[0x1E] = (s32)(func_0037E250(0.3f, 0.5f) * 128.0f);
        else s[0x1E] = c1E;
        if (c1F == 0) s[0x1F] = (s32)(func_0037E250(1.0f, 2.0f) * 128.0f);
        else s[0x1F] = c1F;
        if (c1C == 0) s[0x1C] = (s32)(func_0037E250(0.9f, 1.1f) * 0.0833333358f * 128.0f);
        else s[0x1C] = c1C;
        if (c1D == 0) s[0x1D] = (s32)(func_0037E250(0.0f, 0.0125f) * 128.0f);
        else s[0x1D] = c1D;
        s[0xF] = (s32)(scale * 128.0f);
        *(s32 *)(p + 4) = ((n + 0x70) << 24) | 0x103080;
    }
    return p;
}
/* localdecomp:end func_L01_0046F288 */
