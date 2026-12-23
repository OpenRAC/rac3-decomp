#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00373F78 (src/levels/shared/L01_00373438.c). */
#include "common.h"
#include "vu0.h"
extern f32 rand_range_signed(f32, f32);


/* localdecomp:start func_L01_00372F48 */
typedef struct { u8 p[0xD4]; u8 *a; u8 pad[0x16C - 0xD8]; u8 *b; } RiftSprayTextureTable;
extern s32 rift_fire_large_effects_us;
__asm__(".extern D_L01_001DDA84, 4");
extern RiftSprayTextureTable particle_type_textures_us;
extern u8 zero_vector_us_l01[] __attribute__((section(".sdata")));
extern vu0_v4 hero_fire_dir_us[];
void rift_fire_sparkles_us(u8 *obj) {
    extern void func_003886E8(void *, void *, f32);
    extern f32 rand_range_signed(f32, f32);
    extern s32 func_0037E1D8(s32);
    extern s32 func_0037E208(s32, s32);
    extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void func_00389158(void *, void *, void *, f32);
    extern f32 func_0037E250(f32, f32);
    extern f32 func_00389380(f32, f32);
    extern u8 *func_L01_00462B40(void *, void *);
    extern void func_003BF2F8(void *, void *, f32);
    extern void func_00389118(void *, void *, void *);
    vu0_v4 pos;
    vu0_v4 off;
    vu0_v4 step;
    vu0_v4 work;
    vu0_v4 rotation;
    vu0_v4 velocity;
    vu0_v4 axis;
    vu0_v4 temp;
    f32 spread, size, angle;
    s32 i = 0, j = 0, seed;
    u8 *particle;
    u8 *first, *second;

    pos = *(vu0_v4 *)(*(u8 **)(obj + 0x68) + 0x10);
    func_003886E8(&off, obj + 0xD0, -0.15f);
    vec_add_ba(&pos, &pos, &off);
    func_003886E8(&step, obj + 0xE0, 0.3f);
    vec_add_ab(&pos, &pos, &step);
    func_003886E8(&step, obj + 0xE0, -0.033333335f);
    if (rift_fire_large_effects_us) {
        size = 0.4f;
        spread = 0.3f;
    } else {
        size = 0.175f;
        spread = 0.1f;
    }
    for (i = 0; i < 12; i++) {
        work.x = pos.x + rand_range_signed(0.0f, spread);
        work.y = pos.y + rand_range_signed(0.0f, spread);
        work.z = pos.z + rand_range_signed(0.0f, spread);
        seed = func_0037E1D8(255);
        first = particle_spawn_flame(&work, zero_vector_us_l01, (func_0037E208(7, 12)), 0x808080, seed,
                                  127, 127, size * 210000.0f, size * 210000.0f, 0.0f, 1);
        if (first) first[2] = particle_type_textures_us.b[1];
        second = particle_spawn_flame(&pos, zero_vector_us_l01, (func_0037E208(7, 12)), 0x203080, seed,
                                   16, 16, 472500.0f, 472500.0f, 0.0f, 1);
        if (second) second[2] = particle_type_textures_us.a[0];
        vec_add_ab(&pos, &pos, &step);
    }
    work = pos;
    *(vu0_q *)&axis = 0;
    axis.x = 0.3f;
    axis.y = -1.0f;
    axis.w = 1.0f;
    func_00389158(&axis, hero_fire_dir_us, hero_fire_dir_us + 1, 0.34906584f);
    velocity = axis;
    angle = 0.0f;
    for (j = 0; j < 25; j++) {
        angle = func_00389380(angle, func_0037E250(0.0f, 0.62831855f));
        func_003886E8(&temp, &velocity, func_0037E250(0.100000009f, 0.300000012f));
        particle = func_L01_00462B40(&work, &temp);
        if (particle) {
            u8 *p = particle + 0x30;
            func_003886E8(&temp, &velocity, 0.75f);
            vec_add_ab(particle + 0x10, &work, &temp);
            *(vu0_v4 *)(particle + 0x20) = work;
            *(f32 *)(p + 0xC) = 2.0f;
            *(f32 *)(particle + 0x1C) = 0.05f;
            *(f32 *)(particle + 0x2C) = 0.5f;
            *(u32 *)(particle + 4) = 0x507F7F7F;
            *(u32 *)(particle + 0xC) = 0x507F7FFF;
        }
        if (fabs_asm(angle) > 0.00001f) {
            func_003BF2F8(&rotation, hero_fire_dir_us, angle);
            func_00389118(&velocity, &axis, &rotation);
        }
    }
}
/* localdecomp:end func_L01_00372F48 */
