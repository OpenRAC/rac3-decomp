#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

typedef struct { f32 v[4]; } __attribute__((aligned(16))) Vec4_0039E0C8;

/* localdecomp:start func_L01_0039BE00 */
/* NTSC-U particle lifetimes are passed through in 60 Hz frames. */
extern u8 *D_L01_00221174_0039BE00[], *particle_glob_textures_us[], *D_L01_002211A0_0039BE00[];
void infecto_small_blob_trail(u8 *self)
{
    extern s32 func_0037E1D8(s32);
    extern s32 func_0037E208(s32, s32);
    extern void func_0037E2F0(void *, f32, f32);
    extern void func_003886E8(f32 *, f32 *, f32);
    extern u8 *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
    extern void gravity_up(void *, void *);
    extern f32 func_0037E250(f32, f32);
    extern void func_00388830(Vec4_0039E0C8 *, Vec4_0039E0C8 *, f32);
    extern void particle_spawn_spark_us(void *, void *, s32, f32, f32);
    vu0_v4 position;
    vu0_v4 velocity;
    vu0_v4 offset;
    s32 spin;
    u8 *p;
    vu0_v4 direction;
    if (func_0037E1D8(3) == 0) {
        s32 life;
        func_0037E2F0(&velocity, 0.035f, 0.05f);
        func_003886E8((f32 *)&offset, (f32 *)&velocity, 10.0f);
        vec_add_ab(&position, &offset, self + 0x10);
        life = func_0037E208(10, 30);
        spin = func_0037E208(-1, -3);
        p = particle_spawn_sprite(&position, &velocity, life, 0x5A182, spin, 64, 0, 84000.0f, 189000.0f, 0.006666666828f, 0);
        if (p) {
            p[3] = func_0037E1D8(2) ? 0x48 : 0x44;
            p[2] = *D_L01_00221174_0039BE00[0];
        }
    }
    if (func_0037E1D8(3) == 0) {
        s32 life;
        func_0037E2F0(&velocity, 0.01f, 0.04f);
        func_003886E8((f32 *)&offset, (f32 *)&velocity, 10.0f);
        vec_add_ab(&position, &offset, self + 0x10);
        life = func_0037E208(10, 30);
        spin = func_0037E208(-1, -3);
        p = particle_spawn_sprite(&position, &velocity, life, 0x5A182, spin, 64, 0, 63000.00390625f, 42000.0f, 0.006666666828f, 0);
        if (p) {
            p[3] = func_0037E1D8(2) ? 0x48 : 0x44;
            p[2] = *particle_glob_textures_us[0];
        }
    }
    if (func_0037E1D8(3) == 0) {
        s32 life;
        func_0037E2F0(&velocity, 0.01f, 0.03f);
        func_003886E8((f32 *)&offset, (f32 *)&velocity, 10.0f);
        vec_add_ab(&position, &offset, self + 0x10);
        life = func_0037E208(10, 30);
        spin = func_0037E208(-1, -3);
        p = particle_spawn_sprite(&position, &velocity, life, 0x5A182, spin, 64, 0, 63000.00390625f, 21000.0f, 0.006666666828f, 0);
        if (p) {
            p[3] = func_0037E1D8(2) ? 0x48 : 0x44;
            p[2] = *D_L01_002211A0_0039BE00[0];
        }
    }
    if (func_0037E1D8(3) == 0) {
        s32 life;
        func_0037E2F0(&velocity, 0.01f, 0.03f);
        func_003886E8((f32 *)&offset, (f32 *)&velocity, 20.0f);
        vec_add_ab(&position, &offset, self + 0x10);
        gravity_up(self + 0x10, &direction);
        func_00388830((Vec4_0039E0C8 *)&direction, (Vec4_0039E0C8 *)&direction, -func_0037E250(0.01f, 0.05f));
        particle_spawn_spark_us(&position, &direction, 0x4005A182, -1.0f, -0.004166666884f);
    }
}
/* localdecomp:end func_L01_0039BE00 */
