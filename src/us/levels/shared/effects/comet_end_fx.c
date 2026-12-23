#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00396B78 (src/levels/shared/L01_00396B78.c). */
#include "common.h"
#include "vu0.h"
/* localdecomp:start func_L01_00395700 */
#include "vu0.h"
typedef int u128_00396B78 __attribute__((mode(TI)));
typedef struct { s32 v[2]; } CometSparkKinds;
extern void func_0039FE80(s32, s32, void *);
extern void func_00388830(void *, void *, f32);
extern void func_00388758(void *, void *, void *);
extern f32 func_0037E2A8(void);
extern s32 func_0013D3E0(void);
extern f32 func_00389380(f32, f32);
extern s32 func_0037E208(s32, s32);
extern void particle_spawn_ember_smoke(void *, void *, s32, s32, f32);
extern s32 particle_spawn_ranged_ember_smoke_us(void *, void *, s32, f32, s32);
extern CometSparkKinds nanotech_pickup_glow_size[];

void comet_end_fx_us(u8 *m, s32 unused, void *pos, void *dir) {
    extern void func_003886E8(void *, void *, f32);
    extern void func_00389158(void *, void *, void *, f32);
    u8 *vars = *(u8 **)(m + 0x68);
    vu0_v4 v0;
    vu0_v4 v1;
    vu0_v4 v2;
    vu0_v4 v3;
    CometSparkKinds tbl;
    vu0_v4 v4;
    s32 i;
    f32 f;

    func_0039FE80(0, 0, m);
    func_00388830(&v0, dir, 2.0f);
    vec_add_ab(&v0, &v0, pos);
    func_00388758(&v3, pos, &v0);
    func_00388830(&v1, dir, 0.15f);
    vec_add_ba(&v1, pos, &v1);
    func_00388830(&v3, &v3, 1.0f);
    func_003886E8(&v2, dir, 0.0009765625f);
    func_00388830(&v2, &v2, 1.0f);
    tbl = nanotech_pickup_glow_size[0];
    f = func_0037E2A8();
    for (i = 23; i >= 0; i--) {
        func_00389158(&v4, &v3, dir, f);
        particle_spawn_ember_smoke(&v1, &v4, tbl.v[func_0013D3E0() % 2], 20, 0.0416666679f);
        f = func_00389380(f, 0.27318197f);
    }
    for (i = 0; i < 24; i++) {
        f32 t = (f32)i / 23.0f * 1.5f;
        particle_spawn_ranged_ember_smoke_us(pos, &v2, tbl.v[func_0013D3E0() % 2], t, func_0037E208(30, 50));
    }
    *(u128_00396B78 *)vars = *(u128_00396B78 *)&v2;
}
/* localdecomp:end func_L01_00395700 */
