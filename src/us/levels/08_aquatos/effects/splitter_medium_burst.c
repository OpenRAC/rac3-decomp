#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "vu0.h"
#include "structs/moby.h"
extern f32 rand_angle_us(void);
extern f32 rand_range_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);

/* localdecomp:start func_L08_0039D488 */
#include "vu0.h"


extern s32 D_L08_001DE0F0_0039D488;
__asm__(".extern D_L08_001DE0F0_0039D488, 4");
extern s32 D_L08_001DE0F4_0039D488;
__asm__(".extern D_L08_001DE0F4_0039D488, 4");
extern s32 D_L08_001DE0F8_0039D488;
__asm__(".extern D_L08_001DE0F8_0039D488, 4");
extern f32 D_L08_001DE0FC_0039D488;
__asm__(".extern D_L08_001DE0FC_0039D488, 4");
extern f32 D_L08_001DE100_0039D488;
__asm__(".extern D_L08_001DE100_0039D488, 4");
extern f32 D_L08_001DE104_0039D488;
__asm__(".extern D_L08_001DE104_0039D488, 4");
extern f32 D_L08_001DE108_0039D488;
__asm__(".extern D_L08_001DE108_0039D488, 4");
extern f32 D_L08_001DE10C_0039D488;
__asm__(".extern D_L08_001DE10C_0039D488, 4");
extern s32 D_L08_001DE110_0039D488;
__asm__(".extern D_L08_001DE110_0039D488, 4");
extern f32 D_L08_001DE114_0039D488;
__asm__(".extern D_L08_001DE114_0039D488, 4");
extern f32 D_L08_001DE118_0039D488;
__asm__(".extern D_L08_001DE118_0039D488, 4");
extern f32 D_L08_001DE11C_0039D488;
__asm__(".extern D_L08_001DE11C_0039D488, 4");
extern f32 D_L08_001DE120_0039D488;
__asm__(".extern D_L08_001DE120_0039D488, 4");
extern f32 splitter_medium_burst_spray_end_size_us;
__asm__(".extern D_L08_001DE124, 4");
extern s32 D_L08_001DE128_0039D488;
__asm__(".extern D_L08_001DE128_0039D488, 4");
extern s32 splitter_medium_burst_spray_end_colour_a_us;
__asm__(".extern D_L08_001DE12C, 4");
extern s32 D_L08_001DE130_0039D488;
__asm__(".extern D_L08_001DE130_0039D488, 4");
extern s32 splitter_medium_burst_spray_end_colour_b_us;
__asm__(".extern D_L08_001DE134, 4");
extern s32 splitter_medium_burst_spray_fade_in_frames_us;
__asm__(".extern D_L08_001DE138, 4");
extern s32 splitter_medium_burst_splash_count_us;
__asm__(".extern D_L08_001DE13C, 4");
extern f32 D_L08_001DE140_0039D488;
__asm__(".extern D_L08_001DE140_0039D488, 4");
extern s32 splitter_medium_burst_splash_colour_a_us;
__asm__(".extern D_L08_001DE144, 4");
extern s32 splitter_medium_burst_splash_colour_b_us;
__asm__(".extern D_L08_001DE148, 4");
extern f32 splitter_medium_burst_splash_speed_min_us;
__asm__(".extern D_L08_001DE14C, 4");
extern f32 splitter_medium_burst_splash_speed_max_us;
__asm__(".extern D_L08_001DE150, 4");
extern f32 splitter_medium_burst_splash_size_min_us;
__asm__(".extern D_L08_001DE154, 4");
extern f32 splitter_medium_burst_splash_size_max_us;
__asm__(".extern D_L08_001DE158, 4");
extern f32 splitter_medium_burst_splash_position_jitter_us;
__asm__(".extern D_L08_001DE15C, 4");
extern f32 D_L08_001DE160_0039D488;
__asm__(".extern D_L08_001DE160_0039D488, 4");

extern s32 rand_int_us(s32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_jitter_us(void *, f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern void particle_spawn_cold_splash(void *, void *, s32, s32, s16, u8, f32);
extern s32 particle_spawn_three_phase_us(void *, void *, void *, s32, s32, s32, s32, s32, s32);

/* Death burst of the medium splitting enemy: splash particles sent along its up axis, then sprays
   of three-phase particles that fall. */
void splitter_medium_burst_us(struct Moby *m) {
    vu0_v4 rot;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    s32 i, j, k;
    f32 f, ang, r, z, t, g, s;
    s32 c1, c2;

    rot = m->matrix[2];
    for (i = 0; i < splitter_medium_burst_splash_count_us; i++) {
        vec_set_length_us(&a, &rot, rand_range_us(splitter_medium_burst_splash_speed_min_us, splitter_medium_burst_splash_speed_max_us) * 0.0166666675359f);
        vec_jitter_us(&a, D_L08_001DE160_0039D488 * 0.0166666675359f);
        vec_set_length_us(&b, &rot, D_L08_001DE140_0039D488);
        vec_add_ab(&b, &b, &m->position);
        vec_jitter_us(&b, splitter_medium_burst_splash_position_jitter_us);
        f = rand_range_us(splitter_medium_burst_splash_size_min_us, splitter_medium_burst_splash_size_max_us) * 210000.0f;
        particle_spawn_cold_splash(&b, &a, splitter_medium_burst_splash_colour_a_us, splitter_medium_burst_splash_colour_b_us, rand_int_us(0x78, 0xF0), 0, f);
    }
    for (j = 0; j < D_L08_001DE0F0_0039D488; j++) {
        a = m->position;
        vec_jitter_us(&a, D_L08_001DE10C_0039D488);
        a.z += 0.7f;
        ang = rand_angle_us();
        r = rand_range_us(D_L08_001DE11C_0039D488, D_L08_001DE100_0039D488);
        z = rand_range_us(D_L08_001DE104_0039D488, D_L08_001DE108_0039D488);
        qzero(&b);
        b.x += fast_cos_us(ang) * (r * 0.0166666675359f);
        b.y += fast_sin_us(ang) * (r * 0.0166666675359f);
        b.z += z * 0.0166666675359f;
        c = b;
        t = rand_range_us(D_L08_001DE0FC_0039D488 * 0.7f, D_L08_001DE0FC_0039D488 * 1.3f);
        c.z -= t * 0.000277777784504f * (f32)(D_L08_001DE0F4_0039D488);
        for (k = 0; k < D_L08_001DE110_0039D488; k++) {
            s = rand_range_us(0.5f, 1.5f);
            b.w = s * D_L08_001DE120_0039D488;
            c.w = s * splitter_medium_burst_spray_end_size_us;
            vec_jitter_us(&a, D_L08_001DE114_0039D488);
            vec_jitter_us(&c, D_L08_001DE118_0039D488 * 0.0166666675359f);
            c1 = colour_lerp_us(D_L08_001DE128_0039D488, D_L08_001DE130_0039D488, rand_range_us(0.0f, 1.0f));
            c2 = colour_lerp_us(splitter_medium_burst_spray_end_colour_a_us, splitter_medium_burst_spray_end_colour_b_us, rand_range_us(0.0f, 1.0f));
            g = (f32)D_L08_001DE0F8_0039D488;
            g = rand_range_us(g * 0.5f, g * 2.5f);
            particle_spawn_three_phase_us(&a, &b, &c, c1, c2, splitter_medium_burst_spray_fade_in_frames_us, D_L08_001DE0F4_0039D488,
                (s32)g, -1);
        }
    }
}
/* localdecomp:end func_L08_0039D488 */
