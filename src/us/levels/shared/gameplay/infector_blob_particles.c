#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003E1590 (src/levels/shared/L01_003E1550.c). */
#include "common.h"
#include "vu0.h"


/* localdecomp:start func_L01_003DF888 */
extern s32 func_0037E1D8(s32);
extern s32 func_0037E208(s32, s32);
extern f32 func_0037E250(f32, f32);
extern void func_0037E2F0(void *, f32, f32);
extern void func_003886E8(f32 *, f32 *, f32);
extern u8 *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern void gravity_up(void *, void *);
extern void func_00388830(f32 *, f32 *, f32);
extern void particle_spawn_spark_us(void *, void *, s32, f32, f32);
extern u8 *D_L01_00221174_003DF888[], *particle_glob_textures_us[], *D_L01_002211A0_003DF888[];
void infector_blob_particles_us(u8 *self) {
    vu0_v4 position, velocity, offset, direction;
    if (func_0037E1D8(3) == 0) {
        s32 life, spin;
        u8 *p;
        func_0037E2F0(&velocity, 0.035f, 0.05f);
        func_003886E8((f32 *)&offset, (f32 *)&velocity, 10.0f);
        vec_add_ab(&position, &offset, self + 0x10);
        life = (func_0037E208(10, 30));
        spin = func_0037E208(-1, -3);
        p = particle_spawn_sprite(&position, &velocity, life, 0x5A182, spin, 64, 0, 126000.0078125f, 231000.0f, 0.00666666683f, 0);
        if (p) {
            p[3] = func_0037E1D8(2) ? 0x48 : 0x44;
            p[2] = *D_L01_00221174_003DF888[0];
        }
    }
    if (func_0037E1D8(3) == 0) {
        s32 life, spin;
        u8 *p;
        func_0037E2F0(&velocity, 0.01f, 0.04f);
        func_003886E8((f32 *)&offset, (f32 *)&velocity, 10.0f);
        vec_add_ab(&position, &offset, self + 0x10);
        life = (func_0037E208(10, 30));
        spin = func_0037E208(-1, -3);
        p = particle_spawn_sprite(&position, &velocity, life, 0x5A182, spin, 64, 0, 105000.0f, 84000.0f, 0.00666666683f, 0);
        if (p) {
            p[3] = func_0037E1D8(2) ? 0x48 : 0x44;
            p[2] = *particle_glob_textures_us[0];
        }
    }
    if (func_0037E1D8(3) == 0) {
        s32 life, spin;
        u8 *p;
        func_0037E2F0(&velocity, 0.01f, 0.03f);
        func_003886E8((f32 *)&offset, (f32 *)&velocity, 10.0f);
        vec_add_ab(&position, &offset, self + 0x10);
        life = (func_0037E208(10, 30));
        spin = func_0037E208(-1, -3);
        p = particle_spawn_sprite(&position, &velocity, life, 0x5A182, spin, 64, 0, 84000.0f, 42000.0f, 0.00666666683f, 0);
        if (p) {
            p[3] = func_0037E1D8(2) ? 0x48 : 0x44;
            p[2] = *D_L01_002211A0_003DF888[0];
        }
    }
    if (func_0037E1D8(3) == 0) {
        func_0037E2F0(&velocity, 0.01f, 0.03f);
        func_003886E8((f32 *)&offset, (f32 *)&velocity, 20.0f);
        vec_add_ab(&position, &offset, self + 0x10);
        gravity_up(self + 0x10, &direction);
        func_00388830((f32 *)&direction, (f32 *)&direction, -func_0037E250(0.01f, 0.05f));
        particle_spawn_spark_us(&position, &direction, 0x4005A182, -1.0f, -0.00416666688f);
    }
}
/* localdecomp:end func_L01_003DF888 */
