#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "structs/moby.h"
extern f32 rand_angle_us(void);
extern f32 rand_range_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);

/* localdecomp:start func_L08_0039B108 */
#include "vu0.h"


extern s32 D_L08_001DE030_0039B108 __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE030_0039B108, 4");
extern s32 D_L08_001DE034_0039B108 __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE034_0039B108, 4");
extern s32 D_L08_001DE038_0039B108 __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE038_0039B108, 4");
extern f32 D_L08_001DE03C_0039B108 __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE03C_0039B108, 4");
extern f32 D_L08_001DE040_0039B108 __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE040_0039B108, 4");
extern f32 D_L08_001DE044_0039B108 __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE044_0039B108, 4");
extern f32 D_L08_001DE048_0039B108 __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE048_0039B108, 4");
extern f32 D_L08_001DE04C_0039B108 __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE04C_0039B108, 4");
extern s32 D_L08_001DE050_0039B108 __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE050_0039B108, 4");
extern f32 D_L08_001DE054_0039B108 __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE054_0039B108, 4");
extern f32 D_L08_001DE058_0039B108 __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE058_0039B108, 4");
extern f32 D_L08_001DE05C_0039B108 __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE05C_0039B108, 4");
extern f32 D_L08_001DE060_0039B108 __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE060_0039B108, 4");
extern f32 splitter_burst_spray_end_size __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE064, 4");
extern s32 splitter_burst_start_color_low __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE068, 4");
extern s32 splitter_burst_end_color_low __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE06C, 4");
extern s32 splitter_burst_start_color_high __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE070, 4");
extern s32 splitter_burst_end_color_high __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE074, 4");
extern s32 splitter_burst_fade_in_frames __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE078, 4");
extern s32 splitter_burst_splash_count __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE07C, 4");
extern f32 splitter_burst_splash_up_offset __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE080, 4");
extern s32 D_L08_001DE084 __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE084, 4");
extern s32 D_L08_001DE088 __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE088, 4");
extern f32 splitter_burst_splash_speed_min __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE08C, 4");
extern f32 splitter_burst_splash_speed_max __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE090, 4");
extern f32 splitter_burst_splash_size_min __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE094, 4");
extern f32 splitter_burst_splash_size_max __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE098, 4");
extern f32 splitter_burst_splash_position_jitter __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE09C, 4");
extern f32 splitter_burst_splash_velocity_jitter __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE0A0, 4");
extern void vec_set_length_us(void *, void *, f32);
extern void vec_jitter_us(void *, f32);
extern s32 rand_int_us(s32, s32);
extern void particle_spawn_cold_splash(void *, void *, s32, s32, s16, u8, f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern s32 particle_spawn_three_phase_us(void *, void *, void *, s32, s32, s32, s32, s32, s32);

/* Death burst of the large splitting enemy: splash particles sent along its up axis, then sprays
   of three-phase particles that fall, all tuned by a block of level globals. */
void splitter_large_burst_us(struct Moby *m) {
    vu0_v4 dir;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    s32 i;
    s32 j;
    s32 k;

    dir = m->matrix[2];
    for (i = 0; i < splitter_burst_splash_count; i++) {
        f32 s;
        vec_set_length_us(&a, &dir, rand_range_us(splitter_burst_splash_speed_min, splitter_burst_splash_speed_max) * 0.016666668f);
        vec_jitter_us(&a, splitter_burst_splash_velocity_jitter * 0.016666668f);
        vec_set_length_us(&b, &dir, splitter_burst_splash_up_offset);
        vec_add_ab(&b, &b, &m->position);
        vec_jitter_us(&b, splitter_burst_splash_position_jitter);
        s = rand_range_us(splitter_burst_splash_size_min, splitter_burst_splash_size_max) * 210000.0f;
        particle_spawn_cold_splash(&b, &a, D_L08_001DE084, D_L08_001DE088, rand_int_us(0x78, 0xF0), 0, s);
    }
    for (j = 0; j < D_L08_001DE030_0039B108; j++) {
        f32 ang;
        f32 r;
        f32 z;
        f32 n;
        a = m->position;
        vec_jitter_us(&a, D_L08_001DE04C_0039B108);
        a.z += 1.3f;
        ang = rand_angle_us();
        r = rand_range_us(D_L08_001DE05C_0039B108, D_L08_001DE040_0039B108);
        z = rand_range_us(D_L08_001DE044_0039B108, D_L08_001DE048_0039B108);
        qzero(&b);
        b.x += fast_cos_us(ang) * (r * 0.016666668f);
        b.y += fast_sin_us(ang) * (r * 0.016666668f);
        b.z += z * 0.016666668f;
        c = b;
        c.z -= rand_range_us(D_L08_001DE03C_0039B108 * 0.7f, D_L08_001DE03C_0039B108 * 1.3f) * 0.00027777778f * (f32)D_L08_001DE034_0039B108;
        for (k = 0; k < D_L08_001DE050_0039B108; k++) {
            s32 c1;
            s32 c2;
            f32 f;
            f = rand_range_us(0.5f, 1.5f);
            b.w = f * D_L08_001DE060_0039B108;
            c.w = f * splitter_burst_spray_end_size;
            vec_jitter_us(&a, D_L08_001DE054_0039B108);
            vec_jitter_us(&c, D_L08_001DE058_0039B108 * 0.016666668f);
            c1 = colour_lerp_us(splitter_burst_start_color_low, splitter_burst_start_color_high, rand_range_us(0.0f, 1.0f));
            c2 = colour_lerp_us(splitter_burst_end_color_low, splitter_burst_end_color_high, rand_range_us(0.0f, 1.0f));
            n = (f32)D_L08_001DE038_0039B108;
            particle_spawn_three_phase_us(&a, &b, &c, c1, c2, splitter_burst_fade_in_frames, D_L08_001DE034_0039B108,
                rand_range_us(n * 0.5f, n * 2.5f), -1);
        }
    }
}
/* localdecomp:end func_L08_0039B108 */
