#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00386410 (src/levels/shared/L01_0037EFC8.c). */
#include "common.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "vu0.h"
#include "vu0.h"
extern f32 rand_range_signed(f32, f32);
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/moby.h"
extern u8 zero_vector_us_l01[] __attribute__((section(".sdata")));
extern f32 rand_range_signed(f32, f32);
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/weapon.h"
#include "vu0.h"
extern f32 rand_range_signed(f32, f32);
#include "vu0.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_00385220 */
extern vu0_v4 D_L01_001E2A40_00385220;
extern u8 *glow_particle_textures_us[];
extern u8 zero_vector_us_l01[8];
void n90_bullet_impact_us(u8 *self, vu0_v4 *position, void *unused, s32 small) {
    extern f32 func_0037E250(f32, f32);
    extern f32 func_0037E2A8(void);
    extern void func_0037E4B8(void *, f32, f32, f32);
    extern void func_00388830(void *, void *, f32);
    extern f32 rand_range_signed(f32, f32);
    extern s32 func_0037E208(s32, s32);
    extern u8 *particle_spawn_glow_us(void *, void *, s32, s32, f32, s32, s32, f32, s32, s32, s32);
    extern u8 *particle_spawn_burst(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 a3, s32 spin,
                                 void *velocity, s32 t2, s32 t3, s16 arg8, s32 arg9);
    vu0_v4 velocity, delta, spawn;
    u8 *vars = *(u8 **)(self + 0x68);
    u8 *p;
    u8 *particle;
    f32 angle, random, size, speed;
    s32 life;
    if (*(s32 *)(vars + 0x3C) < 2) {
        angle = func_0037E250(-0.9599310755729675f, -1.3962633609771729f);
        random = func_0037E2A8();
        speed = func_0037E250(0.0f, 0.5f) * 0.0166666675f;
        func_0037E4B8(&velocity, speed, random, angle);
        vec_sub_ba(&delta, &D_L01_001E2A40_00385220, position);
        func_00388830(&delta, &delta, 0.15f);
        vec_add_ba(position, position, &delta);
        size = func_0037E250(50000.0f, 80000.0f);
        spawn.x = position->x + rand_range_signed(0.0f, 0.175f);
        spawn.y = position->y + rand_range_signed(0.0f, 0.175f);
        spawn.z = position->z + rand_range_signed(0.0f, 0.175f);
        if (small) {
            p = particle_spawn_glow_us(&spawn, &velocity, 0x4F5050FF, 0x102434EE, size, func_0037E208(10, 20), 1, 0.5f, -1, -1, 1);
        } else {
            p = particle_spawn_glow_us(&spawn, &velocity, 0x4F5050FF, 0x102434EE, size, func_0037E208(25, 60), 1, 0.5f, -1, -1, 1);
        }
        if (p) p[2] = *glow_particle_textures_us[0];
    }
    particle_spawn_burst((u8 *)position, 40, 0.1f, 1.05f, 0x64FFFFFF, 2, 4, zero_vector_us_l01, 0, 1, 6, 1);
    particle_spawn_burst((u8 *)position, 30, 0.4f, 2.05f, 0x3C3882F7, 2, 0, zero_vector_us_l01, 0, 0, 6, 1);
    particle_spawn_burst((u8 *)position, 40, 0.15f, 1.65f, 0x323882F7, 0, 2, zero_vector_us_l01, 0, 4, 6, 1);
    particle_spawn_burst((u8 *)position, 27, 0.5f, 2.35f, 0x3C0045F7, 2, 0, zero_vector_us_l01, 3, 0, 6, 1);
    particle_spawn_burst((u8 *)position, 27, 0.3f, 1.75f, 0x1E0045F7, 1, -2, zero_vector_us_l01, 3, 4, 6, 1);
    if (*(s32 *)(vars + 0x3C) < 2) {
        particle = particle_spawn_burst((u8 *)position, 10, 0.9f, 0.7f, 0x80141414, 2, 2, zero_vector_us_l01, 0, 2, 6, 1);
        if (particle) particle[3] = 0x44;
        particle = particle_spawn_burst((u8 *)position, 10, 1.7f, 0.7f, 0x80141414, 2, -1, zero_vector_us_l01, 1, 2, 6, 1);
        if (particle) particle[3] = 0x44;
        particle = particle_spawn_burst((u8 *)position, 10, 2.0f, 1.5f, 0x64141414, 2, 1, zero_vector_us_l01, 1, 2, 6, 1);
        if (particle) particle[3] = 0x44;
    }
}
/* localdecomp:end func_L01_00385220 */
