#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L03_0034A4B8 (src/levels/shared/L03_0034A2C0.c). */
#include "common.h"
#include "vu0.h"
extern void sparkle_burst_to_camera_us(void *, s32);

/* localdecomp:start func_L03_00349958 */
extern vu0_v4 D_L03_001E24C0_00349958;
extern void func_00388830(void *, void *, f32);
extern f32 func_0037E250(f32, f32);
extern s32 func_0037E1D8(s32);
extern void func_00389158(void *, void *, void *, f32);
extern f32 rand_range_signed(f32, f32);
extern u8 *particle_spawn_sparkle(void *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind, s32 spin, void *velocity, f32 unk, s32 delay);

void sparkle_burst_to_camera_us(void *arg0, s32 count) {
    f32 *position = arg0;
    vu0_v4 velocity, at, delta, axis, base;
    f32 size, angle, z, dt;
    s32 spin, i;
    u8 *p;
    vec_sub_ab(&delta, &D_L03_001E24C0_00349958, position);
    func_00388830(&base, &delta, 0.3f);
    delta.z = 0.0f;
    axis.x = 0.0f;
    axis.y = 0.0f;
    axis.z = 1.0f;
    axis.w = 1.0f;
    i = 0;
    if (count > 0) {
        dt = 0.0166666675f;
        z = delta.z;
        while (i < count) {
            size = func_0037E250(0.5f, 2.0f);
            spin = func_0037E1D8(2);
            if (spin == 0) spin--;
            angle = func_0037E250(-1.0471976f, 1.0471976f);
            func_00389158(&velocity, &delta, &axis, angle);
            func_00388830(&velocity, &velocity, func_0037E250(0.05f, 3.0f) * dt);
            velocity.z = func_0037E250(1.0f, 5.0f) * dt;
            vec_add_ab(&at, position, &base);
            position[0] += rand_range_signed(z, 0.15f);
            position[1] += rand_range_signed(z, 0.15f);
            position[2] += rand_range_signed(z, 0.15f);
            p = particle_spawn_sparkle(&at, 60, size * 0.1f, size, 0xDD10FF10, 0, spin, &velocity, 0.00200000009f, 0);
            if (p) p[9] = 0x74;
            p = particle_spawn_sparkle(&at, 60, size * 0.07f, size * 0.7f, 0xDD10FF10, 1, -spin, &velocity, 0.00200000009f, 0);
            if (p) p[9] = 0x74;
            i++;
        }
    }
}
/* localdecomp:end func_L03_00349958 */
