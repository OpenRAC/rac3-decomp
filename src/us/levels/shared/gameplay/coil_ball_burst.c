#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* NTSC-U counterpart of func_L01_0030E630. */
/* localdecomp:start func_L01_0030E388 */
extern vu0_v4 D_L01_001E2A40_0030E388;
extern u8 D_L01_001A4BE0_0030E388[];
extern s32 D_L01_001D673C_0030E388;
extern f32 coil_burst_sparkle_speed_min_us;
__asm__(".extern D_L01_001DC6A4, 4");
extern f32 D_L01_001DC6A8_0030E388;
__asm__(".extern D_L01_001DC6A8_0030E388, 4");
extern f32 coil_burst_sparkle_rise_min_us;
__asm__(".extern D_L01_001DC6AC, 4");
extern f32 coil_burst_sparkle_rise_max_us;
__asm__(".extern D_L01_001DC6B0, 4");
extern f32 D_L01_001DC6B4;
__asm__(".extern D_L01_001DC6B4, 4");
extern f32 coil_burst_sparkle_size_min_us;
__asm__(".extern D_L01_001DC6B8, 4");
extern f32 coil_burst_sparkle_size_max_us;
__asm__(".extern D_L01_001DC6BC, 4");
extern f32 func_00388730(void *, void *);
extern void func_003886E8(void *, void *, f32);
extern f32 func_0037E250(f32, f32);
extern s32 func_0037E1D8(s32);
extern void func_00389158(void *, void *, void *, f32);
extern void func_00388830(void *, void *, f32);
extern f32 rand_range_signed(f32, f32);
extern s32 func_0013D3E0(void);
extern u8 *particle_spawn_sparkle(void *, s32, f32, f32, u32, s32, s32, void *, f32, s32);

void coil_ball_burst_us(u8 *pos, s32 count, s32 small) {
    vu0_v4 velocity, at, delta, axis, t50;
    f32 size, speed, yaw;
    s32 spin, i;
    u8 *p;

    vec_sub_ab(&delta, &D_L01_001E2A40_0030E388, pos);
    if (D_L01_001D673C_0030E388 == 0) {
        delta.z = 0.0f;
        axis.x = 0.0f;
        axis.y = 0.0f;
        axis.z = 1.0f;
        axis.w = 1.0f;
    } else {
        vec_sub_ab(&t50, pos, D_L01_001A4BE0_0030E388 + 0xB0);
        func_00388830(&axis, &t50, 1.0f);
        func_003886E8(&t50, &axis, func_00388730(&axis, &delta));
        vec_sub_ab(&delta, &delta, &t50);
    }
    for (i = 0; i < count; i++) {
        size = func_0037E250(coil_burst_sparkle_size_min_us, coil_burst_sparkle_size_max_us);
        spin = func_0037E1D8(2);
        if (spin == 0) spin--;
        yaw = func_0037E250(-1.0471976f, 1.0471976f);
        func_00389158(&velocity, &delta, &axis, yaw);
        speed = func_0037E250(coil_burst_sparkle_speed_min_us, D_L01_001DC6A8_0030E388) * 0.0166666675f;
        func_00388830(&velocity, &velocity, speed);
        velocity.z = func_0037E250(coil_burst_sparkle_rise_min_us, coil_burst_sparkle_rise_max_us) * 0.0166666675f;
        *(vu0_q *)&at = *(vu0_q *)pos;
        at.x += rand_range_signed(0.0f, 0.15f);
        at.y += rand_range_signed(0.0f, 0.15f);
        at.z += rand_range_signed(0.0f, 0.15f);
        if (small == 0) {
            if ((func_0013D3E0() & 1) == 0) {
                func_003886E8(&velocity, &velocity, 1.5f);
                p = particle_spawn_sparkle(&at, 0x3C, size * 0.1f * 3.5f, size, 0x7F800000, 0, spin, &velocity, D_L01_001DC6B4, 1);
                if (p) p[9] = 0x74;
                p = particle_spawn_sparkle(&at, 0x3C, size * 0.07f * 3.5f, size * 0.7f, 0x7F7F7F7F, 1, -spin, &velocity, D_L01_001DC6B4, 1);
                if (p) p[9] = 0x74;
            } else {
                vec_sub_ba(&t50, &D_L01_001E2A40_0030E388, &at);
                func_00388830(&t50, &t50, speed);
                vec_add_ab(&velocity, &velocity, &t50);
                p = particle_spawn_sparkle(&at, 0x28, size * 0.1f * 20.5f, size, 0x7F800000, 0, spin, &velocity, D_L01_001DC6B4, 1);
                if (p) p[9] = 0x74;
                p = particle_spawn_sparkle(&at, 0x28, size * 0.07f * 20.5f, size * 0.7f, 0x7F7F7F7F, 1, -spin, &velocity, D_L01_001DC6B4, 1);
                if (p) p[9] = 0x74;
            }
        } else {
            if ((func_0013D3E0() & 1) == 0) {
                func_003886E8(&velocity, &velocity, 1.5f);
                p = particle_spawn_sparkle(&at, 0x3C, size * 0.1f * 3.0f, size, 0x7F800000, 0, spin, &velocity, D_L01_001DC6B4, 1);
                if (p) p[9] = 0x74;
                p = particle_spawn_sparkle(&at, 0x3C, size * 0.07f * 3.0f, size * 0.7f, 0x7F7F7F7F, 1, -spin, &velocity, D_L01_001DC6B4, 1);
                if (p) p[9] = 0x74;
            } else {
                vec_sub_ba(&t50, &D_L01_001E2A40_0030E388, &at);
                func_00388830(&t50, &t50, speed);
                vec_add_ab(&velocity, &velocity, &t50);
                p = particle_spawn_sparkle(&at, 0x28, size * 0.1f * 2.5f, size, 0x7F800000, 0, spin, &velocity, D_L01_001DC6B4, 1);
                if (p) p[9] = 0x74;
                p = particle_spawn_sparkle(&at, 0x28, size * 0.07f * 2.5f, size * 0.7f, 0x7F7F7F7F, 1, -spin, &velocity, D_L01_001DC6B4, 1);
                if (p) p[9] = 0x74;
            }
        }
    }
}
/* localdecomp:end func_L01_0030E388 */
