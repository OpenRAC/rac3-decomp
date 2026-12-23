#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003DC400 (src/levels/shared/L01_003D9510.c). */
#include "common.h"

/* localdecomp:start func_L01_003DA830 */
#include "vu0.h"
extern f32 homing_shot_trail_length_scale_us;
extern s32 hero_moby[];
__asm__(".extern D_L01_001DF558, 4");
void homing_shot_particles(u8 *obj, u8 *hit, void *point) {
    extern void func_003886E8(void *, void *, f32);
    extern f32 func_00388770(void *);
    extern s32 func_0037E208(s32, s32);
    extern f32 func_0037E250(f32, f32);
    extern u8 *particle_spawn_smoke_us(void *, s32, void *, u32, s32, f32, f32, f32, f32);
    extern void particle_spawn_growing_puff(void *, void *, s32, s32, f32, s32);
    vu0_v4 old, velocity, pos, delta;
    s32 shade, color, choice, rgb, blue, low, high;
    f32 length;
    f32 size;
    *(vu0_q *)&old = *(vu0_q *)point;
    *(vu0_q *)&pos = *(vu0_q *)(obj + 0x10);
    func_003886E8(&pos, obj + 0xC0, -1.2f);
    vec_add_ab(&pos, &pos, obj + 0x10);
    length = func_00388770(hit);
    func_003886E8(&velocity, obj + 0xC0, length * homing_shot_trail_length_scale_us);
    shade = func_0037E208(32, 64);
    { s32 red = shade + 8;
    s32 green = shade << 8;
    green |= 0x7F000000;
    red <<= 16;
    red |= green;
    color = red | shade; }
    choice = func_0037E208(0, 2) - 1;
    particle_spawn_smoke_us(&pos, choice, &velocity, color, 0, 0.25f, 0.8f, 1.01f, func_0037E250(1.5f, 2.0f) * 210000.0f);
    vec_sub_ba(&delta, obj + 0x10, &old);
    func_003886E8(&delta, &delta, 0.5f);
    vec_add_ab(&pos, &pos, &delta);
    shade = func_0037E208(64, 128);
    low = (shade << 8) | 0x40000000;
    rgb = (shade << 16) | low;
    color = rgb | shade;
    size = func_0037E250(2.0f, 2.5f) * 210000.0f;
    particle_spawn_growing_puff(&pos, &velocity, color, 0x101010, size, func_0037E208(25, 30));
    if (*(s32 *)(hit + 0x18) != 0 && *(s32 *)(hit + 0x18) == hero_moby[0]) {
        color = rgb | (shade << 1);
        size = func_0037E250(2.5f, 3.0f) * 210000.0f;
        particle_spawn_growing_puff(&pos, &velocity, color, 0x101010, size, func_0037E208(25, 30));
    }
}
/* localdecomp:end func_L01_003DA830 */
