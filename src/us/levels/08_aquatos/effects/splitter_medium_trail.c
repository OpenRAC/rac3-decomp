#include "common.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L08_0039ED70 (src/levels/08_aquatos/L08_0039ED70.c) */
#include "vu0.h"

/* localdecomp:start func_L08_0039D270 */
#include "vu0.h"
extern s32 func_0037E1D8(s32);
extern f32 func_0037E2A8(void);
extern f32 func_0037E250(f32, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern void particle_spawn_gas_cloud(f32, f32, void *, s32, s32, s32);

void splitter_medium_trail_us(u8 *a0) {
    vu0_v4 v;
    f32 ang;
    f32 r;
    f32 c;
    f32 d;
    s32 n;
    f32 scale;

    if (a0[0x31] == 0) {
        return;
    }
    scale = 0.7f;
    if (func_0037E1D8(14) == 0) {
        ang = func_0037E2A8();
        r = func_0037E250(0.0f, 0.1f);
        c = func_0037E250(0.0f, 1.0f) * scale;
        d = func_0037E250(1.0f, 2.0f) * scale;
        n = func_0037E250(180.0f, 240.0f);
        v.x = func_00388960(ang) * r;
        v.y = func_00388978(ang) * r;
        v.z = 0.0f;
        vec_add_ba(&v, &v, a0 + 0x10);
        particle_spawn_gas_cloud(c, d, &v, 0x40005840, 0x5840, n);
    }
    if (func_0037E1D8(4) == 0) {
        ang = func_0037E2A8();
        r = func_0037E250(0.0f, 0.1f);
        c = func_0037E250(0.0f, 3.5f) * scale;
        d = func_0037E250(3.5f, 4.5f) * scale;
        n = func_0037E250(180.0f, 240.0f);
        v.x = func_00388960(ang) * r;
        v.y = func_00388978(ang) * r;
        v.z = 0.0f;
        vec_add_ba(&v, &v, a0 + 0x10);
        particle_spawn_gas_cloud(c, d, &v, 0x30005840, 0x7040, n);
    }
}
/* localdecomp:end func_L08_0039D270 */
