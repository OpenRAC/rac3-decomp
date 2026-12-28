#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/particle.h"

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
extern f32 vec3_dot_us(void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 rand_range_signed_us(f32, f32);
extern s32 random_next_us(void);
extern struct Particle *particle_spawn_sparkle(void *, s32, f32, f32, u32, s32, s32, void *, f32, s32);

/* Bursts `count` pairs of blue and gray sparkles at `pos`, thrown mostly toward the camera within
   60 degrees of it about the up axis. Each pair is randomly one of two sparkle types, and a
   nonzero `small` picks scaled-down sparkles. */
void coil_ball_burst_us(u8 *pos, s32 count, s32 small) {
    vu0_v4 velocity, at, delta, axis, t50;
    f32 size, speed, yaw;
    s32 spin, i;
    struct Particle *p;

    vec_sub_ab(&delta, &D_L01_001E2A40_0030E388, pos);
    if (D_L01_001D673C_0030E388 == 0) {
        delta.z = 0.0f;
        axis.x = 0.0f;
        axis.y = 0.0f;
        axis.z = 1.0f;
        axis.w = 1.0f;
    } else {
        vec_sub_ab(&t50, pos, D_L01_001A4BE0_0030E388 + 0xB0);
        vec_set_length_us(&axis, &t50, 1.0f);
        vec_scale_us(&t50, &axis, vec3_dot_us(&axis, &delta));
        vec_sub_ab(&delta, &delta, &t50);
    }
    for (i = 0; i < count; i++) {
        size = rand_range_us(coil_burst_sparkle_size_min_us, coil_burst_sparkle_size_max_us);
        spin = rand_below_us(2);
        if (spin == 0) spin--;
        yaw = rand_range_us(-DEG_TO_RAD(60.0f), DEG_TO_RAD(60.0f));
        vec_rotate_axis_us(&velocity, &delta, &axis, yaw);
        speed = rand_range_us(coil_burst_sparkle_speed_min_us, D_L01_001DC6A8_0030E388) * NTSC_FRAME_TIME;
        vec_set_length_us(&velocity, &velocity, speed);
        velocity.z = rand_range_us(coil_burst_sparkle_rise_min_us, coil_burst_sparkle_rise_max_us) * NTSC_FRAME_TIME;
        *(vu0_q *)&at = *(vu0_q *)pos;
        at.x += rand_range_signed_us(0.0f, 0.15f);
        at.y += rand_range_signed_us(0.0f, 0.15f);
        at.z += rand_range_signed_us(0.0f, 0.15f);
        if (small == 0) {
            if ((random_next_us() & 1) == 0) {
                vec_scale_us(&velocity, &velocity, 1.5f);
                p = particle_spawn_sparkle(&at, 0x3C, size * 0.1f * 3.5f, size, 0x7F800000, 0, spin, &velocity, D_L01_001DC6B4, 1);
                if (p) p->draw_range = 0x74;
                p = particle_spawn_sparkle(&at, 0x3C, size * 0.07f * 3.5f, size * 0.7f, 0x7F7F7F7F, 1, -spin, &velocity, D_L01_001DC6B4, 1);
                if (p) p->draw_range = 0x74;
            } else {
                vec_sub_ba(&t50, &D_L01_001E2A40_0030E388, &at);
                vec_set_length_us(&t50, &t50, speed);
                vec_add_ab(&velocity, &velocity, &t50);
                p = particle_spawn_sparkle(&at, 0x28, size * 0.1f * 20.5f, size, 0x7F800000, 0, spin, &velocity, D_L01_001DC6B4, 1);
                if (p) p->draw_range = 0x74;
                p = particle_spawn_sparkle(&at, 0x28, size * 0.07f * 20.5f, size * 0.7f, 0x7F7F7F7F, 1, -spin, &velocity, D_L01_001DC6B4, 1);
                if (p) p->draw_range = 0x74;
            }
        } else {
            if ((random_next_us() & 1) == 0) {
                vec_scale_us(&velocity, &velocity, 1.5f);
                p = particle_spawn_sparkle(&at, 0x3C, size * 0.1f * 3.0f, size, 0x7F800000, 0, spin, &velocity, D_L01_001DC6B4, 1);
                if (p) p->draw_range = 0x74;
                p = particle_spawn_sparkle(&at, 0x3C, size * 0.07f * 3.0f, size * 0.7f, 0x7F7F7F7F, 1, -spin, &velocity, D_L01_001DC6B4, 1);
                if (p) p->draw_range = 0x74;
            } else {
                vec_sub_ba(&t50, &D_L01_001E2A40_0030E388, &at);
                vec_set_length_us(&t50, &t50, speed);
                vec_add_ab(&velocity, &velocity, &t50);
                p = particle_spawn_sparkle(&at, 0x28, size * 0.1f * 2.5f, size, 0x7F800000, 0, spin, &velocity, D_L01_001DC6B4, 1);
                if (p) p->draw_range = 0x74;
                p = particle_spawn_sparkle(&at, 0x28, size * 0.07f * 2.5f, size * 0.7f, 0x7F7F7F7F, 1, -spin, &velocity, D_L01_001DC6B4, 1);
                if (p) p->draw_range = 0x74;
            }
        }
    }
}
/* localdecomp:end func_L01_0030E388 */
