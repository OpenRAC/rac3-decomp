#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_002FB2F0 (src/levels/shared/L01_002F7800.c). */
#include "common.h"

#include "vu0.h"
/* localdecomp:start func_L01_002FB318 */
extern s32 D_L01_001DFBC0_002FB318;
void bomb_spawn_trail_us(u8 *moby) {
    extern void func_003886E8(f32 *, f32 *, f32);
    extern void vec_random_direction_length(f32 *, f32, f32);
    extern f32 func_0037E250(f32, f32);
    extern u32 func_003894A0(u32, u32, f32);
    extern void func_003BFD10(u8 *, f32 *, f32 *, f32);
    extern void particle_spawn_three_phase(u8 *, f32 *, f32 *, u32, u32, s32, s32, s32, s32);
    f32 velocity[4] __attribute__((aligned(16)));
    f32 sphere[4] __attribute__((aligned(16)));
    f32 jitter[4] __attribute__((aligned(16)));
    f32 *vars = *(f32 **)(moby + 0x68);
    s32 i;
    u32 start, end;
    s32 a, b, c;
    if ((D_L01_001DFBC0_002FB318 & 7) != 0) return;
    {
    f32 *jitter_p = jitter;
    f32 *velocity_p = velocity;
    f32 *sphere_p = sphere;
    for (i = 0; i >= 0; i--) {
        func_003886E8(velocity, vars, 0.5f);
        vec_random_direction_length(jitter_p, 0.0f, (1.0f / 60.0f));
        vec_add_ab(velocity, jitter, velocity);
        qzero(sphere);
        velocity[3] = func_0037E250(0.25f, 0.15f);
        sphere[3] = func_0037E250(0.15f, 0.05f);
        start = func_003894A0(0x804080FF, 0x8040FFFF, func_0037E250(0.0f, 1.0f));
        end = func_003894A0(0x80104040, 0x80002080, func_0037E250(0.0f, 1.0f));
        a = (s32)(func_0037E250(0.0f, 1.0f) + 1.0f);
        b = (s32)((func_0037E250(-0.5f, 0.5f) + 1.0f) * 30.0f);
        c = (s32)((func_0037E250(-0.5f, 0.5f) + 1.0f) * 10.0f);
        func_003BFD10(moby + 0x10, sphere_p, sphere_p, (f32)b * 0.0011111111f);
        particle_spawn_three_phase(moby + 0x10, velocity_p, sphere_p, start, end, a, b, c, 0x10019);
    }
    }
}
/* localdecomp:end func_L01_002FB318 */
